#include "GerenciadorPrincipal.h"

#include <chrono>
#include <iostream>
#include <limits>
#include <thread>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

namespace {

// Leitura simples de tecla (POSIX: Linux e macOS)
char lerTecla() {
    termios oldt{};
    tcgetattr(STDIN_FILENO, &oldt);
    termios newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return (ch == EOF) ? '\0' : static_cast<char>(ch);
}

} // namespace

GerenciadorPrincipal::GerenciadorPrincipal()
    : gPaineis(&gSimulacao),
      gSimulacao(),
      gPersistencia(),
      preset() {}

void GerenciadorPrincipal::renderizar() {
    gPaineis.atualizar();
    gPaineis.renderizar();
}

void GerenciadorPrincipal::run() {
    executando = true;

    while (executando) {
        // 1. Fluxo inicial: configurar ou carregar o Preset usando o que já existe
        int opcaoMenu = gPaineis.exibirMenuInicial(); // 1: Novo Preset | 2: Carregar Preset | 3: Logs | 0: Sair
        if (opcaoMenu == 0) {
            executando = false;
            break;
        }

        if (opcaoMenu == 1) {
            preset.configurar(); // Delega a leitura/sorteio de dimensões e populações ao próprio Preset
        } else if (opcaoMenu == 2) {
            preset = gPersistencia.carregarPreset(); // Reaproveita PresetDao já implementado
        } else if (opcaoMenu == 3) {
            gPersistencia.consultarLogs();
            continue;
        } else {
            continue;
        }

        // 2. Inicializa a simulação a partir do Preset configurado
        gSimulacao.iniciar(preset);
        bool simulando = true;

        // 3. Loop principal da simulação (delega controles e estado aos painéis/gerenciadores)
        while (simulando) {
            renderizar();

            if (gSimulacao.deveEncerrar()) {
                simulando = false;
                break;
            }

            char tecla = lerTecla();
            if (tecla != '\0') {
                // PainelDeControle / GerenciadorDePaineis trata setas (Cursor), pausa, velocidade e saída
                if (!gPaineis.processarEntrada(tecla)) {
                    simulando = false;
                }
            }

            if (simulando && gPaineis.estaEmModoAutomatico()) {
                ++gSimulacao;
                std::this_thread::sleep_for(
                    std::chrono::milliseconds(gPaineis.getIntervaloMs())
                );
            } else if (simulando && (tecla == ' ' || tecla == '\n')) {
                ++gSimulacao;
            } else {
                std::this_thread::sleep_for(std::chrono::milliseconds(20));
            }
        }

        // 4. Encerramento e persistência ao final da execução
        gPersistencia.salvarEventos(gSimulacao.getEventos());
    }
}