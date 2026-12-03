#ifndef PAINEL_H
#define PAINEL_H

#include <cstdint>
#include <iostream>
#include <string>
#include "../Preset.hpp"
#include "Terminal.h"

namespace Paineis {

class Painel {
protected:
    uint32_t largura;
    uint32_t altura;
    uint32_t origemX = 1;   // coluna (1 = canto esquerdo do terminal)
    uint32_t origemY = 1;   // linha

    // Escreve uma linha de texto ASCII da area do painel, preenchendo com
    // espacos ate "largura" (assim nao sobra lixo do quadro anterior).
    void escreverLinha(uint32_t linha, std::string txt) const {
        if (txt.size() > largura) txt.resize(largura);
        else txt.append(largura - txt.size(), ' ');
        Terminal::irPara(origemY + linha, origemX);
        std::cout << txt;
    }

public:
    Painel(uint32_t largura, uint32_t altura) : largura(largura), altura(altura) {}
    // bloqueante
    virtual void executar(Preset&) {}

    virtual void desenhar() {}

    void setOrigem(uint32_t x, uint32_t y) { origemX = x; origemY = y; }
    void setDimensoes(uint32_t l, uint32_t a) { largura = l; altura = a; }
    uint32_t getLargura() const { return largura; }
    uint32_t getAltura() const { return altura; }

    virtual ~Painel() = default;
};

} // namespace Paineis
#endif
