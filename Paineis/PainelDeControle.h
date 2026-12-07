#ifndef PAINELDECONTROLE_H
#define PAINELDECONTROLE_H

#include "../Renderizacao/Cursor.h"

namespace Paineis {

enum class AcaoControle {
    NENHUMA = 0,
    AVANCAR_TURNO,
    CONSULTAR_LOGS,
    ENCERRAR
};

class PainelDeControle {
private:
    int largura = 0;
    int altura = 0;
    Renderizacao::Cursor* cursor = nullptr;

public:
    static constexpr int TECLA_CIMA = 1001;
    static constexpr int TECLA_BAIXO = 1002;
    static constexpr int TECLA_ESQUERDA = 1003;
    static constexpr int TECLA_DIREITA = 1004;
    static constexpr int TECLA_TIMEOUT = -2;
    static constexpr int TECLA_FIM = -1;

    PainelDeControle();
    void setDimenssao(int largura, int altura);

    // Interpreta uma tecla e aplica movimentos no Cursor. A alternancia do
    // modo automatico e atualizada diretamente na referencia recebida.
    AcaoControle processarTecla(int tecla, bool& modoAutomatico);
    void atualizar(unsigned int linha, bool modoAutomatico) const;
};

} // namespace Paineis

#endif
