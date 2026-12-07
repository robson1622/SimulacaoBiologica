#include "PainelDeControle.h"
#include <iostream>
#include <chrono>
#include <cstdio>

using namespace std;

namespace Paineis{

    PainelDeControle::PainelDeControle(int larg, int alt,int *veloIteracao)
        : largura(larg), altura(alt),
          cursor(&Renderizacao::Cursor::getInstance()),
          velocidadeIteracao(veloIteracao),
          iteradorCursor(IterarCursor::PARADO),
          rodando(true),
          estado(EstadoDoPainel::PAUSADO)
    {
        
    }

    PainelDeControle::~PainelDeControle(){
        rodando.store(false);
        if (threadEntrada.joinable()) {
            threadEntrada.detach(); // getline bloqueado não pode ser cancelado
        }
    }
    void PainelDeControle::executaComando(){
        std::lock_guard<std::mutex> lock(mtxFila);
        while (!filaComandos.empty()) {
            Comandos cmd = filaComandos.front();
            filaComandos.pop();
            estado = EstadoDoPainel::EXECUTANDO;
            switch (cmd) {
                case Comandos::CIMA:
                    *velocidadeIteracao += 1;
                    break;
                case Comandos::BAIXO:
                    if (*velocidadeIteracao > 0) 
                        *velocidadeIteracao -= 1;
                    break;
                case Comandos::ESQUERDA:
                    cursor->operator--();
                    break;
                case Comandos::DIREITA:
                    cursor->operator++();
                    break;
                case Comandos::ESPACO:
                    estado = (EstadoDoPainel::PAUSADO == estado ? EstadoDoPainel::EXECUTANDO : EstadoDoPainel::PAUSADO);
                    break;
                case Comandos::ESC:
                    cout << "Comando: ESC" << endl;
                    rodando = false;
                    estado = EstadoDoPainel::ENCERRADO;
                    break;
            }
        }
    }
    EstadoDoPainel PainelDeControle::atualizar(uint linha){
        if (!rodando){
            threadEntrada = std::thread(&PainelDeControle::threadCapturaEntradaTerminal, this);
            rodando = true;
        }
        executaComando();
        return estado;
    }

    void PainelDeControle::threadCapturaEntradaTerminal(){
        string entrada;
        while (rodando.load()) {
            if (!std::getline(std::cin, entrada)) {
                rodando.store(false);
                break;
            }
            if (entrada.empty()) continue;

            char c = entrada[0];
            Comandos cmd;
            bool valido = true;
            switch (c) {
                case 'w': case 'W': cmd = Comandos::CIMA; break;
                case 's': case 'S': cmd = Comandos::BAIXO; break;
                case 'a': case 'A': cmd = Comandos::ESQUERDA; break;
                case 'd': case 'D': cmd = Comandos::DIREITA; break;
                case ' ':            cmd = Comandos::ESPACO; break;
                case 27:             cmd = Comandos::ESC; break; // ESC
                default: valido = false; break;
            }
            if (!valido) continue;

            std::lock_guard<std::mutex> lock(mtxFila);
            filaComandos.push(cmd);
        }
    }
}