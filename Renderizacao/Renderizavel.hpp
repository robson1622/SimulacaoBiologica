#ifndef RENDERIZAVEL_HPP
#define RENDERIZAVEL_HPP

#include <string>
#include <list>
#include "../Simulacao/Vetor.hpp"
#include "Tipo.hpp"

namespace Renderizacao {

    class Renderizavel {

    protected:
        uint32_t id;
        std::string emoji;
        Vetor posicao;
        Tipo tipo;
        bool registrado;

        inline static std::list<Renderizavel*> listaRenderizaveis;
        inline static uint32_t proximoId = 0;
    public:

        Renderizavel(std::string emoji, Vetor posicao, Tipo tipo);

        ~Renderizavel();

        Vetor getPosicao() const;
        Tipo getTipo() const;

        void setPosicao(Vetor posicao);
        void setTipo(Tipo tipo);

        virtual std::string renderizar() const = 0;

    };

}

#endif