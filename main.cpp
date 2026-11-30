
#include <iostream>
#include <cassert>

#include "Simulacao/Animal.hpp"

using namespace Simulacao;

int main() {

    Animal raposa(
        Vetor(5, 5),
        Especie::RAPOSA,
        85
    );

    assert(!raposa.estaImobilizado());
    assert(raposa.podeMovimentar());
    assert(raposa.podeReproduzir());
    assert(raposa.podeCacar());

    std::cout << "[OK] Estado inicial\n";


    // Simular falha na captura

    raposa.imobilizar();

    assert(raposa.estaImobilizado());
    assert(raposa.getTurnosImobilizado() == 2);
    assert(raposa.getMovimentosRestantes() == 0);

    assert(!raposa.podeMovimentar());
    assert(!raposa.podeCacar());
    assert(!raposa.podeReproduzir());

    std::cout << "[OK] Aplicacao da penalidade\n";


    // Primeiro turno

    raposa.atualizar();

    assert(raposa.estaImobilizado());
    assert(raposa.getTurnosImobilizado() == 1);
    assert(!raposa.podeMovimentar());
    assert(raposa.getEnergia() == 83);

    std::cout << "[OK] Primeiro turno imobilizado\n";


    // Segundo turno

    raposa.atualizar();

    assert(raposa.estaImobilizado());
    assert(raposa.getTurnosImobilizado() == 0);
    assert(!raposa.podeMovimentar());
    assert(raposa.getEnergia() == 81);

    std::cout << "[OK] Segundo turno imobilizado\n";


    // Terceiro turno

    raposa.atualizar();

    assert(!raposa.estaImobilizado());
    assert(raposa.podeMovimentar());
    assert(raposa.podeCacar());

    assert(raposa.getMovimentosRestantes()
           == raposa.getVelocidadeMaxima());

    assert(raposa.getEnergia() == 79);

    std::cout << "[OK] Recuperacao dos movimentos\n";


    // Verificar deslocamento apos recuperacao

    assert(raposa.movimentar(Vetor(1, 0)));

    assert(raposa.getPosicao() == Vetor(6, 5));
    assert(raposa.getEnergia() == 78);

    std::cout << "[OK] Movimento apos penalidade\n";

    std::cout << "\nTodos os testes passaram!\n";

    return 0;
}
