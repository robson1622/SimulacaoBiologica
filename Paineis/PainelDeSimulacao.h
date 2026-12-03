#ifndef PAINEL_DE_SIMULACAO_H
#define PAINEL_DE_SIMULACAO_H

#include <cstdint>
#include <string>

#include "Painel.h"
#include "Renderizavel.h"
#include "Cursor.h"
#include "GerenciadorSimulacao.h"

namespace Paineis {

// Desenha o mapa quadrado. Cada celula ocupa 2 colunas (largura de um emoji).
class PainelDeSimulacao : public Painel {
    const GerenciadorSimulacao* sim = nullptr;
    const Cursor* cursor = nullptr;

    static std::string celula(const std::string& rep);

public:
    PainelDeSimulacao(uint32_t largura, uint32_t altura);

    void setSimulacao(const GerenciadorSimulacao* s);
    void setCursor(const Cursor* c);

    void desenhar() override;
};

} // namespace Paineis
#endif