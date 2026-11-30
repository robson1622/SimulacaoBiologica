#ifndef VEGETAL_HPP
#define VEGETAL_HPP

#include "SerVivo.hpp"

#include <memory>

namespace Simulacao {

    class Vegetal : public SerVivo {

    private:

        int energiaPorTurno;

        int energiaMinimaReproducao;

        int energiaPorSemente;

        int quantidadeMaximaSementes;

        int raioDispersao;

    public:

        // Construtor
        explicit Vegetal(
            Vetor posicao,
            int energiaInicial = 20
        );

        // Destrutor
        ~Vegetal() override;

        // Getters
        int getEnergiaPorTurno() const;

        int getEnergiaMinimaReproducao() const;

        int getEnergiaPorSemente() const;

        int getQuantidadeMaximaSementes() const;

        int getRaioDispersao() const;

        // Setters
        void setEnergiaPorTurno(int quantidade);

        void setEnergiaMinimaReproducao(int quantidade);

        void setEnergiaPorSemente(int quantidade);

        void setQuantidadeMaximaSementes(int quantidade);

        void setRaioDispersao(int raio);

        // Comportamento
        void atualizar() override;

        void fotossintese();

        // Reproducao
        bool podeReproduzir() const;

        int calcularQuantidadeSementes() const;

        std::unique_ptr<Vegetal> gerarSemente(
            Vetor posicao
        );

        // Renderizacao
        std::string renderizar() const override;

    };

}

#endif