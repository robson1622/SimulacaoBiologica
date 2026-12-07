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

        explicit Vegetal(
            Vetor posicao,
            int energiaInicial = 20
        );

        ~Vegetal() override;

        int getEnergiaPorTurno() const;

        int getEnergiaMinimaReproducao() const;

        int getEnergiaPorSemente() const;

        int getQuantidadeMaximaSementes() const;

        int getRaioDispersao() const;

        void setEnergiaPorTurno(int quantidade);

        void setEnergiaMinimaReproducao(int quantidade);

        void setEnergiaPorSemente(int quantidade);

        void setQuantidadeMaximaSementes(int quantidade);

        void setRaioDispersao(int raio);

        bool atualizar() override;

        void fotossintese();

        bool podeReproduzir() const;

        int calcularQuantidadeSementes() const;

        std::unique_ptr<Vegetal> gerarSemente(
            Vetor posicao
        );

        std::string renderizar() const override;

    };

}

#endif