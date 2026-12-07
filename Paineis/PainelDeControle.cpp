#include "PainelDeControle.h"

#include <iostream>

namespace Paineis {

PainelDeControle::PainelDeControle()
    : cursor(&Renderizacao::Cursor::getInstance()) {}

void PainelDeControle::setDimenssao(int larguraMapa, int alturaMapa) {
    largura = larguraMapa;
    altura = alturaMapa;
}

AcaoControle PainelDeControle::processarTecla(int tecla, bool& modoAutomatico) {
    switch (tecla) {
        case TECLA_CIMA:
            cursor->mover(0, -1, largura, altura);
            return AcaoControle::NENHUMA;
        case TECLA_BAIXO:
            cursor->mover(0, 1, largura, altura);
            return AcaoControle::NENHUMA;
        case TECLA_ESQUERDA:
            cursor->mover(-1, 0, largura, altura);
            return AcaoControle::NENHUMA;
        case TECLA_DIREITA:
            cursor->mover(1, 0, largura, altura);
            return AcaoControle::NENHUMA;
        case 'A':
            modoAutomatico = !modoAutomatico;
            return AcaoControle::NENHUMA;
        case 'L':
            return AcaoControle::CONSULTAR_LOGS;
        case 'Q':
        case TECLA_FIM:
        case 4:
            return AcaoControle::ENCERRAR;
        case '\n':
            modoAutomatico = false;
            return AcaoControle::AVANCAR_TURNO;
        default:
            return AcaoControle::NENHUMA;
    }
}

void PainelDeControle::atualizar(unsigned int linha, bool modoAutomatico) const {
    switch (linha) {
        case 0: std::cout << "CONTROLES"; break;
        case 1: std::cout << "Setas: mover cursor"; break;
        case 2: std::cout << "ENTER: avancar turno"; break;
        case 3: std::cout << "A: alternar modo manual/automatico"; break;
        case 4: std::cout << "L: consultar logs"; break;
        case 5: std::cout << "Q: encerrar simulacao"; break;
        case 6: std::cout << "Modo atual: " << (modoAutomatico ? "automatico" : "manual"); break;
        default: break;
    }
}

} // namespace Paineis
