#ifndef PAINEL_DE_SIMULACAO_H
#define PAINEL_DE_SIMULACAO_H

#include <iostream>
#include <string>
#include <vector>
#include "Painel.h"
#include "Renderizavel.h"
#include "Cursor.h"
#include "GerenciadorSimulacao.h"

namespace Paineis {

// Desenha o mapa quadrado. Cada celula ocupa 2 colunas (largura de um emoji).
class PainelDeSimulacao : public Painel {
    const GerenciadorSimulacao* sim = nullptr;
    const Cursor* cursor = nullptr;

    static std::string celula(const std::string& rep) {
        return rep.size() == 1 ? rep + " " : rep;   // ASCII de 1 coluna -> completa
    }

public:
    PainelDeSimulacao(uint32_t largura, uint32_t altura) : Painel(largura, altura) {}

    void setSimulacao(const GerenciadorSimulacao* s) {
        sim = s;
        if (sim) setDimensoes(2 * sim->getTamanho() + 2, sim->getTamanho() + 2);
    }
    void setCursor(const Cursor* c) { cursor = c; }

    void desenhar() override {
        if (!sim) return;
        const int n = sim->getTamanho();
        const std::string vazia = "\033[2m. \033[0m";
        std::vector<std::string> cel(static_cast<size_t>(n) * n, vazia);

        for (auto* r : Renderizavel::getRenderizaveis()) {
            Vetor p = r->getPosicao();
            if (p.x >= 0 && p.y >= 0 && p.x < n && p.y < n)
                cel[p.y * n + p.x] = celula(r->getRepresentacao());
        }
        if (cursor) {
            Vetor p = cursor->getPosicao();
            if (p.x >= 0 && p.y >= 0 && p.x < n && p.y < n) {
                std::string& c = cel[p.y * n + p.x];
                std::string base = (c == vazia) ? celula(cursor->getRepresentacao()) : c;
                c = "\033[7m" + base + "\033[0m";     // video reverso destaca a celula
            }
        }

        std::string borda = "+";
        for (int i = 0; i < n; ++i) borda += "--";
        borda += "+";

        Terminal::irPara(origemY, origemX);
        std::cout << borda;
        for (int y = 0; y < n; ++y) {
            Terminal::irPara(origemY + 1 + y, origemX);
            std::cout << '|';
            for (int x = 0; x < n; ++x) std::cout << cel[y * n + x];
            std::cout << '|';
        }
        Terminal::irPara(origemY + n + 1, origemX);
        std::cout << borda;
    }
};

} // namespace Paineis
#endif
