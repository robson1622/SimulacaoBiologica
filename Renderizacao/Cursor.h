#ifndef CURSOR_H
#define CURSOR_H

#include <algorithm>
#include <string>
#include "../Simulacao/Vetor.hpp"
#include "Renderizavel.hpp"
#include "Tipo.hpp"


namespace Renderizacao {
   
// Cursor movido pelo usuario. Nao entra na lista global (salvar = false):
// o PainelDeSimulacao o desenha por cima de tudo.
class Cursor : public Renderizavel {
    Renderizavel *alvoAnterior = nullptr;
    std::list<Renderizavel*>::iterator alvoAnteriorIterador;
public:
    Cursor(Vetor pos = Vetor(0, 0), std::string _emoji = "[]")
        : Renderizavel(_emoji, pos, Tipo::CURSOR) {}

    void setPosition(Vetor pos)     { posicao = pos; }
    void setEmoji(std::string emo)  { emoji = std::move(emo); }

    // Move e o cursor +1 anda para frente na lista, -1 para tras.
    void mover(int8_t direcao) {
        if (alvoAnterior) {
            posicao.setX(alvoAnterior->getPosicao().getX());
            posicao.setY(alvoAnterior->getPosicao().getY());
        }
        else{
            if (direcao > 0 && alvoAnteriorIterador != listaRenderizaveis.end()) {
                ++alvoAnteriorIterador;
            } else if (direcao < 0 && alvoAnteriorIterador != listaRenderizaveis.begin()) {
                --alvoAnteriorIterador;
            }
            alvoAnterior = *(alvoAnteriorIterador);
        }
    }
    const Renderizavel* alvo() const { return alvoAnterior; }
    std::string renderizar() const override { return emoji; }
};
}
#endif
