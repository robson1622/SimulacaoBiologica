#include "PainelDeMenu.h"

#include "../Simulacao/Especie.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <stdexcept>

namespace Paineis {

void limparTela() {
    std::cout << "\033[2J\033[H\033[3J" << std::flush;
}

void dimenssionarTela(int largura, int altura) {
    if (largura > 0 && altura > 0)
        std::cout << "\033[8;" << altura << ';' << largura << 't' << std::flush;
}

int PainelDeMenu::lerInteiro(const std::string& mensagem, int valorPadrao) {
    while (true) {
        std::cout << mensagem << " [" << valorPadrao << "]: ";
        std::string entrada;
        if (!std::getline(std::cin, entrada))
            throw std::runtime_error("Entrada encerrada pelo usuario");
        if (entrada.empty()) return valorPadrao;

        try {
            std::size_t consumidos = 0;
            const int valor = std::stoi(entrada, &consumidos);
            while (consumidos < entrada.size() &&
                   std::isspace(static_cast<unsigned char>(entrada[consumidos]))) ++consumidos;
            if (consumidos == entrada.size()) return valor;
        } catch (const std::exception&) {
            // Repete a pergunta para entradas nao numericas.
        }
        std::cout << "Valor invalido. Digite um numero inteiro.\n";
    }
}

std::string PainelDeMenu::lerTexto(const std::string& mensagem,
                                   const std::string& valorPadrao) {
    std::cout << mensagem << " [" << valorPadrao << "]: ";
    std::string entrada;
    if (!std::getline(std::cin, entrada))
        throw std::runtime_error("Entrada encerrada pelo usuario");
    return entrada.empty() ? valorPadrao : entrada;
}

bool PainelDeMenu::lerBooleano(const std::string& mensagem, bool valorPadrao) {
    while (true) {
        std::cout << mensagem << " [" << (valorPadrao ? "S/n" : "s/N") << "]: ";
        std::string entrada;
        if (!std::getline(std::cin, entrada))
            throw std::runtime_error("Entrada encerrada pelo usuario");
        if (entrada.empty()) return valorPadrao;
        if (entrada == "s" || entrada == "S" || entrada == "1") return true;
        if (entrada == "n" || entrada == "N" || entrada == "0") return false;
        std::cout << "Resposta invalida. Digite S ou N.\n";
    }
}

int PainelDeMenu::mostrarMenuPrincipal() {
    limparTela();
    std::cout << "========================================\n"
              << "          SIMULACAO BIOLOGICA\n"
              << "========================================\n\n"
              << "1. Configurar novo preset\n"
              << "2. Carregar preset salvo (TXT ou SQLite)\n"
              << "3. Listar presets e consultar simulacoes realizadas\n"
              << "0. Sair\n\n";
    return lerInteiro("Opcao", 1);
}

int PainelDeMenu::mostrarMenuOrigemPreset() {
    std::cout << "\nORIGEM DO PRESET\n"
              << "1. Catalogo TXT (data/presets.txt)\n"
              << "2. Banco SQLite (data/simulacoes.db)\n"
              << "0. Voltar\n";
    return lerInteiro("Opcao", 1);
}

void PainelDeMenu::configurarPreset(Preset& preset) {
    using Simulacao::Especie;
    std::cout << "\nCONFIGURACAO DO PRESET\n"
              << "Pressione ENTER para manter o valor entre colchetes.\n\n";
    preset.setNome(lerTexto("Nome do preset", preset.getNome()));

    int modoDimensoes = lerInteiro(
        "Dimensoes: 1=manual, 2=sorteio ate um limite", 1);
    while (modoDimensoes != 1 && modoDimensoes != 2)
        modoDimensoes = lerInteiro("Escolha 1 ou 2", 1);

    if (modoDimensoes == 1) {
        preset.setLargura(lerInteiro("Largura", preset.getLargura()));
        preset.setAltura(lerInteiro("Altura", preset.getAltura()));
    } else {
        int limite = lerInteiro("Dimensao maxima (largura e altura)", 100);
        while (limite <= 0 || limite > 10000) {
            std::cout << "Informe um limite entre 1 e 10000.\n";
            limite = lerInteiro("Dimensao maxima", 100);
        }
        std::mt19937 gerador(std::random_device{}());
        std::uniform_int_distribution<int> distribuicao(1, limite);
        preset.setLargura(distribuicao(gerador));
        preset.setAltura(distribuicao(gerador));
        std::cout << "Dimensoes sorteadas: " << preset.getLargura()
                  << 'x' << preset.getAltura() << '\n';
    }

    preset.setLimiteTurnos(lerInteiro(
        "Limite de turnos (0 = sem limite)", preset.getLimiteTurnos()));

    int modoPopulacao = lerInteiro(
        "Populacao: 1=quantidades manuais, 2=sortear distribuicao", 1);
    while (modoPopulacao != 1 && modoPopulacao != 2)
        modoPopulacao = lerInteiro("Escolha 1 ou 2", 1);

    if (modoPopulacao == 1) {
        preset.setQuantidadeRaposas(lerInteiro("Quantidade de raposas", preset.getQuantidadeRaposas()));
        preset.setQuantidadeAguias(lerInteiro("Quantidade de aguias", preset.getQuantidadeAguias()));
        preset.setQuantidadeCobras(lerInteiro("Quantidade de cobras", preset.getQuantidadeCobras()));
        preset.setQuantidadeGalinhas(lerInteiro("Quantidade de galinhas", preset.getQuantidadeGalinhas()));
        preset.setQuantidadeCoelhos(lerInteiro("Quantidade de coelhos", preset.getQuantidadeCoelhos()));
        preset.setQuantidadePlantas(lerInteiro("Quantidade de plantas", preset.getQuantidadePlantas()));
    } else {
        const long long capacidade = preset.getCapacidadeMapa();
        const int maximoSeguro = static_cast<int>(std::min<long long>(capacidade, 1000000));
        int maximo = lerInteiro("Limite maximo total de individuos a sortear", maximoSeguro);
        while (maximo < 0 || maximo > maximoSeguro) {
            std::cout << "Informe um valor entre 0 e " << maximoSeguro << ".\n";
            maximo = lerInteiro("Limite maximo total", maximoSeguro);
        }
        std::mt19937 gerador(std::random_device{}());
        std::uniform_int_distribution<int> totalDist(0, maximo);
        std::uniform_int_distribution<int> especieDist(0, 5);
        std::array<int, 6> quantidades{};
        const int total = totalDist(gerador);
        for (int i = 0; i < total; ++i)
            ++quantidades[static_cast<std::size_t>(especieDist(gerador))];

        preset.setQuantidadeRaposas(quantidades[static_cast<std::size_t>(Especie::RAPOSA)]);
        preset.setQuantidadeAguias(quantidades[static_cast<std::size_t>(Especie::AGUIA)]);
        preset.setQuantidadeCobras(quantidades[static_cast<std::size_t>(Especie::COBRA)]);
        preset.setQuantidadeGalinhas(quantidades[static_cast<std::size_t>(Especie::GALINHA)]);
        preset.setQuantidadeCoelhos(quantidades[static_cast<std::size_t>(Especie::COELHO)]);
        preset.setQuantidadePlantas(quantidades[static_cast<std::size_t>(Especie::PLANTA)]);
        std::cout << "Distribuicao sorteada (" << total << " individuos):\n"
                  << "Raposas: " << preset.getQuantidadeRaposas()
                  << " | Aguias: " << preset.getQuantidadeAguias()
                  << " | Cobras: " << preset.getQuantidadeCobras()
                  << " | Galinhas: " << preset.getQuantidadeGalinhas()
                  << " | Coelhos: " << preset.getQuantidadeCoelhos()
                  << " | Plantas: " << preset.getQuantidadePlantas() << '\n';
    }

    preset.setEncerrarPorExtincao(lerBooleano(
        "Encerrar quando todos os animais morrerem?", preset.getEncerrarPorExtincao()));
    preset.setEncerrarPorCadeiaQuebrada(lerBooleano(
        "Encerrar quando a cadeia alimentar quebrar?", preset.getEncerrarPorCadeiaQuebrada()));
    preset.setModoAutomatico(lerBooleano(
        "Executar automaticamente?", preset.getModoAutomatico()));
    preset.setIntervaloTurnosMs(lerInteiro(
        "Intervalo entre turnos automaticos (ms)", preset.getIntervaloTurnosMs()));
}

bool PainelDeMenu::confirmarPreset(Preset& preset) {
    while (true) {
        limparTela();
        std::cout << "========================================\n"
                  << "         CONFIGURACAO DO PRESET\n"
                  << "========================================\n\n"
                  << "Nome: " << preset.getNome() << '\n'
                  << "Mapa: " << preset.getLargura() << 'x' << preset.getAltura() << '\n'
                  << "Animais: " << preset.getQuantidadeTotalAnimais()
                  << " / " << preset.getCapacidadeMapa() << '\n'
                  << "Plantas: " << preset.getQuantidadePlantas()
                  << " / " << preset.getCapacidadeMapa() << '\n'
                  << "Raposas: " << preset.getQuantidadeRaposas()
                  << " | Aguias: " << preset.getQuantidadeAguias()
                  << " | Cobras: " << preset.getQuantidadeCobras() << '\n'
                  << "Galinhas: " << preset.getQuantidadeGalinhas()
                  << " | Coelhos: " << preset.getQuantidadeCoelhos() << '\n'
                  << "Limite de turnos: " << (preset.getLimiteTurnos() == 0
                      ? "sem limite" : std::to_string(preset.getLimiteTurnos())) << '\n'
                  << "Modo automatico: " << (preset.getModoAutomatico() ? "sim" : "nao")
                  << " | Intervalo: " << preset.getIntervaloTurnosMs() << " ms\n"
                  << "Encerrar por extincao: " << (preset.getEncerrarPorExtincao() ? "sim" : "nao") << '\n'
                  << "Encerrar por cadeia quebrada: " << (preset.getEncerrarPorCadeiaQuebrada() ? "sim" : "nao") << "\n\n";

        if (!preset.validar()) {
            std::cout << "Preset invalido: revise dimensoes, quantidades, limite e intervalo.\n\n";
        }
        std::cout << "1. Iniciar simulacao\n2. Editar preset\n0. Voltar ao menu\n";
        const int opcao = lerInteiro("Opcao", 1);
        if (opcao == 0) return false;
        if (opcao == 2) {
            configurarPreset(preset);
            continue;
        }
        if (opcao == 1 && preset.validar()) return true;
        std::cout << "Nao e possivel iniciar: preset invalido ou opcao desconhecida.\n";
        aguardarEnter();
    }
}

int PainelDeMenu::selecionarItem(const std::string& titulo,
                                 const std::vector<std::string>& itens) {
    limparTela();
    std::cout << titulo << "\n\n";
    if (itens.empty()) {
        std::cout << "Nenhum item disponivel.\n";
        aguardarEnter();
        return 0;
    }
    for (std::size_t i = 0; i < itens.size(); ++i)
        std::cout << '[' << (i + 1) << "] " << itens[i] << '\n';
    std::cout << "[0] Voltar\n";
    int escolha = lerInteiro("Selecione", 1);
    while (escolha < 0 || static_cast<std::size_t>(escolha) > itens.size())
        escolha = lerInteiro("Opcao fora da lista", 0);
    return escolha;
}

int PainelDeMenu::selecionarExecucao(
    const std::vector<Persistencia::ResumoExecucao>& execucoes) {
    limparTela();
    std::cout << "HISTORICO DE SIMULACOES (" << execucoes.size() << ")\n\n";
    if (execucoes.empty()) {
        std::cout << "Nenhuma execucao registrada.\n";
        aguardarEnter();
        return 0;
    }
    for (const auto& e : execucoes) {
        std::cout << "[#" << e.id << "] " << e.nomePreset
                  << " | inicio: " << e.dataInicio
                  << " | mapa: " << e.largura << 'x' << e.altura
                  << " | turno final: " << e.turnoFinal
                  << " | " << (e.dataFim.empty() ? "em andamento" : e.motivoEncerramento)
                  << '\n';
    }
    return lerInteiro("ID da execucao para consultar (0 para voltar)", 0);
}

void PainelDeMenu::exibirCatalogos(
    const std::vector<std::string>& presetsTxt,
    const std::vector<std::string>& presetsSqlite,
    const std::vector<Persistencia::ResumoExecucao>& execucoes) {
    limparTela();
    std::cout << "CATALOGO DE PRESETS E EXECUCOES\n\n"
              << "PRESETS DO TXT (" << presetsTxt.size() << ")\n";
    if (presetsTxt.empty()) std::cout << "  Nenhum preset TXT salvo.\n";
    for (const auto& p : presetsTxt) std::cout << "  - " << p << '\n';

    std::cout << "\nPRESETS DO SQLITE (" << presetsSqlite.size() << ")\n";
    if (presetsSqlite.empty()) std::cout << "  Nenhum preset SQLite salvo.\n";
    for (const auto& p : presetsSqlite) std::cout << "  - " << p << '\n';

    std::cout << "\nEXECUCOES REGISTRADAS (" << execucoes.size() << ")\n";
    if (execucoes.empty()) std::cout << "  Nenhuma simulacao executada.\n";
    for (const auto& e : execucoes)
        std::cout << "  [#" << e.id << "] " << e.nomePreset
                  << " | " << e.dataInicio
                  << " | " << e.largura << 'x' << e.altura
                  << " | turno " << e.turnoFinal << '\n';
}

void PainelDeMenu::exibirDetalhes(const Persistencia::DetalhesExecucao& d) {
    const auto& r = d.resumo;
    const auto& p = d.preset;
    limparTela();
    std::cout << "============================================================\n"
              << "DETALHES DA SIMULACAO #" << r.id << '\n'
              << "============================================================\n"
              << "Preset: " << r.nomePreset << '\n'
              << "Inicio: " << r.dataInicio << '\n'
              << "Fim: " << (r.dataFim.empty() ? "execucao nao finalizada" : r.dataFim) << '\n'
              << "Diretorio TXT: " << r.diretorioTxt << '\n'
              << "Mapa: " << r.largura << 'x' << r.altura << '\n'
              << "Turno final: " << r.turnoFinal << '\n'
              << "Motivo: " << (r.motivoEncerramento.empty() ? "nao registrado" : r.motivoEncerramento)
              << "\n\nPRESET\n"
              << "Nome: " << p.getNome() << '\n'
              << "Limite de turnos: " << p.getLimiteTurnos() << '\n'
              << "Raposas: " << p.getQuantidadeRaposas() << '\n'
              << "Aguias: " << p.getQuantidadeAguias() << '\n'
              << "Cobras: " << p.getQuantidadeCobras() << '\n'
              << "Galinhas: " << p.getQuantidadeGalinhas() << '\n'
              << "Coelhos: " << p.getQuantidadeCoelhos() << '\n'
              << "Plantas: " << p.getQuantidadePlantas() << '\n'
              << "Encerrar por extincao: " << (p.getEncerrarPorExtincao() ? "sim" : "nao") << '\n'
              << "Encerrar por cadeia: " << (p.getEncerrarPorCadeiaQuebrada() ? "sim" : "nao") << '\n'
              << "Modo automatico: " << (p.getModoAutomatico() ? "sim" : "nao") << '\n'
              << "Intervalo: " << p.getIntervaloTurnosMs() << " ms\n\n";

    std::cout << "ANIMAIS NO ESTADO FINAL (" << d.animais.size() << ")\n";
    for (const auto& a : d.animais)
        std::cout << '#' << a.id << " | " << a.especie << " | (" << a.x << ',' << a.y
                  << ") | energia " << a.energia << " | velocidade " << a.velocidadeMaxima
                  << " | visao " << a.raioVisao << " | ataque " << a.alcanceAtaque
                  << " | reproducao " << a.taxaReproducao << '\n';
    if (d.animais.empty()) std::cout << "  Nenhum animal no estado final.\n";

    std::cout << "\nVEGETAIS NO ESTADO FINAL (" << d.vegetais.size() << ")\n";
    for (const auto& v : d.vegetais)
        std::cout << '#' << v.id << " | (" << v.x << ',' << v.y << ") | energia " << v.energia
                  << " | energia/turno " << v.energiaPorTurno
                  << " | energia minima " << v.energiaMinimaReproducao
                  << " | energia/semente " << v.energiaPorSemente
                  << " | max sementes " << v.quantidadeMaximaSementes
                  << " | raio " << v.raioDispersao
                  << " | reproducao " << v.taxaReproducao << '\n';
    if (d.vegetais.empty()) std::cout << "  Nenhum vegetal no estado final.\n";

    std::cout << "\nEVENTOS (" << d.eventos.size() << ")\n";
    for (const auto& e : d.eventos)
        std::cout << "[evento " << e.id << " | turno " << e.turno << "] " << e.mensagem << '\n';
    if (d.eventos.empty()) std::cout << "  Nenhum evento registrado.\n";
}

void PainelDeMenu::exibirLogs(const std::vector<std::string>& eventos) {
    limparTela();
    std::cout << "HISTORICO DE EVENTOS (" << eventos.size() << ")\n\n";
    if (eventos.empty()) std::cout << "Nenhum evento registrado.\n";
    for (const auto& evento : eventos) std::cout << evento << '\n';
    aguardarEnter();
}

void PainelDeMenu::exibirResumoFinal(const std::string& motivo,
                                    const std::string& diretorio,
                                    int idExecucao,
                                    std::size_t animais,
                                    std::size_t vegetais,
                                    std::size_t eventos) {
    limparTela();
    std::cout << "========================================\n"
              << "           SIMULACAO ENCERRADA\n"
              << "========================================\n\n"
              << "Motivo: " << motivo << "\n\n"
              << "Animais salvos: " << animais << '\n'
              << "Vegetais salvos: " << vegetais << '\n'
              << "Eventos salvos: " << eventos << '\n'
              << "Diretorio TXT: " << diretorio << '\n'
              << "Banco SQLite: data/simulacoes.db\n"
              << "ID da execucao: " << idExecucao << '\n';
}

void PainelDeMenu::aguardarEnter(const std::string& mensagem) {
    std::cout << "\n" << mensagem;
    std::string pausa;
    if (!std::getline(std::cin, pausa)) std::cin.clear();
}

} // namespace Paineis
