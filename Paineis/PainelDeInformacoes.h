#ifndef PAINEL_DE_INFORMACOES_H
#define PAINEL_DE_INFORMACOES_H

#include <cstdint>

#include "Painel.h"
#include "../Simulacao/GerenciadorSimulacao.hpp"

namespace Paineis {

// Resumo geral da simulacao (o status do ser sob o cursor fica no painel de controle).
class PainelDeInformacoes : public Painel {
    const Simulacao::GerenciadorSimulacao* sim = nullptr;

public:
    PainelDeInformacoes(uint32_t largura, uint32_t altura);

    void setSimulacao(const Simulacao::GerenciadorSimulacao* s);

    void desenhar() override;
};

} // namespace Paineis
#endif