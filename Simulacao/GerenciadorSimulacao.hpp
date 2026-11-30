#ifndef GERENCIADOR_SIMULACAO_HPP
#define GERENCIADOR_SIMULACAO_HPP

#include "SerVivo.hpp"
#include "Animal.hpp"
#include "Vegetal.hpp"

#include <list>
#include <memory>
#include <random>
#include <string>
#include <cstddef>

namespace Simulacao {

    class GerenciadorSimulacao {

    private:

        int largura;
        int altura;

        int turno;

        std::list<std::unique_ptr<SerVivo>> seresVivos;

        std::mt19937 gerador;

    public:

        // Construtor

        GerenciadorSimulacao(
            int largura,
            int altura
        );

        ~GerenciadorSimulacao();

        // Getters

        int getLargura() const;
        int getAltura() const;
        int getTurno() const;

        std::size_t getQuantidadeSeresVivos() const;

        std::size_t getQuantidadeEspecie(
            Especie especie
        ) const;

        const std::list<std::unique_ptr<SerVivo>>&
            getSeresVivos() const;

        // Validacao espacial

        bool posicaoValida(Vetor posicao) const;

        bool posicaoLivre(Vetor posicao) const;

        // Busca

        SerVivo* buscarSerVivo(Vetor posicao);

        const SerVivo* buscarSerVivo(
            Vetor posicao
        ) const;

        // Gerenciamento de individuos

        bool adicionarSerVivo(
            std::unique_ptr<SerVivo> ser
        );

        bool adicionarAnimal(
            Especie especie,
            Vetor posicao,
            int energia = 100
        );

        bool adicionarVegetal(
            Vetor posicao,
            int energia = 20
        );

        void removerMortos();

        void limpar();

        // Renderizacao provisoria

        std::string renderizarMapa() const;

    };

}

#endif