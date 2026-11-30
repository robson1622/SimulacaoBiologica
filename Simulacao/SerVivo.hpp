#ifndef SER_VIVO_HPP
#define SER_VIVO_HPP

#include "Vetor.hpp"
#include "Especie.hpp"

#include "../Renderizacao/Renderizavel.hpp"

// #include "../Renderizacao/Expressao.hpp"

namespace Simulacao {

    class SerVivo : public Renderizacao::Renderizavel {

    protected:

        Especie especie;

        int energia;
        int energiaMaxima;

        Vetor velocidade;

        double taxaReproducao;

        // Renderizacao::Expressao expressao;

    public:

        // Construtor
        SerVivo(
            Vetor posicao,
            Renderizacao::Tipo tipo,
            Especie especie,
            int energia,
            int energiaMaxima,
            Vetor velocidade,
            double taxaReproducao
        );

        // Destrutor
        ~SerVivo() override;

        // Getters
        Especie getEspecie() const;

        int getEnergia() const;
        int getEnergiaMaxima() const;

        Vetor getVelocidade() const;

        double getTaxaReproducao() const;
        double getPercentualEnergia() const;

        // Setters
        void setEnergia(int energia);
        void setVelocidade(Vetor velocidade);
        void setTaxaReproducao(double taxa);

        // Gerenciamento de energia
        void ganharEnergia(int quantidade);
        void perderEnergia(int quantidade);

        // Estado do ser vivo
        bool estaVivo() const;
        void morrer();

        // Comportamento
        virtual void atualizar() = 0;

    };

}

#endif