#ifndef PAINELDESIMULACAO_H
#define PAINELDESIMULACAO_H

#include "../Simulacao/GerenciadorSimulacao.hpp"

namespace Paineis {

class PainelDeSimulacao {
private:
    Simulacao::GerenciadorSimulacao* gSimulacao = nullptr;

public:
    void setGS(Simulacao::GerenciadorSimulacao* simulacao) { gSimulacao = simulacao; }
    void atualizar(unsigned int linha) const;
};

} // namespace Paineis

#endif
