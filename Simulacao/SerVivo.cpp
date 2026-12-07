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


    Especie SerVivo::getEspecie() const {
        return especie;
    }

    int SerVivo::getEnergia() const {
        return energia;
    }

    int SerVivo::getEnergiaMaxima() const {
        return energiaMaxima;
    }

    bool SerVivo::estaVivo() const {
        return energia > 0;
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

    void SerVivo::setEnergia(int energia) {
        this->energia = std::clamp(energia, 0, energiaMaxima);
    }

    void SerVivo::setVelocidade(Vetor velocidade) {
        this->velocidade = velocidade;
    }

    void SerVivo::setTaxaReproducao(double taxa) {
        taxaReproducao = std::clamp(taxa, 0.0, 1.0);
    }

    void SerVivo::ganharEnergia(int quantidade) {
        if (quantidade > 0) {
            energia += std::min(quantidade, energiaMaxima - energia);
        }
    }

    bool SerVivo::perderEnergia(int quantidade) {
        if (quantidade > 0) {
            energia -= std::min(quantidade, energia);
        }
        return energia > 0; // Retorna se ele está vivo ou não 
    }
}