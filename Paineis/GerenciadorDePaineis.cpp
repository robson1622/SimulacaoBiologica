#include "GerenciadorDePaineis.h"

#include <algorithm>
#include <iostream>

namespace Paineis {

GerenciadorDePaineis::GerenciadorDePaineis(uint32_t largura, uint32_t altura)
    : estadoAtual(EstadoDoSistema::EXIBINDO_PAINEL_DE_MENU),
      largura(largura), altura(altura),
      pMenu(largura, altura),
      pControle(LARGURA_LATERAL, ALTURA_CONTROLE),
      pSimulacao(0, 0),
      pInformacoes(LARGURA_LATERAL, ALTURA_INFO) {}

GerenciadorDePaineis& GerenciadorDePaineis::instancia(uint32_t largura, uint32_t altura) {
    static GerenciadorDePaineis g(largura, altura);
    return g;
}

bool GerenciadorDePaineis::rodando() const {
    return estadoAtual != EstadoDoSistema::FECHANDO_SISTEMA;
}

void GerenciadorDePaineis::atualizar() {
    switch (estadoAtual) {
        case EstadoDoSistema::EXIBINDO_PAINEL_DE_MENU: atualizarMenu();         break;
        case EstadoDoSistema::CARREGANDO_PRESET:       carregarPreset();        break;
        case EstadoDoSistema::SIMULANDO:
        case EstadoDoSistema::PAUSADO:                 atualizarSimulacao();    break;
        case EstadoDoSistema::SIMULACAO_FINALIZADA:    mostrarFimDaSimulacao(); break;
        case EstadoDoSistema::FECHANDO_SISTEMA:        break;
        default: estadoAtual = EstadoDoSistema::EXIBINDO_PAINEL_DE_MENU;        break;
    }
}

void GerenciadorDePaineis::atualizarMenu() {
    pMenu.executar(preset);
    switch (pMenu.getUltimaAcao()) {
        case PainelDeMenu::Acao::INICIAR_SIMULACAO: iniciarSimulacao(); break;
        case PainelDeMenu::Acao::CARREGAR_PRESET:   estadoAtual = EstadoDoSistema::CARREGANDO_PRESET; break;
        case PainelDeMenu::Acao::SAIR:              estadoAtual = EstadoDoSistema::FECHANDO_SISTEMA; break;
        default: break;
    }
}

void GerenciadorDePaineis::carregarPreset() {
    Preset novo;
    std::string erro;
    if (presetDAO.carregar(preset.nomePreset, novo, erro)) {
        preset = novo;
        iniciarSimulacao();
    } else {
        pMenu.setMensagem("Falha ao carregar preset: " + erro);
        estadoAtual = EstadoDoSistema::EXIBINDO_PAINEL_DE_MENU;
    }
}

void GerenciadorDePaineis::voltarAoMenu(const std::string& aviso) {
    if (!aviso.empty()) pMenu.setMensagem(aviso);
    estadoAtual = EstadoDoSistema::EXIBINDO_PAINEL_DE_MENU;
}

void GerenciadorDePaineis::iniciarSimulacao() {
    std::string erro;
    if (!preset.validar(erro)) return voltarAoMenu(erro);

    const uint32_t n = preset.tamanhoJanela;
    const uint32_t colsNecessarias = (2 * n + 2) + 2 + LARGURA_LATERAL;
    const uint32_t linhasNecessarias = std::max(n + 2, ALTURA_INFO + 1 + ALTURA_CONTROLE);
    if (colsNecessarias > largura || linhasNecessarias > altura) {
        std::cout << "\e[8;" << linhasNecessarias << ";" << colsNecessarias << "t" << std::flush;
        largura = colsNecessarias;
        altura  = linhasNecessarias;
    }

    simulacao = std::make_unique<GerenciadorSimulacao>(preset);

    pSimulacao.setSimulacao(simulacao.get());
    pSimulacao.setCursor(&pControle.getCursor());
    pSimulacao.setOrigem(1, 1);

    const uint32_t xLateral = pSimulacao.getLargura() + 2;
    pInformacoes.setSimulacao(simulacao.get());
    pInformacoes.setOrigem(xLateral, 1);
    pControle.setSimulacao(simulacao.get());
    pControle.setOrigem(xLateral, ALTURA_INFO + 2);

    modoCru = std::make_unique<Terminal::ModoCru>();
    Terminal::esconderCursor();
    Terminal::limparTela();
    ultimaIteracao = Relogio::now();
    estadoAtual = EstadoDoSistema::SIMULANDO;
}

void GerenciadorDePaineis::atualizarSimulacao() {
    pSimulacao.desenhar();
    pInformacoes.desenhar();
    pControle.desenhar();
    std::cout << std::flush;

    using ms = std::chrono::milliseconds;
    uint32_t v = simulacao->getVelocidade();
    int espera = 100;
    if (v > 0) {
        auto periodo = ms(1000 / v);
        auto decorrido = std::chrono::duration_cast<ms>(Relogio::now() - ultimaIteracao);
        espera = static_cast<int>(std::clamp<long long>((periodo - decorrido).count(), 0, 200));
    }

    auto tecla = Terminal::lerTecla(espera);
    if (tecla != Terminal::Tecla::NENHUMA &&
        pControle.processarTecla(tecla) == PainelDeControle::Comando::ENCERRAR)
        simulacao->encerrar();

    v = simulacao->getVelocidade();
    if (v > 0 && !simulacao->terminou() &&
        Relogio::now() - ultimaIteracao >= ms(1000 / v)) {
        simulacao->iterar();
        ultimaIteracao = Relogio::now();
    }

    if (simulacao->encerradaPeloUsuario()) {
        liberarSimulacao();
        voltarAoMenu();
    } else if (simulacao->terminou()) {
        estadoAtual = EstadoDoSistema::SIMULACAO_FINALIZADA;
    } else {
        estadoAtual = (v == 0) ? EstadoDoSistema::PAUSADO : EstadoDoSistema::SIMULANDO;
    }
}

void GerenciadorDePaineis::mostrarFimDaSimulacao() {
    modoCru.reset();
    Terminal::mostrarCursor();
    Terminal::limparTela();
    std::cout << "=== SIMULACAO FINALIZADA ===\n\n"
              << "Motivo: " << simulacao->motivoTermino() << "\n"
              << "Iteracoes executadas: " << simulacao->getIteracao() << "\n\n"
              << "Pressione qualquer tecla para voltar ao menu...\n" << std::flush;
    Terminal::lerTecla();
    liberarSimulacao();
    voltarAoMenu();
}

void GerenciadorDePaineis::liberarSimulacao() {
    modoCru.reset();
    Terminal::mostrarCursor();
    pSimulacao.setSimulacao(nullptr);
    pInformacoes.setSimulacao(nullptr);
    pControle.setSimulacao(nullptr);
    simulacao.reset();
}

} // namespace Paineis