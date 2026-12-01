#include "Vegetal.hpp"

#include <algorithm>

namespace Simulacao {

    // CONSTRUTOR

    Vegetal::Vegetal(
        Vetor posicao,
        int energiaInicial
    )
        : SerVivo(
            posicao,
            Renderizacao::Tipo::VEGETAL,
            Especie::PLANTA,
            energiaInicial,
            100,
            Vetor(0, 0),
            0.30
        ),
          energiaPorTurno(10),
          energiaMinimaReproducao(90),
          energiaPorSemente(30),
          quantidadeMaximaSementes(2),
          raioDispersao(3) {
    }

    Vegetal::~Vegetal() = default;

    int Vegetal::getEnergiaPorTurno() const {
        return energiaPorTurno;
    }

    int Vegetal::getEnergiaMinimaReproducao() const {
        return energiaMinimaReproducao;
    }

    int Vegetal::getEnergiaPorSemente() const {
        return energiaPorSemente;
    }

    int Vegetal::getQuantidadeMaximaSementes() const {
        return quantidadeMaximaSementes;
    }

    int Vegetal::getRaioDispersao() const {
        return raioDispersao;
    }

    void Vegetal::setEnergiaPorTurno(int quantidade) {
        energiaPorTurno = std::max(0, quantidade);
    }

    void Vegetal::setEnergiaMinimaReproducao(int quantidade) {
        energiaMinimaReproducao = std::clamp(quantidade, 1, energiaMaxima);
    }

    void Vegetal::setEnergiaPorSemente(int quantidade) {
        energiaPorSemente = std::clamp(quantidade, 1, energiaMaxima);
    }

    void Vegetal::setQuantidadeMaximaSementes(int quantidade) {
        quantidadeMaximaSementes = std::max(0, quantidade);
    }

    void Vegetal::setRaioDispersao(int raio) {
        raioDispersao = std::max(1, raio);
    }

    bool Vegetal::atualizar() {
        fotossintese();
        return true;
    }

    void Vegetal::fotossintese() {
        ganharEnergia(energiaPorTurno);
    }

    bool Vegetal::podeReproduzir() const {
        return energia >= energiaMinimaReproducao && calcularQuantidadeSementes() > 0;
    }

    int Vegetal::calcularQuantidadeSementes() const {
        return std::min(quantidadeMaximaSementes, (energia - 1) / energiaPorSemente);
    }

    std::unique_ptr<Vegetal> Vegetal::gerarSemente(Vetor posicao) {
        if (energia <= energiaPorSemente) {
            return nullptr;
        }

        auto semente = std::make_unique<Vegetal>(posicao, energiaPorSemente);
        // Herdar os parametros da planta original
        semente->setEnergiaPorTurno(energiaPorTurno);
        semente->setEnergiaMinimaReproducao(energiaMinimaReproducao);
        semente->setEnergiaPorSemente(energiaPorSemente);
        semente->setQuantidadeMaximaSementes(quantidadeMaximaSementes);
        semente->setRaioDispersao(raioDispersao);
        semente->setTaxaReproducao(taxaReproducao);

        perderEnergia(energiaPorSemente);

        return semente;
    }


    std::string Vegetal::renderizar() const {
        return "🌿";
    }

}