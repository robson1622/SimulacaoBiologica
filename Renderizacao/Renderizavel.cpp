#include "Renderizavel.hpp"

namespace Renderizacao {

    Renderizavel::Renderizavel(std::string _emoji, Vetor posicao, Tipo tipo)
        : id(proximoId++), emoji(_emoji),
          posicao(posicao), registrado(true), tipo(tipo) {
        if (registrado) listaRenderizaveis.push_back(this);
          
    }
    Renderizavel::~Renderizavel(){
        if (registrado) listaRenderizaveis.remove(this);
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

}