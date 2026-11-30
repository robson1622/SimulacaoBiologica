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
#include <vector>
#include <array>

namespace Simulacao {

    class GerenciadorSimulacao {

    private:

        // Atributos do ambiente

        int largura;
        int altura;
        int turno;

        std::list<std::unique_ptr<SerVivo>> seresVivos;

        std::mt19937 gerador;

        // Direcoes de movimentacao

        static const std::array<Vetor, 8> DIRECOES;

        // Metodos auxiliares

        static double distanciaQuadrada(
            Vetor origem,
            Vetor destino
        );

    public:

        // Construtor e destrutor

        GerenciadorSimulacao(
            int largura,
            int altura
        );

        ~GerenciadorSimulacao();


        // GETTERS

        int getLargura() const;
        int getAltura() const;
        int getTurno() const;

        std::size_t getQuantidadeSeresVivos() const;

        std::size_t getQuantidadeEspecie(
            Especie especie
        ) const;

        const std::list<std::unique_ptr<SerVivo>>&
            getSeresVivos() const;


        // VALIDACAO ESPACIAL

        bool posicaoValida(Vetor posicao) const;

        bool posicaoLivre(Vetor posicao) const;


        // BUSCA DE INDIVIDUOS

        SerVivo* buscarSerVivo(
            Vetor posicao
        );

        const SerVivo* buscarSerVivo(
            Vetor posicao
        ) const;


        // GERENCIAMENTO DE INDIVIDUOS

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


        // PERCEPCAO DO AMBIENTE

        std::vector<Vetor> buscarPosicoesLivres(
            Vetor centro,
            int raio = 1
        ) const;

        std::vector<SerVivo*> buscarSeresVisiveis(
            const Animal& animal
        );

        SerVivo* buscarPresaMaisProxima(
            const Animal& animal
        );

        Animal* buscarPredadorMaisProximo(
            const Animal& animal
        );

        Animal* buscarParceiroMaisProximo(
            const Animal& animal
        );


        // MOVIMENTACAO

        bool moverAnimal(
            Animal& animal,
            Vetor direcao
        );

        bool moverAleatoriamente(
            Animal& animal
        );

        bool moverEmDirecao(
            Animal& animal,
            Vetor destino
        );

        bool moverParaLonge(
            Animal& animal,
            Vetor ameaca
        );


        // RENDERIZACAO PROVISORIA

        std::string renderizarMapa() const;

    };

}

#endif