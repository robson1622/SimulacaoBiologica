#ifndef RENDERIZAVEL_HPP
#define RENDERIZAVEL_HPP

#include <string>

#include "../Simulacao/Vetor.hpp"
#include "Tipo.hpp"

namespace Renderizacao {

    class Renderizavel {

    protected:

        Vetor posicao;
        Tipo tipo;

    public:

        Renderizavel(Vetor posicao, Tipo tipo);

        virtual ~Renderizavel();

        Vetor getPosicao() const;
        Tipo getTipo() const;

        void setPosicao(Vetor posicao);
        void setTipo(Tipo tipo);

        virtual std::string renderizar() const = 0;

    };

}

#endif