#include "GerenciadorDePaineis.h"
#include "../Simulacao/GerenciadorSimulacao.hpp"
#include "../Simulacao/Especie.hpp"
#include "../Preset.hpp"

#include <iostream>
#include <memory>
#include <chrono>
#include <thread>
#include <string>

using namespace std;
using namespace Simulacao;
using namespace Paineis;

int main(){
    // 1. Cria um preset de teste.
    int velo = 1;
    // 2. Cria o gerenciador de simulação.
    
    // 3. Popula o mapa.
    

    // 4. Cria o gerenciador de painéis.
    GerenciadorDePaineis gerenciador(&velo);
    Preset pre = gerenciador.definirPreset();
    cout << "Passou daqui" <<endl;
    GerenciadorSimulacao simulacao(pre.getLargura(), pre.getAltura());
    gerenciador.setGSimulacao(&simulacao);
    simulacao.gerarPopulacaoAleatoria(Especie::RAPOSA,  pre.getQuantidadeRaposas());
    simulacao.gerarPopulacaoAleatoria(Especie::AGUIA,   pre.getQuantidadeAguias());
    simulacao.gerarPopulacaoAleatoria(Especie::COBRA,   pre.getQuantidadeCobras());
    simulacao.gerarPopulacaoAleatoria(Especie::GALINHA, pre.getQuantidadeGalinhas());
    simulacao.gerarPopulacaoAleatoria(Especie::COELHO,  pre.getQuantidadeCoelhos());
    simulacao.gerarPopulacaoAleatoria(Especie::PLANTA,  pre.getQuantidadePlantas());

    // 5. Loop de teste: atualiza os painéis e executa turnos.
    for (int turno = 0; turno < 10; ++turno) {
        cout << "===== TURNO " << simulacao.getTurno() << " =====\n\n";

        gerenciador.atualizar();

        simulacao.executarTurno();

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    cout << "\nTeste encerrado.\n";
    return 0;
}