
#ifndef PAINEL_DE_MENU_H
#define PAINEL_DE_MENU_H

#include "../Preset.hpp"

#define MENU_INICIAL 0
#define MENU_CONFIGURACAO_PRESET 1
#define MENU_CARREGAR_PRESET 2
#define MENU_VISUALIZAR_LOGS 3
#define INICIAR_SIMULACAO 4
#define SAIR 5
#include <iostream>
using namespace std;

namespace Paineis{

    void limparTela();
    void dimenssionarTela(int largura, int altura);

    class PainelDeMenu {
        private:
            uint8_t statusAtual;
            Preset presetAtual;
            
            void mostrarMenuInicial();
            void mostrarMenuConfiguracaoPreset();
            void mostrarMenuCarregarPreset();
            void mostrarMenuVisualizarLogs();
            void mostrarMenuSair();
        
        public:
            PainelDeMenu();
            ~PainelDeMenu();
            Preset atualizar();
    };
}

#endif 