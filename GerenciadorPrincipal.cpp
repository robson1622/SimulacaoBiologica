#include "GerenciadorPrincipal.hpp"

#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

std::size_t totalAnimais(const Simulacao::GerenciadorSimulacao& simulacao) {
    using Simulacao::Especie;
    return simulacao.getQuantidadeEspecie(Especie::RAPOSA) +
           simulacao.getQuantidadeEspecie(Especie::AGUIA) +
           simulacao.getQuantidadeEspecie(Especie::COBRA) +
           simulacao.getQuantidadeEspecie(Especie::GALINHA) +
           simulacao.getQuantidadeEspecie(Especie::COELHO);
}

void exigirSucesso(bool sucesso, const std::string& operacao) {
    if (!sucesso) {
        throw std::runtime_error("Falha ao " + operacao + ". Consulte os arquivos de dados.");
    }
}

} // namespace

int GerenciadorPrincipal::executar() {
    try {
        std::filesystem::create_directories(DIRETORIO_DADOS);
        std::filesystem::create_directories(
            std::filesystem::path(DIRETORIO_DADOS) / "simulacoes");

        // Gerenciador de catalogo: consulta e grava presets globais. A UI recebe
        // somente este servico; nunca acessa DAO ou SQLite diretamente.
        Persistencia::GerenciadorDePersistencia catalogo(
            nullptr, nullptr, DIRETORIO_DADOS, CAMINHO_BANCO);

        while (true) {
            auto selecao = gerenciadorDePaineis.selecionarPreset(catalogo);
            if (selecao.sair) break;
            if (!selecao.preset) continue;

            presetAtual = std::move(selecao.preset);
            if (!presetAtual->validar()) {
                std::cerr << "Preset invalido. A configuracao nao foi iniciada.\n";
                presetAtual.reset();
                continue;
            }

            executarPreset(catalogo);

            persistenciaExecucao.reset();
            simulacao.reset();
            presetAtual.reset();
            diretorioExecucao.clear();
            eventosPersistidos = 0;
        }

        return 0;
    } catch (const std::exception& erro) {
        std::cerr << "Erro na aplicacao: " << erro.what() << '\n';
        return 1;
    }
}

void GerenciadorPrincipal::executarPreset(
    Persistencia::GerenciadorDePersistencia& catalogo) {
    simulacao = std::make_unique<Simulacao::GerenciadorSimulacao>(
        presetAtual->getLargura(), presetAtual->getAltura());

    gerarPopulacaoInicial();
    diretorioExecucao = criarDiretorioExecucao();

    // A persistencia concreta e configurada para esta execucao. Toda operacao
    // TXT/SQLite permanece encapsulada em GerenciadorDePersistencia e seus DAOs.
    persistenciaExecucao =
        std::make_unique<Persistencia::GerenciadorDePersistencia>(
            &simulacao->getSeresVivos(), presetAtual.get(),
            diretorioExecucao, CAMINHO_BANCO);

    exigirSucesso(catalogo.salvarPreset(*presetAtual),
                  "registrar o preset no catalogo TXT");
    exigirSucesso(persistenciaExecucao->iniciarExecucao(),
                  "registrar a execucao no SQLite");
    exigirSucesso(persistenciaExecucao->salvarEvento(
                      "Inicio da simulacao: " + presetAtual->getNome(), 0),
                  "registrar o evento inicial");

    eventosPersistidos = 0;
    gerenciadorDePaineis.setGSimulacao(simulacao.get());
    const std::string motivo = gerenciadorDePaineis.executarSimulacao(
        *simulacao, *presetAtual,
        [this]() { persistirNovosEventos(); });

    finalizarExecucao(motivo);
}

void GerenciadorPrincipal::gerarPopulacaoInicial() {
    using Simulacao::Especie;
    struct PopulacaoInicial {
        Especie especie;
        std::size_t quantidade;
        const char* nome;
    };

    const PopulacaoInicial populacoes[] = {
        {Especie::RAPOSA, static_cast<std::size_t>(presetAtual->getQuantidadeRaposas()), "raposas"},
        {Especie::AGUIA, static_cast<std::size_t>(presetAtual->getQuantidadeAguias()), "aguias"},
        {Especie::COBRA, static_cast<std::size_t>(presetAtual->getQuantidadeCobras()), "cobras"},
        {Especie::GALINHA, static_cast<std::size_t>(presetAtual->getQuantidadeGalinhas()), "galinhas"},
        {Especie::COELHO, static_cast<std::size_t>(presetAtual->getQuantidadeCoelhos()), "coelhos"},
        {Especie::PLANTA, static_cast<std::size_t>(presetAtual->getQuantidadePlantas()), "plantas"}
    };

    for (const auto& populacao : populacoes) {
        const std::size_t criados = simulacao->gerarPopulacaoAleatoria(
            populacao.especie, populacao.quantidade);
        if (criados != populacao.quantidade) {
            throw std::runtime_error(
                "Nao foi possivel posicionar toda a populacao inicial de " +
                std::string(populacao.nome) + ".");
        }
    }
}

void GerenciadorPrincipal::persistirNovosEventos() {
    if (!simulacao || !persistenciaExecucao) return;

    const auto& eventos = simulacao->getEventos();
    if (eventosPersistidos >= eventos.size()) return;

    std::vector<std::string> novosEventos(
        eventos.begin() + static_cast<std::ptrdiff_t>(eventosPersistidos),
        eventos.end());

    exigirSucesso(persistenciaExecucao->salvarEventos(
                      novosEventos, simulacao->getTurno()),
                  "persistir eventos da simulacao");
    eventosPersistidos = eventos.size();
}

void GerenciadorPrincipal::finalizarExecucao(const std::string& motivo) {
    if (!simulacao || !persistenciaExecucao || !presetAtual) return;

    persistirNovosEventos();
    exigirSucesso(persistenciaExecucao->salvarEvento(
                      "Fim da simulacao: " + motivo, simulacao->getTurno()),
                  "registrar o encerramento");
    exigirSucesso(persistenciaExecucao->save(),
                  "salvar os arquivos TXT da execucao");
    exigirSucesso(persistenciaExecucao->finalizarExecucao(
                      simulacao->getTurno(), motivo),
                  "salvar o snapshot final no SQLite");

    const std::size_t animais = totalAnimais(*simulacao);
    const std::size_t vegetais = simulacao->getQuantidadeEspecie(
        Simulacao::Especie::PLANTA);
    const std::size_t eventos = simulacao->getEventos().size() + 2;

    gerenciadorDePaineis.exibirResumoFinal(
        motivo, diretorioExecucao, persistenciaExecucao->getIdExecucao(),
        animais, vegetais, eventos);
}

std::string GerenciadorPrincipal::criarDiretorioExecucao() {
    const std::filesystem::path base =
        std::filesystem::path(DIRETORIO_DADOS) / "simulacoes";
    std::filesystem::create_directories(base);

    for (std::size_t indice = 1; ; ++indice) {
        const auto candidato = base / ("simulacao_" + std::to_string(indice));
        std::error_code erro;
        if (std::filesystem::create_directory(candidato, erro))
            return candidato.string();
        if (erro) {
            throw std::filesystem::filesystem_error(
                "Nao foi possivel criar o diretorio da simulacao", candidato, erro);
        }
    }
}
