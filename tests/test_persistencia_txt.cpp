#include <iostream>
#include <cassert>
#include <filesystem>
#include "Persistencia/TXT/VegetalDaoTxt.hpp"
#include <fstream>
#include <stdexcept>

#include "Persistencia/TXT/AnimalDaoTxt.hpp"

using namespace Simulacao;
using namespace Persistencia;

int main() {

    std::cout << std::unitbuf;

    const std::string caminho =
        "data/teste_animais.txt";

    std::filesystem::remove(caminho);

    AnimalDaoTxt dao(caminho);

    // Teste 1: arquivo inicialmente vazio

    assert(dao.readList().empty());

    std::cout << "[OK] Arquivo vazio\n";

    // Teste 2: salvar animais

    Animal raposa(
        Vetor(2, 3),
        Especie::RAPOSA,
        85
    );

    Animal coelho(
        Vetor(4, 5),
        Especie::COELHO,
        60
    );

    assert(dao.save(raposa));
    assert(dao.save(coelho));

    std::cout << "[OK] Salvamento\n";

    // Teste 3: recuperar um animal

    auto animal = dao.read(1);

    assert(animal != nullptr);
    assert(animal->getEspecie() == Especie::RAPOSA);
    assert(animal->getEnergia() == 85);
    assert(animal->getPosicao() == Vetor(2, 3));

    assert(animal->getVelocidadeMaxima() ==
           raposa.getVelocidadeMaxima());

    assert(animal->getRaioVisao() ==
           raposa.getRaioVisao());

    assert(animal->getAlcanceAtaque() ==
           raposa.getAlcanceAtaque());

    assert(animal->getTaxaReproducao() ==
           raposa.getTaxaReproducao());

    std::cout << "[OK] Leitura individual\n";

    // Teste 4: recuperar todos

    auto animais = dao.readList();

    assert(animais.size() == 2);

    std::cout << "[OK] Leitura da lista\n";

    // Teste 5: atualizar

    raposa.setEnergia(45);
    raposa.setPosicao(Vetor(7, 8));

    assert(dao.update(1, raposa));

    animal = dao.read(1);

    assert(animal != nullptr);
    assert(animal->getEnergia() == 45);
    assert(animal->getPosicao() == Vetor(7, 8));

    std::cout << "[OK] Atualizacao\n";

    // Teste 6: remover

    assert(dao.remove(1));
    assert(dao.read(1) == nullptr);
    assert(dao.readList().size() == 1);

    std::cout << "[OK] Remocao\n";

    // Teste 7: identificadores inexistentes

    assert(dao.read(999) == nullptr);
    assert(!dao.remove(999));
    assert(!dao.update(999, raposa));

    std::cout << "[OK] IDs inexistentes\n";

    // Teste 8: persistencia entre instancias

    AnimalDaoTxt novoDao(caminho);

    auto recuperado = novoDao.read(2);

    assert(recuperado != nullptr);
    assert(recuperado->getEspecie() == Especie::COELHO);
    assert(recuperado->getEnergia() == 60);

    std::cout << "[OK] Persistencia entre instancias\n";

    std::cout << "\n";
    std::cout << "TODOS OS 8 TESTES PASSARAM!\n";

    return 0;
}