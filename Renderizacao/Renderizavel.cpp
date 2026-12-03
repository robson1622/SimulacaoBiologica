#include "Renderizavel.hpp"

namespace Renderizacao {

    Renderizavel::Renderizavel(Vetor posicao, Tipo tipo)
        : id(proximoId++), representacao(std::move(_representacao)),
          posicao(_posicao), registrado(salvar) {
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