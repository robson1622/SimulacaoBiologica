#include "SerVivo.hpp"

#include <algorithm>

namespace Simulacao {

    SerVivo::SerVivo(
        Vetor posicao,
        Renderizacao::Tipo tipo,
        Especie especie,
        int energia,
        int energiaMaxima,
        Vetor velocidade,
        double taxaReproducao
    )
        : Renderizavel(posicao, tipo),
          especie(especie),
          energia(std::clamp(
              energia, 0, std::max(1, energiaMaxima)
          )),
          energiaMaxima(std::max(1, energiaMaxima)),
          velocidade(velocidade),
          taxaReproducao(std::clamp(
              taxaReproducao, 0.0, 1.0
          )) {
    }

    SerVivo::~SerVivo() = default;


    // GETTERS

    Especie SerVivo::getEspecie() const {
        return especie;
    }

    int SerVivo::getEnergia() const {
        return energia;
    }

    int SerVivo::getEnergiaMaxima() const {
        return energiaMaxima;
    }

    Vetor SerVivo::getVelocidade() const {
        return velocidade;
    }

    double SerVivo::getTaxaReproducao() const {
        return taxaReproducao;
    }

    double SerVivo::getPercentualEnergia() const {

        return 100.0 * energia / energiaMaxima;

    }


    // SETTERS

    void SerVivo::setEnergia(int energia) {

        this->energia = std::clamp(
            energia,
            0,
            energiaMaxima
        );

    }

    void SerVivo::setVelocidade(Vetor velocidade) {

        this->velocidade = velocidade;

    }

    void SerVivo::setTaxaReproducao(double taxa) {

        taxaReproducao = std::clamp(
            taxa,
            0.0,
            1.0
        );

    }


    // GERENCIAMENTO DE ENERGIA

    void SerVivo::ganharEnergia(int quantidade) {

        if (quantidade > 0 && estaVivo()) {

            energia += std::min(
                quantidade,
                energiaMaxima - energia
            );

        }

    }

    void SerVivo::perderEnergia(int quantidade) {

        if (quantidade > 0) {

            energia -= std::min(
                quantidade,
                energia
            );

        }

    }


    // ESTADO DO SER VIVO

    bool SerVivo::estaVivo() const {

        return energia > 0;

    }

    void SerVivo::morrer() {

        energia = 0;

    }

}