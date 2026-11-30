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
#include <set>
#include <cstdint>

namespace Simulacao {

    class GerenciadorSimulacao {

    private:

        // Atributos do ambiente

        int largura;
        int altura;
        int turno;

        std::list<std::unique_ptr<SerVivo>> seresVivos;

        std::mt19937 gerador;
        std::set<const SerVivo*> recemNascidos;
        std::set<const Animal*> tentaramReproduzir;
        std::vector<std::string> eventos;
        bool emTurno = false;
        bool sortear(double probabilidade);
        void registrar(const std::string& evento);
        void agirAnimal(Animal& animal);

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

        // CACA E FUGA

        double calcularProbabilidadeFuga(
            const Animal& presa,
            const Animal& predador
        ) const;
        
        bool tentarFuga(
            Animal& presa,
            const Animal& predador
        );
        
        bool tentarCaptura(
            Animal& predador,
            SerVivo& presa
        );
        
        bool cacar(Animal& predador);
        
        bool fugir(Animal& animal);

        bool tentarReproducaoAnimal(Animal& animal, Animal& parceiro);
        bool reproduzirAnimal(Animal& animal);
        int reproduzirVegetal(Vegetal& vegetal);
        void executarTurno();
        void definirSemente(std::uint32_t semente);
        std::size_t gerarPopulacaoAleatoria(Especie especie, std::size_t quantidade);
        bool todosAnimaisMortos() const;
        bool cadeiaAlimentarQuebrada() const;
        std::string motivoEncerramento(int limiteTurnos = 0,
            bool verificarCadeia = true, bool verificarExtincao = true) const;
        const std::vector<std::string>& getEventos() const;

    };

}

#endif