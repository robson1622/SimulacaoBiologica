#include "GerenciadorDePaineis.h"
#include <iostream>
#include <algorithm>

using namespace std;

namespace Paineis{
    

    GerenciadorDePaineis::GerenciadorDePaineis(int *velocidadeIteracao)
        :   
            largura(0),
            altura(0),
            pControle(0,0,velocidadeIteracao),
            pMenu()
    {
        
    }

    GerenciadorDePaineis::~GerenciadorDePaineis(){
    }
    void GerenciadorDePaineis::setGSimulacao(Simulacao::GerenciadorSimulacao *gs){
        largura = (gs ? static_cast<uint>(gs->getLargura()) : 0);
        altura = (gs ? static_cast<uint>(gs->getAltura()) : 0);
        pInfors.setGS(gs);
        pSimulacao.setGS(gs);
    }
    Preset GerenciadorDePaineis::definirPreset(){
        Preset p = pMenu.atualizar();
        pControle.setDimenssao(p.getLargura(),p.getAltura());
        largura = 80 + p.getLargura();
        altura = 40 + p.getAltura();
        dimenssionarTela(largura,altura);
        return p;
    }

    void GerenciadorDePaineis::atualizar(){
        limparTela();

        // Ordem de desenho: simulação (mapa) → informações → controle.
        // O menu é tratado à parte, pois tem seu próprio loop de estados.
        for (uint linha = 0; linha < altura; ++linha) {
            pSimulacao.atualizar(linha);
            if (linha < 13){
                pInfors.atualizar(linha);
            }
        }

        for (uint linha = 0; linha < 10; ++linha) {
            EstadoDoPainel estado = pControle.atualizar(linha);
            if (estado == EstadoDoPainel::ENCERRADO) break;
        }
    }
}