#ifndef GERENCIADORPAINEIS_H
#define GERENCIADORPAINEIS_H
#include "PainelDeControle.h"
#include "PainelDeInformacoes.h"
#include "PainelDeMenu.h"
#include "PainelDeSimulacao.h"
#include "../Simulacao/GerenciadorSimulacao.hpp"

namespace Paineis{

    enum class EstadoGerenciador{
        AGUARDANDO_CONFIGURACAO = 0,
        PRESET_CONFIGURADO,
        SIMUCACAO_AUTORIZA,
        SIMULACAO_CONCLUIDA,
        SIMULACAO_CANCELADA
    };
class GerenciadorDePaineis{
    private :
    uint largura;
    uint altura;
    PainelDeControle pControle;
    PainelDeMenu pMenu;
    PainelDeInformacoes pInfors;
    PainelDeSimulacao pSimulacao;

    public:
    GerenciadorDePaineis(int *velocidadeIteracao);
    ~GerenciadorDePaineis();
    void setGSimulacao(Simulacao::GerenciadorSimulacao *gs);
    Preset definirPreset();
    void atualizar();
};
}

#endif
