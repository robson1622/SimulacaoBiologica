
#ifndef ANIMAL_HPP
#define ANIMAL_HPP

#include "SerVivo.hpp"
#include <memory>

namespace Simulacao {

    class Animal : public SerVivo {

    private:

        // ATRIBUTOS

        int velocidadeMaxima;
        int raioVisao;
        int alcanceAtaque;
        int movimentosRestantes;

        bool comFome;
        bool reproduziuNoTurno;

        // CONTROLE DE IMOBILIZACAO

        int turnosImobilizado;
        bool imobilizadoNoTurno;

        // CONSTANTES DE ENERGIA

        static constexpr int CUSTO_TURNO = 2;
        static constexpr int CUSTO_MOVIMENTO = 1;

        static constexpr int ENERGIA_REPRODUCAO = 80;
        static constexpr int ENERGIA_MOVIMENTO = 80;

        static constexpr int CUSTO_REPRODUCAO = 40;

        static constexpr int ENERGIA_ALIMENTO_ANIMAL = 50;
        static constexpr int ENERGIA_ALIMENTO_VEGETAL = 25;

        // CONTROLE DE FOME

        static constexpr int LIMITE_INFERIOR_FOME = 60;
        static constexpr int LIMITE_SUPERIOR_FOME = 90;

        // PENALIDADES

        static constexpr int PENALIDADE_FUGA = 2;

        // METODOS INTERNOS

        void configurarEspecie();
        void atualizarFome();

    public:

        // CONSTRUTOR E DESTRUTOR

        Animal(
            Vetor posicao,
            Especie especie,
            int energiaInicial = 100
        );

        ~Animal() override;

        // GETTERS

        int getVelocidadeMaxima() const;
        int getRaioVisao() const;
        int getAlcanceAtaque() const;
        int getMovimentosRestantes() const;

        bool estaComFome() const;
        bool jaReproduziu() const;

        // CONTROLE DE IMOBILIZACAO

        int getTurnosImobilizado() const;

        bool estaImobilizado() const;

        void imobilizar(
            int turnos = PENALIDADE_FUGA
        );

        // SETTERS

        void setVelocidadeMaxima(int velocidade);
        void setRaioVisao(int raio);
        void setAlcanceAtaque(int alcance);

        // ATUALIZACAO

        void atualizar() override;

        // CONDICOES DE COMPORTAMENTO

        bool podeCacar() const;
        bool podeReproduzir() const;
        bool podeMovimentar() const;
        bool podeMovimentarAleatoriamente() const;

        // RELACOES ALIMENTARES

        bool ehPresa(Especie especie) const;
        bool ehPredador(Especie especie) const;

        // ALIMENTACAO

        bool alimentar(SerVivo& alimento);

        // MOVIMENTACAO

        bool movimentar(Vetor direcao);

        // VISAO E ALCANCE

        bool estaNoCampoDeVisao(Vetor posicao) const;

        bool estaAoAlcance(Vetor posicao) const;

        // REPRODUCAO

        bool podeReproduzirCom(
            const Animal& parceiro
        ) const;

        std::unique_ptr<Animal> reproduzir(
            Animal& parceiro,
            Vetor posicaoFilhote
        );

        // RENDERIZACAO

        std::string renderizar() const override;

    };

}

#endif
