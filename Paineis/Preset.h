#ifndef PRESET_H
#define PRESET_H

#include <string>

class Preset {
public:
    static constexpr int JANELA_MIN = 5;
    static constexpr int JANELA_MAX = 30;
    static constexpr int ITERACOES_MAX = 1000000;
    // Regra do enunciado: "sempre ativo" (so exibido no menu, nao editavel)
    static constexpr bool PARAR_SE_TODOS_ANIMAIS_MORREM = true;

    int id = -1;
    int tamanhoJanela = 20;            // lado do quadrado
    int quantidadeSeres = 30;
    int quantidadeIteracoes = 200;     // numero maximo de iteracoes
    bool pararSeCadeiaQuebrar = true;  // todos os seres de uma especie morreram
    std::string nomePreset;            // preenchido ao carregar um preset

    bool validar(std::string& erro) const {
        if (tamanhoJanela < JANELA_MIN || tamanhoJanela > JANELA_MAX) {
            erro = "Tamanho da janela deve estar entre " + std::to_string(JANELA_MIN) +
                   " e " + std::to_string(JANELA_MAX);
            return false;
        }
        const int celulas = tamanhoJanela * tamanhoJanela;
        if (quantidadeSeres < 1 || quantidadeSeres > celulas) {
            erro = "Quantidade de seres deve estar entre 1 e " + std::to_string(celulas) +
                   " (celulas da janela)";
            return false;
        }
        if (quantidadeIteracoes < 1 || quantidadeIteracoes > ITERACOES_MAX) {
            erro = "Numero maximo de iteracoes deve estar entre 1 e " + std::to_string(ITERACOES_MAX);
            return false;
        }
        return true;
    }
};
#endif
