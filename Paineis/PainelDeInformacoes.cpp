#include "PainelDeInformacoes.h"

#include "../Renderizacao/Cursor.h"
#include "../Simulacao/Animal.hpp"
#include "../Simulacao/Especie.hpp"
#include "../Simulacao/Vegetal.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace Paineis {
namespace {

const char* nomeEspecie(Simulacao::Especie especie) {
    using Simulacao::Especie;
    switch (especie) {
        case Especie::RAPOSA: return "Raposa";
        case Especie::AGUIA: return "Aguia";
        case Especie::COBRA: return "Cobra";
        case Especie::GALINHA: return "Galinha";
        case Especie::COELHO: return "Coelho";
        case Especie::PLANTA: return "Planta";
    }
    return "Desconhecida";
}

std::string vetorTexto(const Vetor& vetor) {
    return "(" + std::to_string(vetor.getX()) + "," +
           std::to_string(vetor.getY()) + ")";
}

} // namespace

void PainelDeInformacoes::preparar() {
    linhas.clear();
    if (!gSimulacao) return;

    linhas.emplace_back("INFORMACOES DO ECOSSISTEMA");
    linhas.emplace_back("Turno: " + std::to_string(gSimulacao->getTurno()));
    linhas.emplace_back("Mapa: " + std::to_string(gSimulacao->getLargura()) + "x" +
                        std::to_string(gSimulacao->getAltura()));
    linhas.emplace_back("Total de seres vivos: " +
                        std::to_string(gSimulacao->getQuantidadeSeresVivos()));
    linhas.emplace_back("Raposas: " + std::to_string(gSimulacao->getQuantidadeEspecie(Simulacao::Especie::RAPOSA)));
    linhas.emplace_back("Aguias: " + std::to_string(gSimulacao->getQuantidadeEspecie(Simulacao::Especie::AGUIA)));
    linhas.emplace_back("Cobras: " + std::to_string(gSimulacao->getQuantidadeEspecie(Simulacao::Especie::COBRA)));
    linhas.emplace_back("Galinhas: " + std::to_string(gSimulacao->getQuantidadeEspecie(Simulacao::Especie::GALINHA)));
    linhas.emplace_back("Coelhos: " + std::to_string(gSimulacao->getQuantidadeEspecie(Simulacao::Especie::COELHO)));
    linhas.emplace_back("Plantas: " + std::to_string(gSimulacao->getQuantidadeEspecie(Simulacao::Especie::PLANTA)));
    linhas.emplace_back("Cadeia alimentar quebrada: " +
                        std::string(gSimulacao->cadeiaAlimentarQuebrada() ? "sim" : "nao"));
    linhas.emplace_back("Todos os animais mortos: " +
                        std::string(gSimulacao->todosAnimaisMortos() ? "sim" : "nao"));

    const Vetor posicao = Renderizacao::Cursor::getInstance().getPosicao();
    linhas.emplace_back("CELULA SELECIONADA " + vetorTexto(posicao));
    const auto* animal = gSimulacao->buscarAnimal(posicao);
    const auto* vegetal = gSimulacao->buscarVegetal(posicao);

    if (!animal && !vegetal) {
        linhas.emplace_back("Celula vazia");
    }

    if (animal) {
        const Vetor velocidade = animal->getVelocidade();
        std::ostringstream taxa;
        taxa << std::fixed << std::setprecision(3) << animal->getTaxaReproducao();
        linhas.emplace_back("ANIMAL: " + std::string(nomeEspecie(animal->getEspecie())));
        linhas.emplace_back("Energia: " + std::to_string(animal->getEnergia()) + "/" +
                            std::to_string(animal->getEnergiaMaxima()) + " (" +
                            std::to_string(animal->getPercentualEnergia()) + "%)");
        linhas.emplace_back("Vivo: " + std::string(animal->estaVivo() ? "sim" : "nao"));
        linhas.emplace_back("Velocidade atual: " + vetorTexto(velocidade));
        linhas.emplace_back("Velocidade maxima: " + std::to_string(animal->getVelocidadeMaxima()));
        linhas.emplace_back("Raio de visao: " + std::to_string(animal->getRaioVisao()));
        linhas.emplace_back("Alcance de ataque: " + std::to_string(animal->getAlcanceAtaque()));
        linhas.emplace_back("Movimentos restantes: " + std::to_string(animal->getMovimentosRestantes()));
        linhas.emplace_back("Com fome: " + std::string(animal->estaComFome() ? "sim" : "nao"));
        linhas.emplace_back("Pode cacar: " + std::string(animal->podeCacar() ? "sim" : "nao"));
        linhas.emplace_back("Pode reproduzir: " + std::string(animal->podeReproduzir() ? "sim" : "nao"));
        linhas.emplace_back("Pode movimentar: " + std::string(animal->podeMovimentar() ? "sim" : "nao"));
        linhas.emplace_back("Reproduziu no turno: " + std::string(animal->jaReproduziu() ? "sim" : "nao"));
        linhas.emplace_back("Imobilizado: " + std::string(animal->estaImobilizado() ? "sim" : "nao"));
        linhas.emplace_back("Turnos imobilizado: " + std::to_string(animal->getTurnosImobilizado()));
        linhas.emplace_back("Taxa de reproducao: " + taxa.str());
    }

    if (vegetal) {
        const Vetor velocidade = vegetal->getVelocidade();
        std::ostringstream taxa;
        taxa << std::fixed << std::setprecision(3) << vegetal->getTaxaReproducao();
        linhas.emplace_back(animal ? "VEGETAL (SOBREPOSTO AO ANIMAL)" : "VEGETAL");
        linhas.emplace_back("Energia: " + std::to_string(vegetal->getEnergia()) + "/" +
                            std::to_string(vegetal->getEnergiaMaxima()) + " (" +
                            std::to_string(vegetal->getPercentualEnergia()) + "%)");
        linhas.emplace_back("Vivo: " + std::string(vegetal->estaVivo() ? "sim" : "nao"));
        linhas.emplace_back("Velocidade: " + vetorTexto(velocidade));
        linhas.emplace_back("Energia por turno: " + std::to_string(vegetal->getEnergiaPorTurno()));
        linhas.emplace_back("Energia minima para reproducao: " + std::to_string(vegetal->getEnergiaMinimaReproducao()));
        linhas.emplace_back("Energia por semente: " + std::to_string(vegetal->getEnergiaPorSemente()));
        linhas.emplace_back("Quantidade maxima de sementes: " + std::to_string(vegetal->getQuantidadeMaximaSementes()));
        linhas.emplace_back("Raio de dispersao: " + std::to_string(vegetal->getRaioDispersao()));
        linhas.emplace_back("Pode reproduzir: " + std::string(vegetal->podeReproduzir() ? "sim" : "nao"));
        linhas.emplace_back("Taxa de reproducao: " + taxa.str());
    }

    linhas.emplace_back("EVENTOS RECENTES");
    const auto& eventos = gSimulacao->getEventos();
    const std::size_t inicio = eventos.size() > 5 ? eventos.size() - 5 : 0;
    for (std::size_t i = inicio; i < eventos.size(); ++i)
        linhas.emplace_back("- " + eventos[i]);
}

void PainelDeInformacoes::atualizar(unsigned int linha) const {
    if (linha < linhas.size()) std::cout << linhas[linha];
}

} // namespace Paineis
