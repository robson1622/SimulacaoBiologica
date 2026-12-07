#include "GerenciadorPrincipal.h"

#include <chrono>
#include <cstdio>
#include <fcntl.h>
#include <iostream>
#include <limits>
#include <termios.h>
#include <thread>
#include <unistd.h>

GerenciadorPrincipal::GerenciadorPrincipal()
    : preset(),
      velocidadeIteracao(500),
      gSimulacao(nullptr),
      gPaineis(nullptr),
      gPersistencia(nullptr),
      executando(false) {
    gPaineis = std::make_unique<Paineis::GerenciadorDePaineis>(&velocidadeIteracao);
}

char GerenciadorPrincipal::lerTeclaPosix() {
    termios oldt{};
    tcgetattr(STDIN_FILENO, &oldt);
    termios newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = std::getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return (ch == EOF) ? '\0' : static_cast<char>(ch);
}

void GerenciadorPrincipal::configurarPreset() {
    std::cout << "\n--- Configuracao do Preset ---\n";
    std::cout << "1. Usar configuracao padrao\n";
    std::cout << "2. Informar largura e altura\n";
    std::cout << "Escolha: ";

    int opc = 1;
    if (!(std::cin >> opc)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        opc = 1;
    } else {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    if (opc == 2) {
        int largura = 20;
        int altura = 15;
        std::cout << "Largura: ";
        std::cin >> largura;
        std::cout << "Altura: ";
        std::cin >> altura;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        // TODO: substituir pelos setters reais de Preset, se existirem
        // preset.setLargura(largura);
        // preset.setAltura(altura);
        (void)largura;
        (void)altura;
    }
}

void GerenciadorPrincipal::inicializarModulos() {
    // TODO: substituir pelos getters reais de largura e altura de Preset
    int largura = 20;
    int altura = 15;

    gSimulacao = std::make_unique<Simulacao::GerenciadorSimulacao>(largura, altura);

    // TODO: passar o ponteiro real da lista de seres vivos de gSimulacao
    // gPersistencia = std::make_unique<Persistencia::GerenciadorDePersistencia>(
    //     &gSimulacao->getListaSeresVivos(),
    //     &preset,
    //     "data"
    // );
}

void GerenciadorPrincipal::renderizar() {
    if (!gPaineis) {
        return;
    }
    // TODO: chamar o método real de atualização/exibição de GerenciadorDePaineis
    // gPaineis->atualizar();
}

void GerenciadorPrincipal::executarLoopSimulacao() {
    if (!gSimulacao) {
        return;
    }

    bool simulando = true;
    while (simulando && executando) {
        renderizar();

        char tecla = lerTeclaPosix();
        if (tecla == 'q' || tecla == 'Q') {
            simulando = false;
        } else if (tecla == ' ' || tecla == '\n') {
            // TODO: chamar o método real de avanço de turno de GerenciadorSimulacao
            // gSimulacao->executarTurno();
        } else if (tecla == '+' || tecla == '=') {
            velocidadeIteracao = (velocidadeIteracao > 100) ? velocidadeIteracao - 100 : 100;
        } else if (tecla == '-') {
            velocidadeIteracao += 100;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

void GerenciadorPrincipal::finalizarSimulacao() {
    // TODO: chamar o método real de persistência/salvamento em gPersistencia, se aplicável
    gSimulacao.reset();
    gPersistencia.reset();
}

void GerenciadorPrincipal::run() {
    executando = true;

    while (executando) {
        std::cout << "\n=== SIMULACAO BIOLOGICA ===\n";
        std::cout << "1. Configurar preset e iniciar simulacao\n";
        std::cout << "0. Sair\n";
        std::cout << "Opcao: ";

        int opcao = 0;
        if (!(std::cin >> opcao)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (opcao == 0) {
            executando = false;
            break;
        }

        if (opcao == 1) {
            configurarPreset();
            inicializarModulos();
            executarLoopSimulacao();
            finalizarSimulacao();
        }
    }
}