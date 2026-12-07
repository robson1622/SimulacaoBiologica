#include "Cursor.h"

#include <algorithm>

namespace Renderizacao {

Cursor::Cursor()
    : Renderizavel(Vetor(0, 0), Tipo::CURSOR) {}

Cursor& Cursor::getInstance() {
    static Cursor instance;
    return instance;
}

void Cursor::mover(int deslocamentoX, int deslocamentoY, int largura, int altura) {
    if (largura <= 0 || altura <= 0) return;
    const int novoX = std::clamp(posicao.getX() + deslocamentoX, 0, largura - 1);
    const int novoY = std::clamp(posicao.getY() + deslocamentoY, 0, altura - 1);
    posicao = Vetor(novoX, novoY);
}

void Cursor::operator++() {
    posicao.setX(posicao.getX() + 1);
}

void Cursor::operator--() {
    posicao.setX(std::max(0, posicao.getX() - 1));
}

const Renderizavel& Cursor::getAlvo() const {
    for (const auto* renderizavel : Renderizavel::getRenderizaveis()) {
        if (renderizavel && renderizavel != this &&
            renderizavel->getPosicao() == posicao) {
            return *renderizavel;
        }
    }
    return *this;
}

std::string Cursor::renderizar() const {
    return "[]";
}

} // namespace Renderizacao
