#include <iostream>
#include <cassert>
#include <memory>
#include <set>
#include <utility>
#include <iterator>
#include <cmath>
#include <type_traits>
#include <algorithm>

#include "Simulacao/Vetor.hpp"
#include "Simulacao/SerVivo.hpp"
#include "Simulacao/Animal.hpp"
#include "Simulacao/Vegetal.hpp"
#include "Simulacao/GerenciadorSimulacao.hpp"

using namespace Simulacao;


// ==================================================
// TESTE 01 - VETOR
// ==================================================

void testarVetor() {

    Vetor a(2, 3);
    Vetor b(1, 2);

    assert(a.getX() == 2);
    assert(a.getY() == 3);

    assert(a + b == Vetor(3, 5));
    assert(a - b == Vetor(1, 1));

    assert(a == Vetor(2, 3));
    assert(a != b);

    a.setX(5);
    a.setY(6);

    assert(a == Vetor(5, 6));

    std::cout << "[OK] Vetor\n";
}


// ==================================================
// TESTE 02 - ENERGIA
// ==================================================

void testarEnergia() {

    Animal animal(
        Vetor(0, 0),
        Especie::COELHO,
        50
    );

    assert(animal.getEnergia() == 50);

    animal.ganharEnergia(20);

    assert(animal.getEnergia() == 70);

    animal.ganharEnergia(100);

    assert(animal.getEnergia() == 100);

    assert(animal.perderEnergia(30));
    assert(animal.getEnergia() == 70);

    assert(animal.perderEnergia(0));
    assert(animal.getEnergia() == 70);

    assert(!animal.perderEnergia(100));
    assert(animal.getEnergia() == 0);

    std::cout << "[OK] Controle de energia\n";
}


// ==================================================
// TESTE 03 - ANIMAIS
// ==================================================

void testarAnimal() {

    Animal raposa(
        Vetor(2, 2),
        Especie::RAPOSA,
        100
    );

    assert(raposa.getEspecie() == Especie::RAPOSA);
    assert(raposa.getVelocidadeMaxima() == 3);
    assert(raposa.getRaioVisao() == 6);

    assert(raposa.ehPresa(Especie::COELHO));
    assert(raposa.ehPresa(Especie::GALINHA));

    assert(!raposa.ehPresa(Especie::PLANTA));
    assert(!raposa.ehPresa(Especie::RAPOSA));

    assert(!raposa.estaComFome());

    assert(raposa.atualizar());

    assert(raposa.getEnergia() == 98);

    assert(raposa.movimentar(Vetor(1, 0)));

    assert(raposa.getPosicao() == Vetor(3, 2));
    assert(raposa.getEnergia() == 97);

    assert(raposa.getMovimentosRestantes() == 2);

    std::cout << "[OK] Animal\n";
}


// ==================================================
// TESTE 04 - VEGETAL
// ==================================================

void testarVegetal() {

    Vegetal planta(Vetor(2, 2), 20);

    assert(planta.getEspecie() == Especie::PLANTA);
    assert(planta.getEnergia() == 20);

    int energiaEsperada = std::min(
        planta.getEnergia() + planta.getEnergiaPorTurno(),
        planta.getEnergiaMaxima()
    );

    assert(planta.atualizar());

    assert(planta.getEnergia() == energiaEsperada);

    planta.setEnergia(
        planta.getEnergiaMinimaReproducao()
    );

    assert(planta.podeReproduzir());

    int energiaAnterior = planta.getEnergia();
    int custoSemente = planta.getEnergiaPorSemente();

    auto semente = planta.gerarSemente(Vetor(2, 3));

    assert(semente != nullptr);

    assert(semente->getEnergia() == custoSemente);

    assert(planta.getEnergia() ==
           energiaAnterior - custoSemente);

    std::cout << "[OK] Vegetal\n";
}


// ==================================================
// TESTE 05 - CONSTRUTOR DO GERENCIADOR
// ==================================================

void testarGerenciador() {

    GerenciadorSimulacao simulacao(10, 8);

    assert(simulacao.getLargura() == 10);
    assert(simulacao.getAltura() == 8);

    assert(simulacao.getTurno() == 0);

    assert(simulacao.getQuantidadeSeresVivos() == 0);
    assert(simulacao.getSeresVivos().empty());

    std::cout << "[OK] Gerenciador\n";
}


// ==================================================
// TESTE 06 - LIMITES DO MAPA
// ==================================================

void testarLimites() {

    GerenciadorSimulacao simulacao(10, 10);

    assert(simulacao.posicaoValida(Vetor(0, 0)));
    assert(simulacao.posicaoValida(Vetor(9, 9)));

    assert(!simulacao.posicaoValida(Vetor(-1, 0)));
    assert(!simulacao.posicaoValida(Vetor(0, -1)));
    assert(!simulacao.posicaoValida(Vetor(10, 0)));
    assert(!simulacao.posicaoValida(Vetor(0, 10)));

    assert(simulacao.posicaoLivre(Vetor(5, 5)));

    assert(!simulacao.posicaoLivre(Vetor(-1, 0)));

    std::cout << "[OK] Limites do mapa\n";
}


// ==================================================
// TESTE 07 - INSERCAO DE INDIVIDUOS
// ==================================================

void testarInsercao() {

    GerenciadorSimulacao simulacao(10, 10);

    assert(simulacao.adicionarAnimal(
        Especie::RAPOSA,
        Vetor(1, 1)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::COELHO,
        Vetor(2, 2)
    ));

    assert(simulacao.adicionarVegetal(
        Vetor(3, 3)
    ));

    // Posicao ocupada

    assert(!simulacao.adicionarAnimal(
        Especie::AGUIA,
        Vetor(1, 1)
    ));

    // Posicao invalida

    assert(!simulacao.adicionarVegetal(
        Vetor(-1, 0)
    ));

    // Especie incompativel

    assert(!simulacao.adicionarAnimal(
        Especie::PLANTA,
        Vetor(4, 4)
    ));

    // Energia invalida

    assert(!simulacao.adicionarAnimal(
        Especie::COELHO,
        Vetor(5, 5),
        0
    ));

    assert(simulacao.getQuantidadeSeresVivos() == 3);

    std::cout << "[OK] Insercao de individuos\n";
}


// ==================================================
// TESTE 08 - CONTAGEM
// ==================================================

void testarContagem() {

    GerenciadorSimulacao simulacao(10, 10);

    assert(simulacao.adicionarAnimal(
        Especie::COELHO, Vetor(1, 1)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::COELHO, Vetor(2, 2)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::RAPOSA, Vetor(3, 3)
    ));

    assert(simulacao.adicionarVegetal(
        Vetor(4, 4)
    ));

    assert(simulacao.getQuantidadeSeresVivos() == 4);

    assert(simulacao.getQuantidadeEspecie(
        Especie::COELHO
    ) == 2);

    assert(simulacao.getQuantidadeEspecie(
        Especie::RAPOSA
    ) == 1);

    assert(simulacao.getQuantidadeEspecie(
        Especie::PLANTA
    ) == 1);

    assert(simulacao.getQuantidadeEspecie(
        Especie::AGUIA
    ) == 0);

    std::cout << "[OK] Contagem de individuos\n";
}


// ==================================================
// TESTE 09 - BUSCA
// ==================================================

void testarBusca() {

    GerenciadorSimulacao simulacao(10, 10);

    assert(simulacao.adicionarAnimal(
        Especie::RAPOSA,
        Vetor(2, 3)
    ));

    SerVivo* ser = simulacao.buscarSerVivo(
        Vetor(2, 3)
    );

    assert(ser != nullptr);
    assert(ser->getEspecie() == Especie::RAPOSA);

    assert(simulacao.buscarSerVivo(
        Vetor(0, 0)
    ) == nullptr);

    // Testar a sobrecarga constante

    const GerenciadorSimulacao& consulta = simulacao;

    const SerVivo* serConstante =
        consulta.buscarSerVivo(Vetor(2, 3));

    assert(serConstante == ser);

    static_assert(
        std::is_same_v<
            decltype(consulta.buscarSerVivo(Vetor(2, 3))),
            const SerVivo*
        >
    );

    std::cout << "[OK] Busca de individuos\n";
}


// ==================================================
// TESTE 10 - ORDENACAO DA LISTA
// ==================================================

void testarOrdenacao() {

    GerenciadorSimulacao simulacao(10, 10);

    // Insercao propositalmente desordenada

    assert(simulacao.adicionarVegetal(Vetor(0, 0)));

    assert(simulacao.adicionarAnimal(
        Especie::COELHO, Vetor(1, 0)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::RAPOSA, Vetor(2, 0)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::GALINHA, Vetor(3, 0)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::AGUIA, Vetor(4, 0)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::COBRA, Vetor(5, 0)
    ));

    int anterior = -1;

    for (const auto& ser : simulacao.getSeresVivos()) {

        int atual = static_cast<int>(
            ser->getEspecie()
        );

        assert(atual >= anterior);

        anterior = atual;
    }

    std::cout << "[OK] Ordenacao da lista\n";
}


// ==================================================
// TESTE 11 - INSERCAO APOS PROGENITOR
// ==================================================

void testarInsercaoProgenitor() {

    GerenciadorSimulacao simulacao(10, 10);

    assert(simulacao.adicionarAnimal(
        Especie::COELHO, Vetor(1, 1)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::COELHO, Vetor(2, 2)
    ));

    SerVivo* progenitor = simulacao.buscarSerVivo(
        Vetor(1, 1)
    );

    assert(progenitor != nullptr);

    auto filhote = std::make_unique<Animal>(
        Vetor(3, 3),
        Especie::COELHO,
        80
    );

    assert(simulacao.adicionarSerVivo(
        std::move(filhote),
        *progenitor
    ));

    assert(filhote == nullptr);

    const auto& lista = simulacao.getSeresVivos();

    auto it = lista.begin();

    assert(it->get() == progenitor);

    ++it;

    assert((*it)->getPosicao() == Vetor(3, 3));

    ++it;

    assert((*it)->getPosicao() == Vetor(2, 2));

    assert(lista.size() == 3);

    std::cout << "[OK] Insercao apos progenitor\n";
}


// ==================================================
// TESTE 12 - REMOCAO IMEDIATA
// ==================================================

void testarRemocao() {

    GerenciadorSimulacao simulacao(10, 10);

    assert(simulacao.adicionarAnimal(
        Especie::COELHO, Vetor(2, 2)
    ));

    assert(simulacao.adicionarVegetal(
        Vetor(3, 3)
    ));

    SerVivo* animal = simulacao.buscarSerVivo(
        Vetor(2, 2)
    );

    assert(animal != nullptr);

    assert(simulacao.removerSerVivo(*animal));

    // O objeto foi destruido.
    // Nao podemos mais acessar o ponteiro.

    animal = nullptr;

    assert(simulacao.getQuantidadeSeresVivos() == 1);

    assert(simulacao.posicaoLivre(Vetor(2, 2)));

    assert(simulacao.buscarSerVivo(
        Vetor(2, 2)
    ) == nullptr);

    SerVivo* planta = simulacao.buscarSerVivo(
        Vetor(3, 3)
    );

    assert(planta != nullptr);

    assert(simulacao.removerSerVivo(*planta));

    planta = nullptr;

    assert(simulacao.getSeresVivos().empty());

    // Tentar remover um individuo externo a lista

    Animal externo(
        Vetor(0, 0),
        Especie::COELHO
    );

    assert(!simulacao.removerSerVivo(externo));

    std::cout << "[OK] Remocao imediata\n";
}


// ==================================================
// TESTE 13 - MOVIMENTACAO
// ==================================================

void testarMovimentacao() {

    GerenciadorSimulacao simulacao(10, 10);

    assert(simulacao.adicionarAnimal(
        Especie::COELHO, Vetor(0, 0)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::COELHO, Vetor(1, 1)
    ));

    auto* animal = dynamic_cast<Animal*>(
        simulacao.buscarSerVivo(Vetor(0, 0))
    );

    assert(animal != nullptr);

    // Movimento para fora do mapa

    assert(!simulacao.moverAnimal(
        *animal, Vetor(-1, 0)
    ));

    // Movimento para uma celula ocupada

    assert(!simulacao.moverAnimal(
        *animal, Vetor(1, 1)
    ));

    // Movimento valido

    assert(simulacao.moverAnimal(
        *animal, Vetor(1, 0)
    ));

    assert(animal->getPosicao() == Vetor(1, 0));

    assert(simulacao.posicaoLivre(Vetor(0, 0)));

    assert(!simulacao.posicaoLivre(Vetor(1, 0)));

    std::cout << "[OK] Movimentacao\n";
}


// ==================================================
// TESTE 14 - CAMPO DE VISAO
// ==================================================

void testarVisao() {

    Animal animal(
        Vetor(5, 5),
        Especie::RAPOSA
    );

    animal.setRaioVisao(3);

    assert(animal.estaNoCampoDeVisao(
        Vetor(8, 5)
    ));

    assert(animal.estaNoCampoDeVisao(
        Vetor(7, 7)
    ));

    assert(!animal.estaNoCampoDeVisao(
        Vetor(9, 5)
    ));

    // Distancia diagonal superior ao raio

    assert(!animal.estaNoCampoDeVisao(
        Vetor(8, 8)
    ));

    std::cout << "[OK] Campo de visao circular\n";
}


// ==================================================
// TESTE 15 - FOME
// ==================================================

void testarFome() {

    Animal animal(
        Vetor(0, 0),
        Especie::RAPOSA,
        100
    );

    // Energia alta: nao deve cacar

    assert(!animal.estaComFome());
    assert(!animal.podeCacar());

    // Energia intermediaria: mantem o estado

    animal.setEnergia(82);

    assert(animal.atualizar());
    assert(!animal.estaComFome());
    assert(!animal.podeCacar());

    // Energia baixa: deve cacar

    animal.setEnergia(62);

    assert(animal.atualizar());
    assert(animal.getEnergia() == 60);
    assert(animal.estaComFome());
    assert(animal.podeCacar());

    // Continua com fome ate atingir 90

    animal.setEnergia(82);

    assert(animal.atualizar());
    assert(animal.estaComFome());
    assert(animal.podeCacar());

    // Energia suficiente: para de cacar

    animal.setEnergia(92);

    assert(animal.atualizar());
    assert(animal.getEnergia() == 90);
    assert(!animal.estaComFome());
    assert(!animal.podeCacar());

    // Animal com fome, mas imobilizado

    animal.setEnergia(50);

    assert(animal.atualizar());
    assert(animal.podeCacar());

    animal.imobilizar();

    assert(animal.estaComFome());
    assert(!animal.podeCacar());

    std::cout << "[OK] Controle de fome e caca\n";
}


// ==================================================
// TESTE 16 - CAPTURA DE PRESA
// ==================================================

void testarCaptura() {

    GerenciadorSimulacao simulacao(10, 10);

    assert(simulacao.adicionarAnimal(
        Especie::RAPOSA, Vetor(1, 1), 50
    ));

    assert(simulacao.adicionarAnimal(
        Especie::COELHO, Vetor(2, 1)
    ));

    auto* predador = dynamic_cast<Animal*>(
        simulacao.buscarSerVivo(Vetor(1, 1))
    );

    auto* presa = dynamic_cast<Animal*>(
        simulacao.buscarSerVivo(Vetor(2, 1))
    );

    assert(predador != nullptr);
    assert(presa != nullptr);

    presa->setVelocidadeMaxima(0);

    std::cout << std::boolalpha;

    std::cout << "\n--- DIAGNOSTICO DE CAPTURA ---\n";

    std::cout << "Energia do predador: "
              << predador->getEnergia() << '\n';

    std::cout << "Predador com fome: "
              << predador->estaComFome() << '\n';

    std::cout << "Pode cacar: "
              << predador->podeCacar() << '\n';

    std::cout << "Pode movimentar: "
              << predador->podeMovimentar() << '\n';

    std::cout << "Movimentos restantes: "
              << predador->getMovimentosRestantes() << '\n';

    std::cout << "Predador imobilizado: "
              << predador->estaImobilizado() << '\n';

    std::cout << "Reconhece como presa: "
              << predador->ehPresa(presa->getEspecie())
              << '\n';

    std::cout << "Presa ao alcance: "
              << predador->estaAoAlcance(presa->getPosicao())
              << '\n';

    std::cout << "Predador pertence a lista: "
              << (simulacao.buscarSerVivo(
                  predador->getPosicao()) == predador)
              << '\n';

    std::cout << "Presa pertence a lista: "
              << (simulacao.buscarSerVivo(
                  presa->getPosicao()) == presa)
              << '\n';

    std::cout << "Velocidade do predador: "
              << predador->getVelocidadeMaxima() << '\n';

    std::cout << "Velocidade da presa: "
              << presa->getVelocidadeMaxima() << '\n';

    std::cout << "Probabilidade de fuga: "
              << simulacao.calcularProbabilidadeFuga(
                  *presa, *predador)
              << '\n';

    bool resultado = simulacao.tentarCaptura(
        *predador, *presa
    );

    // Nao acessar mais o ponteiro da presa,
    // pois ela pode ter sido destruida.

    presa = nullptr;

    std::cout << "\n--- RESULTADO DA CAPTURA ---\n";

    std::cout << "Retorno da captura: "
              << resultado << '\n';

    std::cout << "Quantidade de seres vivos: "
              << simulacao.getQuantidadeSeresVivos()
              << '\n';

    std::cout << "Energia final do predador: "
              << predador->getEnergia() << '\n';

    std::cout << "Posicao final do predador: ("
              << predador->getPosicao().getX() << ", "
              << predador->getPosicao().getY() << ")\n";

    std::cout << "Predador imobilizado: "
              << predador->estaImobilizado() << '\n';

    std::cout << "Eventos registrados:\n";

    for (const auto& evento : simulacao.getEventos()) {

        std::cout << evento << '\n';
    }

    assert(resultado);

    assert(simulacao.getQuantidadeSeresVivos() == 1);

    assert(simulacao.getQuantidadeEspecie(
        Especie::COELHO
    ) == 0);

    assert(predador->getPosicao() == Vetor(2, 1));

    assert(predador->getEnergia() == 99);

    assert(simulacao.posicaoLivre(Vetor(1, 1)));

    std::cout << "[OK] Captura e remocao da presa\n";
}


// ==================================================
// TESTE 17 - FUGA E PENALIDADE
// ==================================================

void testarFuga() {

    GerenciadorSimulacao simulacao(5, 5);

    simulacao.definirSemente(42);

    int fugas = 0;

    constexpr int REPETICOES = 1000;

    for (int i = 0; i < REPETICOES; ++i) {

        simulacao.limpar();

        assert(simulacao.adicionarAnimal(
            Especie::RAPOSA, Vetor(1, 1), 50
        ));

        assert(simulacao.adicionarAnimal(
            Especie::COELHO, Vetor(2, 1)
        ));

        auto* predador = dynamic_cast<Animal*>(
            simulacao.buscarSerVivo(Vetor(1, 1))
        );

        auto* presa = dynamic_cast<Animal*>(
            simulacao.buscarSerVivo(Vetor(2, 1))
        );

        assert(predador != nullptr);
        assert(presa != nullptr);

        double probabilidade =
            simulacao.calcularProbabilidadeFuga(
                *presa, *predador
            );

        assert(std::abs(probabilidade - 0.5) < 0.0001);

        if (!simulacao.tentarCaptura(*predador, *presa)) {

            ++fugas;

            assert(simulacao.getQuantidadeSeresVivos() == 2);

            assert(predador->estaImobilizado());

            assert(predador->getTurnosImobilizado() == 2);

            assert(predador->getPosicao() == Vetor(1, 1));

            assert(presa->getPosicao() == Vetor(2, 1));

            assert(predador->atualizar());
            assert(!predador->podeMovimentar());

            assert(predador->atualizar());
            assert(!predador->podeMovimentar());

            assert(predador->atualizar());
            assert(predador->podeMovimentar());

        } else {

            presa = nullptr;

            assert(simulacao.getQuantidadeSeresVivos() == 1);

            assert(predador->getPosicao() == Vetor(2, 1));
        }
    }

    assert(fugas >= 400);
    assert(fugas <= 600);

    std::cout << "[OK] Fuga e penalidade: "
              << fugas << "/" << REPETICOES << '\n';
}


// ==================================================
// TESTE 18 - CONSUMO VEGETAL
// ==================================================

void testarConsumoVegetal() {

    GerenciadorSimulacao simulacao(10, 10);

    assert(simulacao.adicionarAnimal(
        Especie::GALINHA, Vetor(1, 1), 50
    ));

    assert(simulacao.adicionarVegetal(
        Vetor(2, 1)
    ));

    auto* animal = dynamic_cast<Animal*>(
        simulacao.buscarSerVivo(Vetor(1, 1))
    );

    assert(animal != nullptr);

    assert(simulacao.cacar(*animal));

    assert(simulacao.getQuantidadeEspecie(
        Especie::PLANTA
    ) == 0);

    assert(animal->getPosicao() == Vetor(2, 1));

    assert(animal->getEnergia() == 74);

    std::cout << "[OK] Consumo vegetal\n";
}


// ==================================================
// TESTE 19 - REPRODUCAO ANIMAL
// ==================================================

void testarReproducaoAnimal() {

    GerenciadorSimulacao simulacao(10, 10);

    simulacao.definirSemente(42);

    assert(simulacao.adicionarAnimal(
        Especie::COELHO, Vetor(2, 2)
    ));

    assert(simulacao.adicionarAnimal(
        Especie::COELHO, Vetor(3, 2)
    ));

    auto* pai = dynamic_cast<Animal*>(
        simulacao.buscarSerVivo(Vetor(2, 2))
    );

    auto* mae = dynamic_cast<Animal*>(
        simulacao.buscarSerVivo(Vetor(3, 2))
    );

    assert(pai != nullptr);
    assert(mae != nullptr);

    // Garante a reproducao

    pai->setTaxaReproducao(1.0);
    mae->setTaxaReproducao(1.0);

    simulacao.executarTurno();

    assert(simulacao.getQuantidadeEspecie(
        Especie::COELHO
    ) == 3);

    assert(pai->getEnergia() == 58);
    assert(mae->getEnergia() == 58);

    const auto& lista = simulacao.getSeresVivos();

    auto it = lista.begin();

    assert(it->get() == pai);

    ++it;

    // O filhote deve estar imediatamente apos o pai

    assert(it->get() != pai);
    assert(it->get() != mae);

    // Nao deve ter consumido energia neste turno

    assert((*it)->getEnergia() == 80);

    ++it;

    assert(it->get() == mae);

    std::cout << "[OK] Reproducao animal\n";
}


// ==================================================
// TESTE 20 - REPRODUCAO VEGETAL
// ==================================================

void testarReproducaoVegetal() {

    GerenciadorSimulacao simulacao(10, 10);

    assert(simulacao.adicionarVegetal(
        Vetor(5, 5), 80
    ));

    auto* planta = dynamic_cast<Vegetal*>(
        simulacao.buscarSerVivo(Vetor(5, 5))
    );

    assert(planta != nullptr);

    planta->setTaxaReproducao(1.0);

    int energiaAposFotossintese = std::min(
        planta->getEnergia() +
        planta->getEnergiaPorTurno(),
        planta->getEnergiaMaxima()
    );

    int custoSemente = planta->getEnergiaPorSemente();

    int quantidadeEsperada = std::min(
        planta->getQuantidadeMaximaSementes(),
        (energiaAposFotossintese - 1) / custoSemente
    );

    simulacao.executarTurno();

    assert(
        simulacao.getQuantidadeEspecie(Especie::PLANTA)
        == static_cast<std::size_t>(1 + quantidadeEsperada)
    );

    assert(
        planta->getEnergia() ==
        energiaAposFotossintese -
        quantidadeEsperada * custoSemente
    );

    for (const auto& ser : simulacao.getSeresVivos()) {

        if (ser.get() != planta) {

            assert(ser->getEnergia() == custoSemente);
        }
    }

    std::cout << "[OK] Reproducao vegetal\n";
}


// ==================================================
// TESTE 21 - MORTE POR FALTA DE ENERGIA
// ==================================================

void testarMortePorFome() {

    GerenciadorSimulacao simulacao(10, 10);

    assert(simulacao.adicionarAnimal(
        Especie::COELHO, Vetor(2, 2), 2
    ));

    assert(simulacao.adicionarAnimal(
        Especie::RAPOSA, Vetor(3, 3), 1
    ));

    assert(simulacao.getQuantidadeSeresVivos() == 2);

    simulacao.executarTurno();

    assert(simulacao.getQuantidadeSeresVivos() == 0);

    assert(simulacao.getSeresVivos().empty());

    assert(simulacao.posicaoLivre(Vetor(2, 2)));
    assert(simulacao.posicaoLivre(Vetor(3, 3)));

    assert(simulacao.todosAnimaisMortos());

    std::cout << "[OK] Morte por falta de energia\n";
}


// ==================================================
// TESTE 22 - INTEGRACAO COMPLETA
// ==================================================

void testarIntegracao() {

    GerenciadorSimulacao simulacao(20, 20);

    simulacao.definirSemente(123);

    for (Especie especie : {

        Especie::RAPOSA,
        Especie::AGUIA,
        Especie::COBRA,
        Especie::GALINHA,
        Especie::COELHO

    }) {

        assert(simulacao.gerarPopulacaoAleatoria(
            especie, 8
        ) == 8);
    }

    assert(simulacao.gerarPopulacaoAleatoria(
        Especie::PLANTA, 100
    ) == 100);

    assert(simulacao.getQuantidadeSeresVivos() == 140);

    assert(!simulacao.cadeiaAlimentarQuebrada());

    constexpr int TURNOS = 100;

    for (int i = 0; i < TURNOS; ++i) {

        simulacao.executarTurno();

        std::set<std::pair<int, int>> posicoesAnimais;
        std::set<std::pair<int, int>> posicoesPlantas;

        for (const auto& ser : simulacao.getSeresVivos()) {

            assert(ser != nullptr);

            Vetor posicao = ser->getPosicao();

            // Nenhum individuo fora do mapa

            assert(simulacao.posicaoValida(posicao));

            // Nenhum individuo morto na lista

            assert(ser->getEnergia() > 0);

            // Energia dentro dos limites

            assert(
                ser->getEnergia() <=
                ser->getEnergiaMaxima()
            );

            // No maximo um animal e uma planta por celula.
            auto& camada = ser->getEspecie() == Simulacao::Especie::PLANTA
                ? posicoesPlantas : posicoesAnimais;
            assert(camada.emplace(posicao.getX(), posicao.getY()).second);
        }

        assert(simulacao.getQuantidadeSeresVivos() ==
            posicoesAnimais.size() + posicoesPlantas.size());
    }

    assert(simulacao.getTurno() == TURNOS);

    assert(!simulacao.motivoEncerramento(
        TURNOS, false, false
    ).empty());

    assert(!simulacao.getEventos().empty());

    std::cout << "[OK] Integracao de "
              << TURNOS << " turnos\n";

    std::cout << "     Populacao final: "
              << simulacao.getQuantidadeSeresVivos()
              << '\n';

    simulacao.limpar();

    assert(simulacao.getSeresVivos().empty());
    assert(simulacao.getTurno() == 0);
    assert(simulacao.todosAnimaisMortos());
}



// ==================================================
// MAIN
// ==================================================

int main() {

    std::cout << std::unitbuf;

    std::cout << "====================================\n";
    std::cout << " TESTES DA SIMULACAO BIOLOGICA\n";
    std::cout << "====================================\n\n";

    testarVetor();
    testarEnergia();
    testarAnimal();
    testarVegetal();

    testarGerenciador();
    testarLimites();
    testarInsercao();
    testarContagem();
    testarBusca();
    testarOrdenacao();
    testarInsercaoProgenitor();
    testarRemocao();

    testarMovimentacao();
    testarVisao();
    testarFome();
    testarCaptura();
    testarFuga();
    testarConsumoVegetal();
    testarReproducaoAnimal();
    testarReproducaoVegetal();
    testarMortePorFome();
    testarIntegracao();

    std::cout << "\n====================================\n";
    std::cout << " TODOS OS 22 TESTES PASSARAM!\n";
    std::cout << "====================================\n";

    return 0;
}