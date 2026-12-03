#ifndef GERENCIADOR_DE_PAINEIS_H
#define GERENCIADOR_DE_PAINEIS_H

#include <chrono>
#include <cstdint>
#include <memory>
#include <string>

#include "EstadosDoSistema.h"
#include "../Simulacao/GerenciadorSimulacao.hpp"
#include "PainelDeControle.h"
#include "PainelDeInformacoes.h"
#include "PainelDeMenu.h"
#include "PainelDeSimulacao.h"
#include "Preset.h"
#include "PresetDAO.h"
#include "Terminal.h"

namespace Paineis {

class GerenciadorDePaineis {
public:
    static constexpr uint32_t LARGURA_LATERAL = 44;
    static constexpr uint32_t ALTURA_INFO = 6;
    static constexpr uint32_t ALTURA_CONTROLE = 14;

private:
    using Relogio = std::chrono::steady_clock;

    EstadoDoSistema estadoAtual;
    uint32_t largura;
    uint32_t altura;
    Preset preset;
    PresetDAOTxt presetDAO;
    PainelDeMenu pMenu;
    PainelDeControle pControle;
    PainelDeSimulacao pSimulacao;
    PainelDeInformacoes pInformacoes;
    std::unique_ptr<GerenciadorSimulacao> simulacao;
    std::unique_ptr<Terminal::ModoCru> modoCru;
    Relogio::time_point ultimaIteracao;

    GerenciadorDePaineis(uint32_t largura, uint32_t altura);

    // Helpers de estado
    void atualizarMenu();
    void carregarPreset();
    void voltarAoMenu(const std::string& aviso = "");
    void iniciarSimulacao();
    void atualizarSimulacao();
    void mostrarFimDaSimulacao();
    void liberarSimulacao();

public:
    static GerenciadorDePaineis& instancia(uint32_t largura = 120, uint32_t altura = 40);

    GerenciadorDePaineis(const GerenciadorDePaineis&) = delete;
    GerenciadorDePaineis& operator=(const GerenciadorDePaineis&) = delete;

    bool rodando() const;
    void atualizar();
};

} // namespace Paineis
#endif