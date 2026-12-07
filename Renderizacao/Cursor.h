#ifndef CURSOR_HPP
#define CURSOR_HPP

#include "Renderizavel.hpp"
#include <list>
#include <string>

namespace Renderizacao {

class Cursor : public Renderizavel {
private:

    static std::list<Renderizavel*>::iterator alvo;
    Cursor(Vetor posicao, Tipo tipo) : Renderizavel(posicao, tipo) {}
    static bool alvoValido;
    bool alvoEhValido() const;

public:

    static Cursor& getInstance();
    void operator++();
    void operator--();
    const Renderizavel& getAlvo() const;
    std::string renderizar() const override;
};

} 

#endif