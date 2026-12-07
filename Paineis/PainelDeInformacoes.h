#ifndef PAINELINFORMACOES_H
#define PAINELINFORMACOES_H

#include "../Simulacao/GerenciadorSimulacao.hpp"

#include <string>
#include <vector>

namespace Paineis {

class PainelDeInformacoes {
private:
    Simulacao::GerenciadorSimulacao* gSimulacao = nullptr;
    std::vector<std::string> linhas;

public:
    void setGS(Simulacao::GerenciadorSimulacao* simulacao) { gSimulacao = simulacao; }
    void preparar();
    std::size_t getQuantidadeLinhas() const { return linhas.size(); }
    void atualizar(unsigned int linha) const;
};

} // namespace Paineis

#endif
