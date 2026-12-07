#include "Cursor.h"

namespace Renderizacao {

std::list<Renderizavel*>::iterator Cursor::alvo;
bool Cursor::alvoValido;

bool Cursor::alvoEhValido() const {
    if (!alvoValido) return false;
    const auto& renders = Renderizavel::getRenderizaveis();
    if (renders.empty()) return false;
    if (alvo == renders.end()) return false;
    if (*alvo == nullptr) return false;
    return std::find(renders.begin(), renders.end(), *alvo) != renders.end();
}

Cursor& Cursor::getInstance() {
    static Cursor instance(Vetor(0, 0), Tipo::CURSOR);
    return instance;
}

void Cursor::operator++() {
    if (!alvoEhValido())
        return;
    ++alvo;
    list<Renderizavel*> renders = Renderizavel::getRenderizaveis(); 
    if (alvo == renders.end()) {
        alvo = renders.begin();   // circular
    }

    // Sincroniza a posição do cursor com a do alvo
    posicao.setX((*alvo)->getPosicao().getX());
    posicao.setY((*alvo)->getPosicao().getY());
}

void Cursor::operator--() {
    if (!alvoEhValido())
        return;
    list<Renderizavel*> renders = Renderizavel::getRenderizaveis();
    if (alvo == renders.begin()) {
        alvo = renders.end();     // circular
    }
    --alvo;

    posicao.setX((*alvo)->getPosicao().getX());
    posicao.setY((*alvo)->getPosicao().getY());
}

const Renderizavel& Cursor::getAlvo() const {
    return (**alvo);
}


std::string Cursor::renderizar() const {
    return "[]";   // ou o caractere que você usa para o cursor
}

} 