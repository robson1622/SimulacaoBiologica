#include "PainelDeSimulacao.h"

#include "../Renderizacao/Cursor.h"

#include <iostream>

namespace Paineis {

void PainelDeSimulacao::atualizar(unsigned int linha) const {
    if (!gSimulacao || linha >= static_cast<unsigned int>(gSimulacao->getAltura()))
        return;

    const auto& cursor = Renderizacao::Cursor::getInstance();
    const int cursorX = cursor.getPosicao().getX();
    const int cursorY = cursor.getPosicao().getY();
    const int largura = gSimulacao->getLargura();

    for (int x = 0; x < largura; ++x) {
        const Vetor posicao(x, static_cast<int>(linha));
        if (x == cursorX && static_cast<int>(linha) == cursorY) {
            std::cout << "\033[7m[]\033[0m";
            continue;
        }

        const Simulacao::SerVivo* visivel = gSimulacao->buscarSerVivo(posicao);
        std::cout << (visivel ? visivel->renderizar() : "⬜");
    }
}

} // namespace Paineis
