#ifndef ANIMAL_HPP
#define ANIMAL_HPP

#include "SerVivo.hpp"

#include <memory>

namespace Simulacao {

    class Animal : public SerVivo {

    private:

        int velocidadeMaxima;
        int raioVisao;
        int alcanceAtaque;

        int movimentosRestantes;

        bool comFome;
        bool reproduziuNoTurno;

        // Parametros energeticos

        static constexpr int CUSTO_TURNO = 2;
        static constexpr int CUSTO_MOVIMENTO = 1;

        static constexpr int ENERGIA_REPRODUCAO = 80;
        static constexpr int ENERGIA_MOVIMENTO = 80;

        static constexpr int CUSTO_REPRODUCAO = 40;

        static constexpr int ENERGIA_ALIMENTO_ANIMAL = 50;
        static constexpr int ENERGIA_ALIMENTO_VEGETAL = 25;

        static constexpr int LIMITE_INFERIOR_FOME = 60;
        static constexpr int LIMITE_SUPERIOR_FOME = 90;

        void configurarEspecie();

        void atualizarFome();

    public:

        // Construtor

        Animal(
            Vetor posicao,
            Especie especie,
            int energiaInicial = 100
        );

        ~Animal() override;

        // Getters

        int getVelocidadeMaxima() const;
        int getRaioVisao() const;
        int getAlcanceAtaque() const;
        int getMovimentosRestantes() const;

        bool estaComFome() const;
        bool jaReproduziu() const;

        // Setters

        void setVelocidadeMaxima(int velocidade);
        void setRaioVisao(int raio);
        void setAlcanceAtaque(int alcance);

        // Comportamento

        void atualizar() override;

        bool podeCacar() const;
        bool podeReproduzir() const;
        bool podeMovimentar() const;
        bool podeMovimentarAleatoriamente() const;

        // Relacoes alimentares

        bool ehPresa(Especie especie) const;
        bool ehPredador(Especie especie) const;

        bool alimentar(SerVivo& alimento);

        // Movimentacao

        bool movimentar(Vetor direcao);

        bool estaNoCampoDeVisao(Vetor posicao) const;

        bool estaAoAlcance(Vetor posicao) const;

        // Reproducao

        bool podeReproduzirCom(
            const Animal& parceiro
        ) const;

        std::unique_ptr<Animal> reproduzir(
            Animal& parceiro,
            Vetor posicaoFilhote
        );

        // Renderizacao

        std::string renderizar() const override;

    };

}

#endif