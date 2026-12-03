#ifndef CURSOR_H
#define CURSOR_H

#include <algorithm>
#include <string>
#include "../Simulacao/Vetor.hpp"
#include "Renderizavel.h"

// Cursor movido pelo usuario. Nao entra na lista global (salvar = false):
// o PainelDeSimulacao o desenha por cima de tudo.
class Cursor : public Renderizavel {
public:
    Cursor(Vetor pos = Vetor(0, 0), std::string emoji = "[]")
        : Renderizavel(std::move(emoji), pos, false) {}

    void setPosition(Vetor pos)     { posicao = pos; }
    void setEmoji(std::string emo)  { representacao = std::move(emo); }

    // Move e mantem o cursor dentro de [0, lado) x [0, lado)
    void mover(Vetor delta, int lado) {
        posicao.setX(std::clamp(posicao.getX() + delta.x, 0, lado - 1));
        posicao.setY(std::clamp(posicao.getY() + delta.y, 0, lado - 1));
    }

    // Ser que esta sob o cursor (nullptr se a celula estiver vazia)
    Renderizavel* alvo() const { return Renderizavel::buscarEm(posicao); }
};
#endif
