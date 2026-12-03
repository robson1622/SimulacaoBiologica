#ifndef GERENCIADOR_DE_PAINEIS_H
#define GERENCIADOR_DE_PAINEIS_H

#include <algorithm>
#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include "EstadosDoSistema.h"
#include "../Simulacao/GerenciadorSimulacao.h"
#include "PainelDeControle.h"
#include "PainelDeInformacoes.h"
#include "PainelDeMenu.h"
#include "PainelDeSimulacao.h"
#include "Preset.h"
#include "PresetDAO.h"
#include "Terminal.h"

namespace Paineis {

// Singleton. Uso: while (g.rodando()) g.atualizar();
// Cada chamada de atualizar() trata UM passo do estado atual.
class GerenciadorDePaineis {
    static constexpr uint32_t LARGURA_LATERAL = 44;   // info + controle
    static constexpr uint32_t ALTURA_INFO = 6;
    static constexpr uint32_t ALTURA_CONTROLE = 14;

    using Relogio = std::chrono::steady_clock;

    EstadoDoSistema estadoAtual;
    uint32_t largura;    // dimensoes do terminal
    uint32_t altura;
    Preset preset;
    PresetDAOTxt presetDAO;
    PainelDeMenu pMenu;
    PainelDeControle pControle;
    PainelDeSimulacao pSimulacao;
    PainelDeInformacoes pInformacoes;
    std::unique_ptr<GerenciadorSimulacao> simulacao;
    std::unique_ptr<Terminal::ModoCru> modoCru;      // ativo so durante a simulacao
    Relogio::time_point ultimaIteracao;

    GerenciadorDePaineis(uint32_t largura, uint32_t altura)
        : estadoAtual(EstadoDoSistema::EXIBINDO_PAINEL_DE_MENU),
          largura(largura), altura(altura),
          pMenu(largura, altura),
          pControle(LARGURA_LATERAL, ALTURA_CONTROLE),
          pSimulacao(0, 0),
          pInformacoes(LARGURA_LATERAL, ALTURA_INFO) {}

public:
    static GerenciadorDePaineis& instancia(uint32_t largura = 120, uint32_t altura = 40) {
        static GerenciadorDePaineis g(largura, altura);
        return g;
    }
    GerenciadorDePaineis(const GerenciadorDePaineis&) = delete;
    GerenciadorDePaineis& operator=(const GerenciadorDePaineis&) = delete;

    bool rodando() const { return estadoAtual != EstadoDoSistema::FECHANDO_SISTEMA; }

    void atualizar() {
        switch (estadoAtual) {
            case EstadoDoSistema::EXIBINDO_PAINEL_DE_MENU:  atualizarMenu();   break;
            case EstadoDoSistema::CARREGANDO_PRESET:        carregarPreset();  break;
            case EstadoDoSistema::SIMULANDO:
            case EstadoDoSistema::PAUSADO:                  atualizarSimulacao(); break;
            case EstadoDoSistema::SIMULACAO_FINALIZADA:     mostrarFimDaSimulacao(); break;
            case EstadoDoSistema::FECHANDO_SISTEMA:         break;
            default: estadoAtual = EstadoDoSistema::EXIBINDO_PAINEL_DE_MENU; break;
        }
    }

private:
    void atualizarMenu() {
        pMenu.executar(preset);
        switch (pMenu.getUltimaAcao()) {
            case PainelDeMenu::Acao::INICIAR_SIMULACAO: iniciarSimulacao(); break;
            case PainelDeMenu::Acao::CARREGAR_PRESET:   estadoAtual = EstadoDoSistema::CARREGANDO_PRESET; break;
            case PainelDeMenu::Acao::SAIR:              estadoAtual = EstadoDoSistema::FECHANDO_SISTEMA; break;
            default: break;
        }
    }

    void carregarPreset() {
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

    void voltarAoMenu(const std::string& aviso = "") {
        if (!aviso.empty()) pMenu.setMensagem(aviso);
        estadoAtual = EstadoDoSistema::EXIBINDO_PAINEL_DE_MENU;
    }

    void iniciarSimulacao() {
        std::string erro;
        if (!preset.validar(erro)) return voltarAoMenu(erro);

        const uint32_t n = preset.tamanhoJanela;
        const uint32_t colsNecessarias = (2 * n + 2) + 2 + LARGURA_LATERAL;
        const uint32_t linhasNecessarias = std::max(n + 2, ALTURA_INFO + 1 + ALTURA_CONTROLE);
        if (colsNecessarias > largura || linhasNecessarias > altura)
            std::cout << "\e[8;"<<colsNecessarias<<";"<<linhasNecessarias<<"t"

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

    // Um quadro: desenha, espera tecla (ou o momento da proxima iteracao), age.
    void atualizarSimulacao() {
        pSimulacao.desenhar();
        pInformacoes.desenhar();
        pControle.desenhar();
        std::cout << std::flush;

        using ms = std::chrono::milliseconds;
        uint32_t v = simulacao->getVelocidade();
        int espera = 100;    // parado: so reage as teclas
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

        if (simulacao->encerradaPeloUsuario()) {          // ESC: direto para o menu
            liberarSimulacao();
            voltarAoMenu();
        } else if (simulacao->terminou()) {
            estadoAtual = EstadoDoSistema::SIMULACAO_FINALIZADA;
        } else {
            estadoAtual = (v == 0) ? EstadoDoSistema::PAUSADO : EstadoDoSistema::SIMULANDO;
        }
    }

    void mostrarFimDaSimulacao() {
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

    void liberarSimulacao() {
        modoCru.reset();
        Terminal::mostrarCursor();
        pSimulacao.setSimulacao(nullptr);
        pInformacoes.setSimulacao(nullptr);
        pControle.setSimulacao(nullptr);
        simulacao.reset();     // destrutores dos seres se removem da lista global
    }
};

} // namespace Paineis
#endif
