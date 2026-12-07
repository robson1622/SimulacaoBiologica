#include "Renderizavel.hpp"

namespace Renderizacao {

    uint Renderizacao::Renderizavel::ultimoID = 0;
    list<Renderizavel*> Renderizacao::Renderizavel::renderizaveis;

    Renderizavel::Renderizavel(Vetor posicao, Tipo tipo)
        : posicao(posicao), tipo(tipo){
            id = ultimoID + 1;
            ultimoID++;
            renderizaveis.push_back(this);
    }

    Renderizavel::~Renderizavel(){
        renderizaveis.remove(this);
    }

    Vetor Renderizavel::getPosicao() const {
        return posicao;
    }

    Tipo Renderizavel::getTipo() const {
        return tipo;
    }

    void Renderizavel::setPosicao(Vetor posicao) {
        this->posicao = posicao;
    }

    void Renderizavel::setTipo(Tipo tipo) {
        this->tipo = tipo;
    }
    
    const list<Renderizavel*>& Renderizavel::getRenderizaveis() {
        return renderizaveis;
    }

}