#ifndef SER_VIVO_HPP
#define SER_VIVO_HPP

#include "Vetor.hpp"
#include "Especie.hpp"

#include "../Renderizacao/Renderizavel.hpp"


namespace Simulacao {

    class SerVivo : public Renderizacao::Renderizavel {

    protected:

        Especie especie;

        int energia;
        int energiaMaxima;

        Vetor velocidade;

        double taxaReproducao;


    public:

        SerVivo(
            Vetor posicao,
            Renderizacao::Tipo tipo,
            Especie especie,
            int energia,
            int energiaMaxima,
            Vetor velocidade,
            double taxaReproducao
        );

        virtual ~SerVivo() = default;

        Especie getEspecie() const;

        int getEnergia() const;
        int getEnergiaMaxima() const;
        bool estaVivo() const;

        Vetor getVelocidade() const;

        double getTaxaReproducao() const;
        double getPercentualEnergia() const;

        void setEnergia(int energia);
        void setVelocidade(Vetor velocidade);
        void setTaxaReproducao(double taxa);

        void ganharEnergia(int quantidade);
        bool perderEnergia(int quantidade);

        virtual bool atualizar() = 0;

    };

}

#endif