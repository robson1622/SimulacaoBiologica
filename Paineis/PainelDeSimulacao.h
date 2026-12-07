#ifndef PAINELDESIMULACAO_H
#define PAINELDESIMULACAO_H

#include "../Simulacao/GerenciadorSimulacao.hpp"

namespace Paineis{
    class PainelDeSimulacao{
        private:
        Simulacao::GerenciadorSimulacao *gSimulacao;
        public:
        PainelDeSimulacao();
        ~PainelDeSimulacao();
        void setGS(Simulacao::GerenciadorSimulacao *gs) { gSimulacao = gs;}
        // Responsável por desenhar na tela uma linha específica passada.
        void atualizar(uint linha);
    };
}
#endif