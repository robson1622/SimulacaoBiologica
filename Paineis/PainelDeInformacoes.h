#ifndef PAINELINFORMACOES_H
#define PAINELINFORMACOES_H

#include "../Simulacao/GerenciadorSimulacao.hpp"

namespace Paineis{
class PainelDeInformacoes{
    private:
    Simulacao::GerenciadorSimulacao *gSimulacao;

    public:
    PainelDeInformacoes();
    ~PainelDeInformacoes();
    void setGS(Simulacao::GerenciadorSimulacao *gs) { gSimulacao = gs;}
    void atualizar(const uint linha);
};
}

#endif