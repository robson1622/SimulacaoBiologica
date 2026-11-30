#include "Renderizavel.hpp"

namespace Renderizacao {

    Renderizavel::Renderizavel(Vetor posicao, Tipo tipo)
        : posicao(posicao), tipo(tipo) {
    }

    Renderizavel::~Renderizavel() = default;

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

}