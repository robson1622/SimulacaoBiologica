#ifndef RENDERIZAVEL_HPP
#define RENDERIZAVEL_HPP

#include <string>

#include "../Simulacao/Vetor.hpp"
#include "Tipo.hpp"
#include <string>
#include <list>


using namespace std;

namespace Renderizacao {

    class Renderizavel {

    protected:
        int id;
        Vetor posicao;
        string representacao;
        Tipo tipo;
        
    private:
        static list<Renderizavel*> renderizaveis;
        static uint ultimoID;
        friend class Cursor;

    public:

        Renderizavel(Vetor posicao, Tipo tipo);
        ~Renderizavel();

        Vetor getPosicao() const;
        Tipo getTipo() const;

        void setPosicao(Vetor posicao);
        void setTipo(Tipo tipo);
        static const list<Renderizavel*>& getRenderizaveis();

        virtual std::string renderizar() const = 0;
        
    };

}

#endif