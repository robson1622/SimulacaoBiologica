#include <iostream>
#include <cassert>

#include "Simulacao/GerenciadorSimulacao.hpp"

using namespace Simulacao;

int main() {

    GerenciadorSimulacao simulacao(12, 10);

    // INSERCAO

    assert(simulacao.adicionarAnimal(
        Especie::RAPOSA, Vetor(4, 4)));

    assert(simulacao.adicionarAnimal(
        Especie::COELHO, Vetor(7, 4)));

    assert(simulacao.adicionarAnimal(
        Especie::COELHO, Vetor(9, 4)));

    assert(simulacao.adicionarAnimal(
        Especie::RAPOSA, Vetor(4, 7)));

    assert(simulacao.adicionarVegetal(
        Vetor(4, 3)));

    Animal* raposa = dynamic_cast<Animal*>(
        simulacao.buscarSerVivo(Vetor(4, 4))
    );

    Animal* coelho = dynamic_cast<Animal*>(
        simulacao.buscarSerVivo(Vetor(7, 4))
    );

    assert(raposa != nullptr);
    assert(coelho != nullptr);

    std::cout << "[OK] Insercao\n";


    // POSICOES ADJACENTES

    assert(simulacao.buscarPosicoesLivres(
        Vetor(4, 4)).size() == 7);

    assert(simulacao.buscarPosicoesLivres(
        Vetor(0, 0)).size() == 3);

    std::cout << "[OK] Posicoes adjacentes\n";


    // PERCEPCAO

    assert(simulacao.buscarSeresVisiveis(
        *raposa).size() == 4);

    std::cout << "[OK] Percepcao do ambiente\n";


    // BUSCA DE PRESA

    assert(simulacao.buscarPresaMaisProxima(
        *raposa) == coelho);

    std::cout << "[OK] Busca de presa\n";


    // BUSCA DE PREDADOR

    assert(simulacao.buscarPredadorMaisProximo(
        *coelho) == raposa);

    std::cout << "[OK] Busca de predador\n";


    // BUSCA DE PARCEIRO

    Animal* parceiro =
        simulacao.buscarParceiroMaisProximo(*raposa);

    assert(parceiro != nullptr);
    assert(parceiro->getPosicao() == Vetor(4, 7));

    std::cout << "[OK] Busca de parceiro\n";


    // COLISAO ENTRE ANIMAIS (plantas podem compartilhar a celula).

    assert(simulacao.adicionarAnimal(Especie::AGUIA, Vetor(4, 3)));
    auto* aguia = simulacao.buscarAnimal(Vetor(4, 3));
    assert(aguia != nullptr);
    assert(!simulacao.moverAnimal(*raposa, Vetor(0, -1)));
    assert(raposa->getPosicao() == Vetor(4, 4));
    assert(raposa->getEnergia() == 100);
    assert(simulacao.buscarVegetal(Vetor(4, 3)) != nullptr);
    assert(simulacao.removerSerVivo(*aguia));
    assert(simulacao.buscarSerVivo(Vetor(4, 3)) == simulacao.buscarVegetal(Vetor(4, 3)));

    std::cout << "[OK] Colisao entre animais e sobreposicao vegetal\n";


    // MAPA INICIAL

    std::cout << "\nMapa inicial:\n\n";
    std::cout << simulacao.renderizarMapa();


    // PERSEGUICAO

    assert(simulacao.moverEmDirecao(
        *raposa, coelho->getPosicao()));

    assert(raposa->getPosicao() == Vetor(5, 4));
    assert(raposa->getEnergia() == 99);

    std::cout << "\n[OK] Perseguicao\n";


    // FUGA

    assert(simulacao.moverParaLonge(
        *coelho, raposa->getPosicao()));

    Vetor posicaoCoelho = coelho->getPosicao();

    assert(
        posicaoCoelho == Vetor(8, 3)
        || posicaoCoelho == Vetor(8, 5)
    );

    assert(coelho->getEnergia() == 99);

    std::cout << "[OK] Fuga\n";


    // MOVIMENTO ALEATORIO

    Vetor anterior = raposa->getPosicao();

    assert(simulacao.moverAleatoriamente(*raposa));

    assert(raposa->getPosicao() != anterior);
    assert(raposa->getEnergia() == 98);

    std::cout << "[OK] Movimento aleatorio\n";


    // LIMITE DE VELOCIDADE

    assert(simulacao.moverAleatoriamente(*raposa));

    assert(raposa->getMovimentosRestantes() == 0);

    assert(!simulacao.moverAleatoriamente(*raposa));

    std::cout << "[OK] Limite de velocidade\n";


    // LIMITES DO MAPA

    assert(simulacao.adicionarAnimal(
        Especie::GALINHA, Vetor(0, 0)));

    Animal* galinha = dynamic_cast<Animal*>(
        simulacao.buscarSerVivo(Vetor(0, 0))
    );

    assert(galinha != nullptr);

    assert(!simulacao.moverAnimal(
        *galinha, Vetor(-1, 0)));

    assert(!simulacao.moverAnimal(
        *galinha, Vetor(0, -1)));

    assert(galinha->getPosicao() == Vetor(0, 0));

    std::cout << "[OK] Limites de movimentacao\n";


    // ANIMAL EXTERNO A SIMULACAO

    Animal externo(
        Vetor(10, 8),
        Especie::RAPOSA
    );

    assert(!simulacao.moverAnimal(
        externo, Vetor(1, 0)));

    std::cout << "[OK] Controle de animais externos\n";


    // MAPA FINAL

    std::cout << "\nMapa final:\n\n";
    std::cout << simulacao.renderizarMapa();

    std::cout << "\nTodos os testes passaram!\n";

    return 0;
}