#include "PainelDeSimulacao.h"
#include "../Renderizacao/Cursor.h"
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

namespace Paineis{

    PainelDeSimulacao::PainelDeSimulacao()
        : gSimulacao(nullptr)
    {
    }

    PainelDeSimulacao::~PainelDeSimulacao(){
    }

    void PainelDeSimulacao::atualizar(uint linha){
        if (!gSimulacao) return;

        int largura = gSimulacao->getLargura();
        int altura  = gSimulacao->getAltura();

        if (linha >= static_cast<uint>(altura)) return;

        // Grade de células: cada célula é uma string (emoji pode ter vários bytes).
        std::vector<std::vector<std::string>> grade(
            altura, std::vector<std::string>(largura, "."));

        // Espaços livres: usa buscarPosicoesLivres para obter os pontos vazios.
        Vetor centro(largura / 2, altura / 2);
        int raio = std::max(largura, altura);
        for (const Vetor& v : gSimulacao->buscarPosicoesLivres(centro, raio)) {
            int x = v.getX();
            int y = v.getY();
            if (x >= 0 && x < largura && y >= 0 && y < altura) {
                grade[y][x] = " ";
            }
        }

        // Seres vivos: desenha cada ser na sua posição.
        for (const auto& ser : gSimulacao->getSeresVivos()) {
            int x = ser->getPosicao().getX();
            int y = ser->getPosicao().getY();
            if (x >= 0 && x < largura && y >= 0 && y < altura) {
                grade[y][x] = ser->renderizar();
            }
        }

        // Cursor (singleton): desenha "[]" na posição do cursor.
        Renderizacao::Cursor& cursor = Renderizacao::Cursor::getInstance();
        int cx = cursor.getPosicao().getX();
        int cy = cursor.getPosicao().getY();
        if (cx >= 0 && cx < largura && cy >= 0 && cy < altura) {
            grade[cy][cx] = "[]";
        }

        // Imprime apenas a linha pedida
        for (const std::string& celula : grade[linha]) {
            cout << celula;
        }
        cout << endl;
    }
}