#include "Simulacao/GerenciadorSimulacao.hpp"
#include "Simulacao/Especie.hpp"
#include "Persistencia/GerenciadorDePersistencia.hpp"

#include "Preset.hpp"

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>
#include <filesystem>
#include <chrono>
#include <thread>
#include <limits>
#include <stdexcept>
#include <algorithm>

using namespace Simulacao;
using namespace Persistencia;

// ==================================================
// LIMPEZA DO TERMINAL
// ==================================================

void limparTerminal() {
    std::cout << "\033[2J\033[H";
}

// ==================================================
// LEITURA DE INTEIROS
// ==================================================

int lerInteiro() {

    int valor;

    while (!(std::cin >> valor)) {

        if (std::cin.eof()) {
            throw std::runtime_error(
                "Entrada encerrada"
            );
        }

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout << "Valor invalido. Tente novamente: ";
    }

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n'
    );

    return valor;
}

// ==================================================
// SELECAO DO FORMATO DE PERSISTENCIA
// ==================================================

FormatoPersistencia selecionarFormato() {

    std::cout << "\n====================================\n";
    std::cout << "       SIMULACAO BIOLOGICA\n";
    std::cout << "====================================\n\n";

    std::cout << "FORMATO DE PERSISTENCIA\n\n";
    std::cout << "[1] Arquivos TXT\n";
    std::cout << "[2] Banco de dados SQLite\n";

    while (true) {

        std::cout << "\nSelecione: ";

        int opcao = lerInteiro();

        if (opcao == 1) {
            return FormatoPersistencia::TXT;
        }

        if (opcao == 2) {
            return FormatoPersistencia::SQL;
        }

        std::cout << "Opcao invalida.\n";
    }
}

// ==================================================
// SELECAO DO PRESET
// ==================================================

std::unique_ptr<Preset> selecionarPreset(
    FormatoPersistencia formato
) {

    std::filesystem::create_directories("data");

    GerenciadorDePersistencia dao(
        nullptr,
        nullptr,
        "data",
        formato
    );

    auto presets = dao.carregarPresets();

    // Cria um preset caso o arquivo esteja vazio.

    if (presets.empty()) {

        Preset padrao;

        if (!dao.salvarPreset(padrao)) {
            throw std::runtime_error(
                "Nao foi possivel criar o preset padrao"
            );
        }

        presets = dao.carregarPresets();
    }

    std::vector<std::unique_ptr<Preset>> opcoes;

    for (auto& preset : presets) {
        opcoes.push_back(std::move(preset));
    }

    std::cout << "\n====================================\n";
    std::cout << "       SIMULACAO BIOLOGICA\n";
    std::cout << "====================================\n\n";

    std::cout << "PRESETS DISPONIVEIS\n\n";

    for (std::size_t i = 0; i < opcoes.size(); ++i) {

        const auto& preset = opcoes[i];

        std::cout
            << "[" << i + 1 << "] "
            << preset->getNome()
            << " | Mapa: "
            << preset->getLargura()
            << "x"
            << preset->getAltura()
            << " | Populacao: "
            << preset->getQuantidadeTotalSeresVivos()
            << '\n';
    }

    std::cout << "[0] Sair\n";

    while (true) {

        std::cout << "\nSelecione um preset: ";

        int opcao = lerInteiro();

        if (opcao == 0) {
            return nullptr;
        }

        if (opcao > 0 &&
            static_cast<std::size_t>(opcao)
                <= opcoes.size()) {

            return std::move(opcoes[opcao - 1]);
        }

        std::cout << "Opcao invalida.\n";
    }
}

// ==================================================
// CRIACAO DO DIRETORIO DA SIMULACAO
// ==================================================

std::string criarDiretorioSimulacao() {

    namespace fs = std::filesystem;

    fs::create_directories("data/simulacoes");

    int id = 1;

    while (true) {

        fs::path caminho =
            fs::path("data/simulacoes") /
            ("simulacao_" + std::to_string(id));

        if (fs::create_directory(caminho)) {
            return caminho.string();
        }

        if (id == std::numeric_limits<int>::max()) {
            throw std::overflow_error(
                "Limite de simulacoes atingido"
            );
        }

        ++id;
    }
}

// ==================================================
// GERACAO DA POPULACAO INICIAL
// ==================================================

void gerarPopulacao(
    GerenciadorSimulacao& simulacao,
    const Preset& preset
) {

    simulacao.gerarPopulacaoAleatoria(
        Especie::RAPOSA,
        preset.getQuantidadeRaposas()
    );

    simulacao.gerarPopulacaoAleatoria(
        Especie::AGUIA,
        preset.getQuantidadeAguias()
    );

    simulacao.gerarPopulacaoAleatoria(
        Especie::COBRA,
        preset.getQuantidadeCobras()
    );

    simulacao.gerarPopulacaoAleatoria(
        Especie::GALINHA,
        preset.getQuantidadeGalinhas()
    );

    simulacao.gerarPopulacaoAleatoria(
        Especie::COELHO,
        preset.getQuantidadeCoelhos()
    );

    simulacao.gerarPopulacaoAleatoria(
        Especie::PLANTA,
        preset.getQuantidadePlantas()
    );
}

// ==================================================
// CONTAGEM POR ESPECIE
// ==================================================

std::size_t contarEspecie(
    const GerenciadorSimulacao& simulacao,
    Especie especie
) {

    std::size_t quantidade = 0;

    for (const auto& ser : simulacao.getSeresVivos()) {

        if (ser->getEspecie() == especie) {
            ++quantidade;
        }
    }

    return quantidade;
}

// ==================================================
// PAINEL DE INFORMACOES
// ==================================================

std::vector<std::string> gerarPainel(
    const GerenciadorSimulacao& simulacao,
    const Preset& preset,
    bool automatico
) {

    return {

        "INFORMACOES DA SIMULACAO",

        "----------------------------",

        "Preset: " + preset.getNome(),

        "Turno: " +
            std::to_string(simulacao.getTurno()),

        "Modo: " +
            std::string(
                automatico ? "Automatico" : "Manual"
            ),

        "",

        "POPULACAO",

        "🦊 Raposas: " +
            std::to_string(
                contarEspecie(simulacao, Especie::RAPOSA)
            ),

        "🦅 Aguias: " +
            std::to_string(
                contarEspecie(simulacao, Especie::AGUIA)
            ),

        "🐍 Cobras: " +
            std::to_string(
                contarEspecie(simulacao, Especie::COBRA)
            ),

        "🐔 Galinhas: " +
            std::to_string(
                contarEspecie(simulacao, Especie::GALINHA)
            ),

        "🐇 Coelhos: " +
            std::to_string(
                contarEspecie(simulacao, Especie::COELHO)
            ),

        "🌿 Plantas: " +
            std::to_string(
                contarEspecie(simulacao, Especie::PLANTA)
            ),

        "",

        "Total: " +
            std::to_string(
                simulacao.getSeresVivos().size()
            ),

        "",

        "CONTROLES",

        "[ENTER] Proximo turno",
        "[A] Modo automatico",
        "[L] Consultar logs",
        "[Q] Encerrar"
    };
}

// ==================================================
// RENDERIZACAO DA SIMULACAO
// ==================================================

void renderizar(
    const GerenciadorSimulacao& simulacao,
    const Preset& preset,
    bool automatico
) {

    limparTerminal();

    auto painel = gerarPainel(
        simulacao,
        preset,
        automatico
    );

    std::cout
        << "========== SIMULACAO BIOLOGICA ==========\n\n";

    std::size_t altura =
        static_cast<std::size_t>(preset.getAltura());

    std::size_t totalLinhas =
        std::max(altura, painel.size());

    for (std::size_t y = 0; y < totalLinhas; ++y) {

        if (y < altura) {

            for (int x = 0; x < preset.getLargura(); ++x) {

                const auto* ser =
                    simulacao.buscarSerVivo(
                        Vetor(x, static_cast<int>(y))
                    );

                if (ser) {
                    std::cout << ser->renderizar();
                } else {
                    std::cout << "⬜";
                }
            }

        } else {

            std::cout << std::string(
                static_cast<std::size_t>(
                    preset.getLargura()
                ) * 2,
                ' '
            );
        }

        std::cout << "  │  ";

        if (y < painel.size()) {
            std::cout << painel[y];
        }

        std::cout << '\n';
    }

    std::cout << '\n';
}

// ==================================================
// PERSISTENCIA DOS NOVOS EVENTOS
// ==================================================

void persistirEventos(
    const GerenciadorSimulacao& simulacao,
    GerenciadorDePersistencia& persistencia,
    std::size_t& eventosSalvos
) {

    const auto& eventos = simulacao.getEventos();

    if (eventosSalvos > eventos.size()) {

        throw std::runtime_error(
            "Historico de eventos foi alterado"
        );
    }

    if (eventosSalvos == eventos.size()) {
        return;
    }

    std::vector<std::string> novosEventos(
        eventos.begin() + eventosSalvos,
        eventos.end()
    );

    if (!persistencia.salvarEventos(novosEventos)) {

        throw std::runtime_error(
            "Falha ao persistir eventos"
        );
    }

    eventosSalvos = eventos.size();
}

// ==================================================
// CONSULTA DOS LOGS PERSISTIDOS
// ==================================================

void exibirLogs(
    GerenciadorDePersistencia& persistencia
) {

    limparTerminal();

    std::cout << "========== HISTORICO DE EVENTOS ==========\n\n";

    auto eventos = persistencia.carregarEventos();

    if (eventos.empty()) {

        std::cout << "Nenhum evento registrado.\n";

    } else {

        for (const auto& evento : eventos) {
            std::cout << *evento << '\n';
        }
    }

    std::cout << "\nTotal de eventos: "
              << eventos.size()
              << '\n';

    std::cout << "\nPressione ENTER para retornar.";

    std::string entrada;

    std::getline(std::cin, entrada);
}

// ==================================================
// EXIBICAO DOS ULTIMOS EVENTOS
// ==================================================

void exibirUltimosEventos(
    const GerenciadorSimulacao& simulacao
) {

    const auto& eventos = simulacao.getEventos();

    std::cout << "ULTIMOS EVENTOS\n";
    std::cout << "----------------------------------------\n";

    if (eventos.empty()) {

        std::cout << "Nenhum evento registrado.\n";

        return;
    }

    std::size_t inicio =
        eventos.size() > 5
            ? eventos.size() - 5
            : 0;

    for (std::size_t i = inicio;
         i < eventos.size();
         ++i) {

        std::cout << eventos[i] << '\n';
    }

    std::cout << '\n';
}

// ==================================================
// RESUMO FINAL
// ==================================================

void exibirResumoFinal(
    GerenciadorDePersistencia& persistencia,
    const std::string& diretorio,
    const std::string& motivo,
    FormatoPersistencia formato
) {

    auto animais = persistencia.carregarAnimais();
    auto vegetais = persistencia.carregarVegetais();
    auto presets = persistencia.carregarPresets();
    auto eventos = persistencia.carregarEventos();

    limparTerminal();

    std::cout << "====================================\n";
    std::cout << "        SIMULACAO ENCERRADA\n";
    std::cout << "====================================\n\n";

    std::cout << "Motivo: " << motivo << "\n\n";

    std::cout << "Formato: "
              << (formato == FormatoPersistencia::SQL
                    ? "SQLite"
                    : "TXT")
              << "\n\n";

    std::cout << "REGISTROS RECUPERADOS\n\n";

    std::cout
        << "Animais: " << animais.size() << '\n'
        << "Vegetais: " << vegetais.size() << '\n'
        << "Presets: " << presets.size() << '\n'
        << "Eventos: " << eventos.size() << '\n';

    std::cout << "\nArquivos gerados em:\n";

    if (formato == FormatoPersistencia::SQL) {

        std::cout << diretorio
                  << "/simulacao.db\n";

    } else {

        std::cout
            << diretorio << "/animais.txt\n"
            << diretorio << "/vegetais.txt\n"
            << diretorio << "/presets.txt\n"
            << diretorio << "/eventos.txt\n";
    }

    std::cout << "\nSimulacao finalizada com sucesso.\n";
}

// ==================================================
// MAIN
// ==================================================

int main() {

    try {

        // 1. Carrega a configuracao inicial.

        FormatoPersistencia formato =
            selecionarFormato();

        auto preset = selecionarPreset(formato);

        if (!preset) {
            return 0;
        }

        if (!preset->validar()) {

            throw std::runtime_error(
                "Preset invalido"
            );
        }

        // 2. Inicializa a simulacao.

        GerenciadorSimulacao simulacao(
            preset->getLargura(),
            preset->getAltura()
        );

        gerarPopulacao(simulacao, *preset);

        if (simulacao.getSeresVivos().size() !=
            static_cast<std::size_t>(
                preset->getQuantidadeTotalSeresVivos()
            )) {

            throw std::runtime_error(
                "Populacao inicial incompleta"
            );
        }

        // 3. Inicializa a persistencia.

        std::string diretorio =
            criarDiretorioSimulacao();

        GerenciadorDePersistencia persistencia(
            &simulacao.getSeresVivos(),
            preset.get(),
            diretorio,
            formato
        );

        // 4. Registra o inicio da simulacao.

        if (!persistencia.salvarEvento(
            "Inicio da simulacao: " + preset->getNome()
        )) {

            throw std::runtime_error(
                "Falha ao registrar inicio"
            );
        }

        // 5. Variaveis de controle.

        bool automatico =
            preset->getModoAutomatico();

        bool executando = true;

        std::size_t eventosSalvos = 0;

        std::string motivo;

        // 6. Loop principal.

        while (executando) {

            renderizar(
                simulacao,
                *preset,
                automatico
            );

            exibirUltimosEventos(simulacao);

            motivo = simulacao.motivoEncerramento(
                preset->getLimiteTurnos(),
                preset->getEncerrarPorExtincao(),
                preset->getEncerrarPorCadeiaQuebrada()
            );

            if (!motivo.empty()) {
                break;
            }

            if (!automatico) {

                std::cout << "Comando: ";

                std::string comando;

                if (!std::getline(std::cin, comando)) {

                    motivo = "Entrada encerrada";

                    break;
                }

                if (comando == "q" || comando == "Q") {

                    motivo = "Encerramento pelo usuario";

                    executando = false;

                    continue;
                }

                if (comando == "l" || comando == "L") {

                    exibirLogs(persistencia);

                    continue;
                }

                if (comando == "a" || comando == "A") {

                    automatico = true;

                } else if (!comando.empty()) {

                    continue;
                }

            } else {

                std::this_thread::sleep_for(
                    std::chrono::milliseconds(
                        preset->getIntervaloTurnosMs()
                    )
                );
            }

            // Executa um turno completo.

            simulacao.executarTurno();

            // Persiste somente os novos eventos.

            persistirEventos(
                simulacao,
                persistencia,
                eventosSalvos
            );
        }

        // 7. Registra o encerramento.

        if (!persistencia.salvarEvento(
            "Encerramento: " + motivo
        )) {

            throw std::runtime_error(
                "Falha ao registrar encerramento"
            );
        }

        // 8. Salva a populacao final e o preset.

        if (!persistencia.save()) {

            throw std::runtime_error(
                "Falha ao salvar estado final"
            );
        }

        // 9. Recupera os registros para verificacao.

        exibirResumoFinal(
            persistencia,
            diretorio,
            motivo,
            formato
        );

        return 0;

    } catch (const std::exception& erro) {

        std::cerr
            << "\nERRO: "
            << erro.what()
            << '\n';

        return 1;
    }
}