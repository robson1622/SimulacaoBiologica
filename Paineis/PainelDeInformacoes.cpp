#include "PainelDeInformacoes.h"
#include "../Simulacao/Especie.hpp"
#include <iostream>
#include <string>

using namespace std;

namespace Paineis{

    PainelDeInformacoes::PainelDeInformacoes()
        : gSimulacao(nullptr)
    {
    }

    PainelDeInformacoes::~PainelDeInformacoes(){
    }

    void PainelDeInformacoes::atualizar(const uint linha){
        if (!gSimulacao) return;

        switch (linha) {
            case 0:
                cout << "===== Simulacao =====" << endl;
                break;
            case 1:
                cout << "Turno atual: " << gSimulacao->getTurno() << endl;
                break;
            case 2:
                cout << "Dimensoes: "
                     << gSimulacao->getLargura() << "x"
                     << gSimulacao->getAltura() << endl;
                break;
            case 3:
                cout << "Total de seres vivos: "
                     << gSimulacao->getQuantidadeSeresVivos() << endl;
                break;
            case 4:
                cout << "Raposas: "
                     << gSimulacao->getQuantidadeEspecie(Simulacao::Especie::RAPOSA) << endl;
                break;
            case 5:
                cout << "Aguias: "
                     << gSimulacao->getQuantidadeEspecie(Simulacao::Especie::AGUIA) << endl;
                break;
            case 6:
                cout << "Cobras: "
                     << gSimulacao->getQuantidadeEspecie(Simulacao::Especie::COBRA) << endl;
                break;
            case 7:
                cout << "Galinhas: "
                     << gSimulacao->getQuantidadeEspecie(Simulacao::Especie::GALINHA) << endl;
                break;
            case 8:
                cout << "Coelhos: "
                     << gSimulacao->getQuantidadeEspecie(Simulacao::Especie::COELHO) << endl;
                break;
            case 9:
                cout << "Vegetais: "
                     << gSimulacao->getQuantidadeEspecie(Simulacao::Especie::PLANTA) << endl;
                break;
            case 10:
                cout << "Animais mortos: "
                     << (gSimulacao->todosAnimaisMortos() ? "sim" : "nao") << endl;
                break;
            case 11:
                cout << "Cadeia alimentar quebrada: "
                     << (gSimulacao->cadeiaAlimentarQuebrada() ? "sim" : "nao") << endl;
                break;
            case 12:
                cout << "Eventos recentes:" << endl;
                break;
            default: {
                // Linhas 13+ exibem os eventos, um por linha.
                const std::vector<std::string>& eventos = gSimulacao->getEventos();
                uint idx = linha - 13;
                if (idx < eventos.size()) {
                    cout << "  - " << eventos[idx] << endl;
                }
                break;
            }
        }
    }
}