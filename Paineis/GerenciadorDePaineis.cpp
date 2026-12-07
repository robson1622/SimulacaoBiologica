#include "GerenciadorDePaineis.h"

#include "../Persistencia/GerenciadorDePersistencia.hpp"

#include <algorithm>
#include <cerrno>
#include <cctype>
#include <filesystem>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

#if defined(__unix__) || defined(__APPLE__)
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>
#endif

namespace Paineis {
namespace {

class EntradaTerminal {
public:
    EntradaTerminal() {
#if defined(__unix__) || defined(__APPLE__)
        ehTerminal = ::isatty(STDIN_FILENO) == 1;
        if (ehTerminal) ativar();
#endif
    }

    ~EntradaTerminal() { restaurar(); }
    EntradaTerminal(const EntradaTerminal&) = delete;
    EntradaTerminal& operator=(const EntradaTerminal&) = delete;

    void suspender() { restaurar(); }
    void retomar() {
#if defined(__unix__) || defined(__APPLE__)
        if (ehTerminal) ativar();
#endif
    }

    int lerTecla(int timeoutMs) {
#if defined(__unix__) || defined(__APPLE__)
        if (ehTerminal) return lerTeclaTerminal(timeoutMs);
#else
        (void)timeoutMs;
#endif
        return lerLinha();
    }

private:
    bool ehTerminal = false;
#if defined(__unix__) || defined(__APPLE__)
    bool modoBrutoAtivo = false;
    termios configuracaoOriginal{};

    void ativar() {
        if (!ehTerminal || modoBrutoAtivo) return;
        if (::tcgetattr(STDIN_FILENO, &configuracaoOriginal) != 0) return;
        termios bruto = configuracaoOriginal;
        bruto.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
        bruto.c_iflag &= static_cast<tcflag_t>(~(IXON | ICRNL));
        bruto.c_cc[VMIN] = 1;
        bruto.c_cc[VTIME] = 0;
        if (::tcsetattr(STDIN_FILENO, TCSAFLUSH, &bruto) == 0)
            modoBrutoAtivo = true;
    }

    void restaurar() {
        if (!modoBrutoAtivo) return;
        ::tcsetattr(STDIN_FILENO, TCSAFLUSH, &configuracaoOriginal);
        modoBrutoAtivo = false;
    }

    bool aguardarEntrada(int timeoutMs) const {
        fd_set conjunto;
        FD_ZERO(&conjunto);
        FD_SET(STDIN_FILENO, &conjunto);
        timeval limite{};
        timeval* ptrLimite = nullptr;
        if (timeoutMs >= 0) {
            limite.tv_sec = timeoutMs / 1000;
            limite.tv_usec = (timeoutMs % 1000) * 1000;
            ptrLimite = &limite;
        }
        while (true) {
            const int resultado = ::select(STDIN_FILENO + 1, &conjunto, nullptr,
                                           nullptr, ptrLimite);
            if (resultado >= 0) return resultado > 0;
            if (errno != EINTR) return false;
            FD_ZERO(&conjunto);
            FD_SET(STDIN_FILENO, &conjunto);
        }
    }

    int lerByte() const {
        char byte = 0;
        const ssize_t quantidade = ::read(STDIN_FILENO, &byte, 1);
        if (quantidade == 0) return PainelDeControle::TECLA_FIM;
        if (quantidade < 0)
            return errno == EINTR ? PainelDeControle::TECLA_TIMEOUT
                                  : PainelDeControle::TECLA_FIM;
        return static_cast<unsigned char>(byte);
    }

    int lerTeclaTerminal(int timeoutMs) {
        if (!modoBrutoAtivo) ativar();
        if (!aguardarEntrada(timeoutMs))
            return timeoutMs >= 0 ? PainelDeControle::TECLA_TIMEOUT
                                  : PainelDeControle::TECLA_FIM;

        const int primeiro = lerByte();
        if (primeiro == PainelDeControle::TECLA_FIM) return primeiro;
        if (primeiro == '\r' || primeiro == '\n') return '\n';
        if (primeiro != 27)
            return static_cast<int>(std::toupper(static_cast<unsigned char>(primeiro)));

        if (!aguardarEntrada(60)) return 27;
        const int introdutor = lerByte();
        if (introdutor != '[' && introdutor != 'O') return 27;
        if (!aguardarEntrada(60)) return 27;
        switch (lerByte()) {
            case 'A': return PainelDeControle::TECLA_CIMA;
            case 'B': return PainelDeControle::TECLA_BAIXO;
            case 'D': return PainelDeControle::TECLA_ESQUERDA;
            case 'C': return PainelDeControle::TECLA_DIREITA;
            default: return 27;
        }
    }
#endif

    int lerLinha() {
        std::string entrada;
        if (!std::getline(std::cin, entrada)) return PainelDeControle::TECLA_FIM;
        if (entrada.empty()) return '\n';
        if (entrada == "\x1b[A" || entrada == "UP" || entrada == "up") return PainelDeControle::TECLA_CIMA;
        if (entrada == "\x1b[B" || entrada == "DOWN" || entrada == "down") return PainelDeControle::TECLA_BAIXO;
        if (entrada == "\x1b[D" || entrada == "LEFT" || entrada == "left") return PainelDeControle::TECLA_ESQUERDA;
        if (entrada == "\x1b[C" || entrada == "RIGHT" || entrada == "right") return PainelDeControle::TECLA_DIREITA;
        if (entrada.size() == 1)
            return static_cast<unsigned char>(std::toupper(
                static_cast<unsigned char>(entrada.front())));
        return 0;
    }
};

std::string rotuloPreset(const Preset& preset) {
    return preset.getNome() + " | mapa " + std::to_string(preset.getLargura()) + "x" +
           std::to_string(preset.getAltura()) + " | animais " +
           std::to_string(preset.getQuantidadeTotalAnimais()) + " | plantas " +
           std::to_string(preset.getQuantidadePlantas()) + " | turnos " +
           std::to_string(preset.getLimiteTurnos());
}

std::vector<std::string> rotulosPresets(
    const std::list<std::unique_ptr<Preset>>& presets) {
    std::vector<std::string> rotulos;
    rotulos.reserve(presets.size());
    for (const auto& preset : presets)
        if (preset) rotulos.push_back(rotuloPreset(*preset));
    return rotulos;
}

std::unique_ptr<Preset> retirarPreset(
    std::list<std::unique_ptr<Preset>>& presets, std::size_t indice) {
    if (indice >= presets.size()) return nullptr;
    auto it = presets.begin();
    std::advance(it, static_cast<long>(indice));
    auto selecionado = std::move(*it);
    presets.erase(it);
    return selecionado;
}

} // namespace

void GerenciadorDePaineis::setGSimulacao(Simulacao::GerenciadorSimulacao* simulacao) {
    largura = simulacao ? static_cast<unsigned int>(simulacao->getLargura()) : 0;
    altura = simulacao ? static_cast<unsigned int>(simulacao->getAltura()) : 0;
    pControle.setDimenssao(static_cast<int>(largura), static_cast<int>(altura));
    pInformacoes.setGS(simulacao);
    pSimulacao.setGS(simulacao);
}

bool GerenciadorDePaineis::confirmarEEditar(Preset& preset) {
    return pMenu.confirmarPreset(preset);
}

std::unique_ptr<Preset> GerenciadorDePaineis::selecionarPresetTxt(
    Persistencia::GerenciadorDePersistencia& persistencia) {
    auto presets = persistencia.carregarPresets();
    const auto rotulos = rotulosPresets(presets);
    const int escolha = pMenu.selecionarItem("PRESETS SALVOS EM TXT", rotulos);
    if (escolha <= 0) return nullptr;
    return retirarPreset(presets, static_cast<std::size_t>(escolha - 1));
}

std::unique_ptr<Preset> GerenciadorDePaineis::selecionarPresetSqlite(
    Persistencia::GerenciadorDePersistencia& persistencia) {
    auto presets = persistencia.carregarPresetsSqlite();
    const auto rotulos = rotulosPresets(presets);
    const int escolha = pMenu.selecionarItem("PRESETS SALVOS NO SQLITE", rotulos);
    if (escolha <= 0) return nullptr;
    return retirarPreset(presets, static_cast<std::size_t>(escolha - 1));
}

ResultadoMenuPrincipal GerenciadorDePaineis::selecionarPreset(
    Persistencia::GerenciadorDePersistencia& catalogo) {
    while (true) {
        const int opcao = pMenu.mostrarMenuPrincipal();
        if (opcao == 0) return {nullptr, true};

        if (opcao == 3) {
            const auto txt = catalogo.carregarPresets();
            const auto sqlite = catalogo.carregarPresetsSqlite();
            const auto execucoes = catalogo.listarExecucoes();
            pMenu.exibirCatalogos(rotulosPresets(txt), rotulosPresets(sqlite), execucoes);
            pMenu.aguardarEnter("Pressione ENTER para consultar o historico de simulacoes.");
            const int id = pMenu.selecionarExecucao(execucoes);
            if (id > 0) {
                Persistencia::DetalhesExecucao detalhes;
                if (catalogo.carregarDetalhesExecucao(id, detalhes))
                    pMenu.exibirDetalhes(detalhes);
                else
                    std::cout << "Nao foi possivel recuperar a execucao #" << id << ".\n";
                pMenu.aguardarEnter();
            }
            continue;
        }

        std::unique_ptr<Preset> preset;
        if (opcao == 1) {
            preset = std::make_unique<Preset>();
            pMenu.configurarPreset(*preset);
        } else if (opcao == 2) {
            const int origem = pMenu.mostrarMenuOrigemPreset();
            if (origem == 1) preset = selecionarPresetTxt(catalogo);
            else if (origem == 2) preset = selecionarPresetSqlite(catalogo);
            else continue;
            if (!preset) continue;
            if (PainelDeMenu::lerBooleano("Deseja editar o preset antes de iniciar?", false))
                pMenu.configurarPreset(*preset);
        } else {
            std::cout << "Opcao invalida.\n";
            pMenu.aguardarEnter();
            continue;
        }

        if (preset && confirmarEEditar(*preset))
            return {std::move(preset), false};
    }
}

void GerenciadorDePaineis::atualizar(bool modoAutomatico) {
    pInformacoes.preparar();
    const std::size_t linhas = std::max({
        static_cast<std::size_t>(altura),
        pInformacoes.getQuantidadeLinhas(),
        static_cast<std::size_t>(7)
    });

    limparTela();
    for (std::size_t linha = 0; linha < linhas; ++linha) {
        if (linha < altura) pSimulacao.atualizar(static_cast<unsigned int>(linha));
        else std::cout << std::string(static_cast<std::size_t>(largura) * 2, ' ');

        std::cout << "  |  ";
        pInformacoes.atualizar(static_cast<unsigned int>(linha));
        if (linha < 7) {
            std::cout << "  |  ";
            pControle.atualizar(static_cast<unsigned int>(linha), modoAutomatico);
        }
        std::cout << '\n';
    }
    std::cout << std::flush;
}

std::string GerenciadorDePaineis::executarSimulacao(
    Simulacao::GerenciadorSimulacao& simulacao,
    const Preset& preset,
    const std::function<void()>& aposExecutarTurno) {
    setGSimulacao(&simulacao);
    bool modoAutomatico = preset.getModoAutomatico();
    EntradaTerminal entrada;
    auto& cursor = Renderizacao::Cursor::getInstance();
    cursor.setPosicao(Vetor(0, 0));

    std::string motivo;
    while ((motivo = simulacao.motivoEncerramento(
                preset.getLimiteTurnos(),
                preset.getEncerrarPorCadeiaQuebrada(),
                preset.getEncerrarPorExtincao())).empty()) {
        atualizar(modoAutomatico);
        std::cout << "\n" << (modoAutomatico ? "Modo automatico (A alterna para manual)"
                                                : "Modo manual (ENTER avanca; A ativa automatico)")
                  << ". Use as setas para consultar uma celula.\n" << std::flush;

        const int tecla = entrada.lerTecla(
            modoAutomatico ? preset.getIntervaloTurnosMs() : -1);
        bool executarTurno = tecla == PainelDeControle::TECLA_TIMEOUT;
        if (!executarTurno) {
            const AcaoControle acao = pControle.processarTecla(tecla, modoAutomatico);
            switch (acao) {
                case AcaoControle::ENCERRAR:
                    motivo = tecla == PainelDeControle::TECLA_FIM
                        ? "Entrada encerrada" : "Encerramento pelo usuario";
                    break;
                case AcaoControle::CONSULTAR_LOGS: {
                    entrada.suspender();
                    pMenu.exibirLogs(simulacao.getEventos());
                    entrada.retomar();
                    break;
                }
                case AcaoControle::AVANCAR_TURNO:
                    executarTurno = true;
                    break;
                case AcaoControle::NENHUMA:
                    break;
            }
            if (!motivo.empty()) break;
            if (!executarTurno) continue;
        }

        simulacao.executarTurno();
        if (aposExecutarTurno) aposExecutarTurno();
    }

    if (motivo.empty()) motivo = "Encerramento pelo usuario";
    return motivo;
}

void GerenciadorDePaineis::exibirResumoFinal(
    const std::string& motivo,
    const std::string& diretorio,
    int idExecucao,
    std::size_t animais,
    std::size_t vegetais,
    std::size_t eventos) {
    pMenu.exibirResumoFinal(motivo, diretorio, idExecucao, animais, vegetais, eventos);
    pMenu.aguardarEnter("Pressione ENTER para voltar ao menu principal.");
}

} // namespace Paineis
