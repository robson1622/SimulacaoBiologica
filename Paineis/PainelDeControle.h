#ifndef PAINEL_DE_CONTROLE_H
#define PAINEL_DE_CONTROLE_H

#include <algorithm>
#include <string>
#include "Painel.h"
#include "Cursor.h"
#include "GerenciadorSimulacao.h"
#include "Terminal.h"

namespace Paineis {

// Visivel so durante a simulacao. Dono do Cursor.
class PainelDeControle : public Painel {
public:
    enum class Comando { NENHUM, ENCERRAR };

private:
    static constexpr uint32_t VELOCIDADE_MAX = 30;
    static constexpr uint32_t MAX_ATRIBUTOS = 6;

    uint32_t velocidadeIteracao;       // 0 = parado, 1 = 1 iteracao/s, ...
    uint32_t velocidadeAnterior;       // para retomar depois de pausar
    Cursor cursor;
    GerenciadorSimulacao* sim = nullptr;

public:
    PainelDeControle(uint32_t largura, uint32_t altura, uint32_t velocidadeIteracao = 1)
        : Painel(largura, altura), velocidadeIteracao(velocidadeIteracao),
          velocidadeAnterior(velocidadeIteracao ? velocidadeIteracao : 1) {}

    void setSimulacao(GerenciadorSimulacao* s) {
        sim = s;
        cursor.setPosition(Vetor(0, 0));
        if (sim) sim->setVelocidade(velocidadeIteracao);
    }

    const Cursor& getCursor() const { return cursor; }

    // Interpreta uma tecla. Devolve ENCERRAR quando o usuario pede para sair.
    Comando processarTecla(Terminal::Tecla t) {
        if (!sim) return Comando::NENHUM;
        const int lado = sim->getTamanho();
        switch (t) {
            case Terminal::Tecla::CIMA:     cursor.mover(Vetor(0, -1), lado); break;
            case Terminal::Tecla::BAIXO:    cursor.mover(Vetor(0, 1), lado);  break;
            case Terminal::Tecla::ESQUERDA: cursor.mover(Vetor(-1, 0), lado); break;
            case Terminal::Tecla::DIREITA:  cursor.mover(Vetor(1, 0), lado);  break;
            case Terminal::Tecla::MAIS:
                setVelocidade(std::min(velocidadeIteracao + 1, VELOCIDADE_MAX)); break;
            case Terminal::Tecla::MENOS:
                setVelocidade(velocidadeIteracao > 0 ? velocidadeIteracao - 1 : 0); break;
            case Terminal::Tecla::ESPACO:
                if (velocidadeIteracao > 0) { velocidadeAnterior = velocidadeIteracao; setVelocidade(0); }
                else setVelocidade(velocidadeAnterior);
                break;
            case Terminal::Tecla::ESC: return Comando::ENCERRAR;
            default: break;
        }
        return Comando::NENHUM;
    }

    void desenhar() override {
        if (!sim) return;
        const Vetor pos = cursor.getPosicao();
        escreverLinha(0, "== CONTROLE ==");
        escreverLinha(1, "Velocidade: " + std::to_string(velocidadeIteracao) +
                         (velocidadeIteracao == 0 ? " (parado)" : " it/s"));
        escreverLinha(2, "");
        escreverLinha(3, "Cursor: (" + std::to_string(pos.x) + ", " + std::to_string(pos.y) + ")");

        Renderizavel* alvo = cursor.alvo();
        Renderizavel::Atributos attrs = alvo ? alvo->atributos() : Renderizavel::Atributos{};
        escreverLinha(4, alvo ? "-- Ser selecionado --" : "-- Celula vazia --");
        for (uint32_t i = 0; i < MAX_ATRIBUTOS; ++i)
            escreverLinha(5 + i, i < attrs.size() ? "  " + attrs[i].first + ": " + attrs[i].second : "");

        escreverLinha(11, "Setas/WASD: mover cursor");
        escreverLinha(12, "+/-: velocidade  ESPACO: pausa");
        escreverLinha(13, "ESC: encerrar simulacao");
    }

private:
    void setVelocidade(uint32_t v) {
        velocidadeIteracao = v;
        if (sim) sim->setVelocidade(v);
    }
};

} // namespace Paineis
#endif
