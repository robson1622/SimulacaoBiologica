#ifndef CURSOR_HPP
#define CURSOR_HPP

#include "Renderizavel.hpp"
#include <string>

namespace Renderizacao {

// Cursor de selecao de celulas. A posicao e independente da lista de seres
// vivos, portanto tambem pode selecionar celulas vazias ou camadas sobrepostas.
class Cursor : public Renderizavel {
private:
    Cursor();

public:
    static Cursor& getInstance();

    void mover(int deslocamentoX, int deslocamentoY, int largura, int altura);
    void operator++();
    void operator--();
    const Renderizavel& getAlvo() const;
    std::string renderizar() const override;
};

} // namespace Renderizacao

#endif
