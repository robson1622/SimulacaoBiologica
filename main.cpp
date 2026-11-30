#include <iostream>
#include <cassert>

#include "Simulacao/GerenciadorSimulacao.hpp"

using namespace Simulacao;

int main() {

    // CONSTRUTOR

    GerenciadorSimulacao simulacao(10, 8);

    assert(simulacao.getLargura() == 10);
    assert(simulacao.getAltura() == 8);
    assert(simulacao.getTurno() == 0);

    std::cout << "[OK] Construtor\n";


    // LIMITES DO MAPA

    assert(simulacao.posicaoValida(Vetor(0, 0)));
    assert(simulacao.posicaoValida(Vetor(9, 7)));

    assert(!simulacao.posicaoValida(Vetor(-1, 0)));
    assert(!simulacao.posicaoValida(Vetor(10, 0)));
    assert(!simulacao.posicaoValida(Vetor(0, 8)));

    std::cout << "[OK] Limites do mapa\n";


    // INSERCAO DE INDIVIDUOS

    assert(simulacao.adicionarVegetal(
        Vetor(2, 2)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::COELHO,
        Vetor(3, 4)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::RAPOSA,
        Vetor(5, 5)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::AGUIA,
        Vetor(8, 1)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::COBRA,
        Vetor(7, 6)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::GALINHA,
        Vetor(1, 5)
    ));

    assert(
        simulacao.getQuantidadeSeresVivos() == 6
    );

    std::cout << "[OK] Insercao de individuos\n";


    // COLISOES

    assert(!simulacao.adicionarVegetal(
        Vetor(2, 2)
    ));

    assert(!simulacao.adicionarAnimal(
        Especie::RAPOSA,
        Vetor(3, 4)
    ));

    assert(!simulacao.adicionarVegetal(
        Vetor(-1, 5)
    ));

    std::cout << "[OK] Controle de colisoes\n";


    // POSICOES LIVRES

    assert(simulacao.posicaoLivre(Vetor(0, 0)));

    assert(!simulacao.posicaoLivre(Vetor(2, 2)));

    assert(!simulacao.posicaoLivre(Vetor(-1, 0)));

    std::cout << "[OK] Posicoes livres\n";


    // BUSCA

    SerVivo* ser = simulacao.buscarSerVivo(
        Vetor(5, 5)
    );

    assert(ser != nullptr);

    assert(ser->getEspecie() == Especie::RAPOSA);

    assert(
        simulacao.buscarSerVivo(Vetor(0, 0))
        == nullptr
    );

    std::cout << "[OK] Busca de individuos\n";


    // ORDENACAO DA LISTA

    int anterior = -1;

    for (const auto& individuo :
         simulacao.getSeresVivos()) {

        int atual = static_cast<int>(
            individuo->getEspecie()
        );

        assert(atual >= anterior);

        anterior = atual;

    }

    std::cout << "[OK] Ordenacao da lista\n";


    // CONTAGEM

    assert(
        simulacao.getQuantidadeEspecie(
            Especie::RAPOSA
        ) == 1
    );

    assert(
        simulacao.getQuantidadeEspecie(
            Especie::PLANTA
        ) == 1
    );

    std::cout << "[OK] Contagem por especie\n";


    // RENDERIZACAO

    std::cout << "\nMapa inicial:\n\n";

    std::cout << simulacao.renderizarMapa();

    std::cout << "\n";


    // MORTE E REMOCAO

    ser->morrer();

    assert(simulacao.posicaoLivre(Vetor(5, 5)));

    simulacao.removerMortos();

    assert(
        simulacao.getQuantidadeSeresVivos() == 5
    );

    assert(simulacao.getSeresVivos().size() == 5);

    std::cout << "[OK] Remocao de mortos\n";


    // LIMPEZA

    simulacao.limpar();

    assert(
        simulacao.getQuantidadeSeresVivos() == 0
    );

    assert(simulacao.getSeresVivos().empty());

    std::cout << "[OK] Limpeza da simulacao\n";


    std::cout << "\nTodos os testes passaram!\n";

    return 0;

}