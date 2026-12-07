#ifndef PAINELDECONTROLE_H
#define PAINELDECONTROLE_H

#include "../Renderizacao/Cursor.h"
#include "../Simulacao/GerenciadorSimulacao.hpp"
#include <vector>
#include <thread>

using namespace std;
namespace Paineis{
    enum class Comandos{
        CIMA = 0,   // W
        BAIXO,      // S
        ESQUERDA,   // A
        DIREITA,    // D
        ESPACO,     // SPACE
        ESC         // ESC
    };
    enum class IterarCursor{
        PROXIMO = 0,
        ANTERIOR,
        PARADO
    };
    enum class EstadoDoPainel{
        EXECUTANDO = 0,
        ENCERRADO,
        PAUSADO,
        NONE
    };

class PainelDeControle{
    private:
        int largura;
        int altura;
        Renderizacao::Cursor *cursor;
        int *velocidadeIteracao;
        IterarCursor iteradorCursor;
        EstadoDoPainel estado;

        std::thread threadEntrada;
        std::queue<Comandos> filaComandos;
        std::mutex mtxFila;
        std::atomic<bool> rodando;

        void executaComando();

    public:
        PainelDeControle(int larg, int alt,int *veloIteracao);
        ~PainelDeControle();
        void setDimenssao(int larg,int alt) { largura = larg; altura = alt;}
        // Responsável por desenhar o elemeto selecionado pelo cursor e capturar as entradas do terminal 
        // a fim de modificar parametros da simulação em tempo de execução.
        // O painel é composto por tantas linhas quanto os seres posuem de atributos, ao chamar atualizar passando uma linha,
        // a função utiliza o cout para mostrar esta linha no terminal.
        EstadoDoPainel atualizar(uint linha);
        // Implementa a thread que captura as entradas do terminal, não é preciso pressionar enter para enviar o comando.
        void threadCapturaEntradaTerminal();
};
}
#endif