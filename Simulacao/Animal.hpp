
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
   
        int turnosImobilizado;
        bool imobilizadoNoTurno;

        
        static constexpr int CUSTO_TURNO = 2;
        static constexpr int CUSTO_MOVIMENTO = 1;

        static constexpr int ENERGIA_REPRODUCAO = 80;
        static constexpr int ENERGIA_MOVIMENTO = 80;

        static constexpr int CUSTO_REPRODUCAO = 40;

        static constexpr int ENERGIA_ALIMENTO_ANIMAL = 50;
        static constexpr int ENERGIA_ALIMENTO_VEGETAL = 25;

        
        static constexpr int LIMITE_INFERIOR_FOME = 60;
        static constexpr int LIMITE_SUPERIOR_FOME = 90;

        
        static constexpr int PENALIDADE_FUGA = 2;

        
        void configurarEspecie();
        void atualizarFome();

    public:

        
        Animal(
            Vetor posicao,
            Especie especie,
            int energiaInicial = 100
        );

        ~Animal() override;

        
        int getVelocidadeMaxima() const;
        int getRaioVisao() const;
        int getAlcanceAtaque() const;
        int getMovimentosRestantes() const;

        bool estaComFome() const;
        bool jaReproduziu() const;

        
        int getTurnosImobilizado() const;

        bool estaImobilizado() const;

        void imobilizar(
            int turnos = PENALIDADE_FUGA
        );

        
        void setVelocidadeMaxima(int velocidade);
        void setRaioVisao(int raio);
        void setAlcanceAtaque(int alcance);

        
        bool atualizar() override;

        
        bool podeCacar() const;
        bool podeReproduzir() const;
        bool podeMovimentar() const;
        bool podeMovimentarAleatoriamente() const;

        
        bool ehPresa(Especie especie) const;
        bool ehPredador(Especie especie) const;

        
        bool alimentar(const SerVivo& alimento);

        
        bool movimentar(Vetor direcao);

        
        bool estaNoCampoDeVisao(Vetor posicao) const;

        bool estaAoAlcance(Vetor posicao) const;

        
        bool podeReproduzirCom(
            const Animal& parceiro
        ) const;

        std::unique_ptr<Animal> reproduzir(
            Animal& parceiro,
            Vetor posicaoFilhote
        );

        
        std::string renderizar() const override;

    };

}

#endif
