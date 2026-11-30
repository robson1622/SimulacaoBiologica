
#include <iostream>
#include <thread>
#include <chrono>

#include "Simulacao/GerenciadorSimulacao.hpp"

using namespace Simulacao;

int main() {

    GerenciadorSimulacao simulacao(30, 20);

    simulacao.gerarPopulacaoAleatoria(
        Especie::RAPOSA, 5);

    simulacao.gerarPopulacaoAleatoria(
        Especie::AGUIA, 3);

    simulacao.gerarPopulacaoAleatoria(
        Especie::COBRA, 5);

    simulacao.gerarPopulacaoAleatoria(
        Especie::GALINHA, 15);

    simulacao.gerarPopulacaoAleatoria(
        Especie::COELHO, 20);

    simulacao.gerarPopulacaoAleatoria(
        Especie::PLANTA, 100);

    const int limiteTurnos = 500;

    while (simulacao.motivoEncerramento(
        limiteTurnos, false, true).empty()) {

        // Limpar terminal

        std::cout << "\033[2J\033[H";

        std::cout << "SIMULACAO BIOLOGICA\n";

        std::cout << "Turno: "
                  << simulacao.getTurno()
                  << "\n\n";

        std::cout << simulacao.renderizarMapa();

        std::cout << "\nPOPULACAO\n";

        std::cout << "Raposas: "
            << simulacao.getQuantidadeEspecie(
                Especie::RAPOSA) << '\n';

        std::cout << "Aguias: "
            << simulacao.getQuantidadeEspecie(
                Especie::AGUIA) << '\n';

        std::cout << "Cobras: "
            << simulacao.getQuantidadeEspecie(
                Especie::COBRA) << '\n';

        std::cout << "Galinhas: "
            << simulacao.getQuantidadeEspecie(
                Especie::GALINHA) << '\n';

        std::cout << "Coelhos: "
            << simulacao.getQuantidadeEspecie(
                Especie::COELHO) << '\n';

        std::cout << "Plantas: "
            << simulacao.getQuantidadeEspecie(
                Especie::PLANTA) << '\n';

        std::cout << std::flush;

        std::this_thread::sleep_for(
            std::chrono::milliseconds(300)
        );

        simulacao.executarTurno();
    }

    std::cout << "\nSIMULACAO ENCERRADA\n";

    std::cout << simulacao.motivoEncerramento(
        limiteTurnos, false, true
    ) << '\n';

    return 0;
}
