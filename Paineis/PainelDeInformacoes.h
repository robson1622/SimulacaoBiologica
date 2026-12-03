#ifndef PAINEL_DE_INFORMACOES_H
#define PAINEL_DE_INFORMACOES_H

#include <string>
#include "Painel.h"
#include "GerenciadorSimulacao.h"

namespace Paineis {

// Resumo geral da simulacao (o status do ser sob o cursor fica no painel de controle).
class PainelDeInformacoes : public Painel {
    const GerenciadorSimulacao* sim = nullptr;

public:
    PainelDeInformacoes(uint32_t largura, uint32_t altura) : Painel(largura, altura) {}

    void setSimulacao(const GerenciadorSimulacao* s) { sim = s; }

    void desenhar() override {
        if (!sim) return;
        const Preset& p = sim->getPreset();
        escreverLinha(0, "== INFORMACOES ==");
        escreverLinha(1, std::string("Estado: ") + (sim->getVelocidade() == 0 ? "PAUSADO" : "SIMULANDO"));
        escreverLinha(2, "Preset: " + (p.nomePreset.empty() ? std::string("(novo)") : p.nomePreset));
        escreverLinha(3, "Iteracao: " + std::to_string(sim->getIteracao()) + " / " +
                         std::to_string(p.quantidadeIteracoes));
        escreverLinha(4, "Seres vivos: " + std::to_string(sim->contarSeres()));
        escreverLinha(5, "Janela: " + std::to_string(p.tamanhoJanela) + " x " + std::to_string(p.tamanhoJanela));
    }
};

} // namespace Paineis
#endif
