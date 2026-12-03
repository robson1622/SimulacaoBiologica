#ifndef PAINEL_DE_CONTROLE_H
#define PAINEL_DE_CONTROLE_H

#include <cstdint>

#include "Painel.h"
#include "../Renderizacao/Cursor.h"
#include "../Simulacao/GerenciadorSimulacao.hpp"
#include "Terminal.h"

namespace Paineis {

class PainelDeControle : public Painel {
public:
    enum class Comando { NENHUM, ENCERRAR };

    PainelDeControle(uint32_t largura, uint32_t altura, uint32_t velocidadeIteracao = 1);

    void setSimulacao(Simulacao::GerenciadorSimulacao* s);
    const Renderizacao::Cursor& getCursor() const;

    // Interpreta uma tecla. Devolve ENCERRAR quando o usuario pede para sair.
    Comando processarTecla(Terminal::Tecla t);

    void desenhar() override;

private:
    static constexpr uint32_t VELOCIDADE_MAX = 30;
    static constexpr uint32_t MAX_ATRIBUTOS = 6;

    uint32_t velocidadeIteracao;
    uint32_t velocidadeAnterior;
    Renderizacao::Cursor cursor;
    Simulacao::GerenciadorSimulacao* sim = nullptr;

    void setVelocidade(uint32_t v);
};

} // namespace Paineis
#endif