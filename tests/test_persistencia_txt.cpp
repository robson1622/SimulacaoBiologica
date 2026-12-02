#include <iostream>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <string>

#include "Persistencia/TXT/AnimalDaoTxt.hpp"
#include "Persistencia/TXT/VegetalDaoTxt.hpp"

using namespace Simulacao;
using namespace Persistencia;

void testarAnimalDaoTxt() {
    std::cout << "\n=== TESTES DE PERSISTENCIA ANIMAL ===\n\n";
    const std::string caminho = "data/teste_animais.txt";
    std::filesystem::remove(caminho);
    AnimalDaoTxt dao(caminho);

    assert(dao.readList().empty());
    std::cout << "[OK] Arquivo vazio\n";

    Animal raposa(Vetor(2, 3), Especie::RAPOSA, 85);
    Animal coelho(Vetor(4, 5), Especie::COELHO, 60);
    assert(dao.save(raposa));
    assert(dao.save(coelho));
    std::cout << "[OK] Salvamento\n";

    auto animal = dao.read(1);
    assert(animal != nullptr);
    assert(animal->getEspecie() == Especie::RAPOSA);
    assert(animal->getEnergia() == 85);
    assert(animal->getPosicao() == Vetor(2, 3));
    assert(animal->getVelocidadeMaxima() == raposa.getVelocidadeMaxima());
    assert(animal->getRaioVisao() == raposa.getRaioVisao());
    assert(animal->getAlcanceAtaque() == raposa.getAlcanceAtaque());
    assert(animal->getTaxaReproducao() == raposa.getTaxaReproducao());
    std::cout << "[OK] Leitura individual\n";

    assert(dao.readList().size() == 2);
    std::cout << "[OK] Leitura da lista\n";

    raposa.setEnergia(45);
    raposa.setPosicao(Vetor(7, 8));
    assert(dao.update(1, raposa));
    animal = dao.read(1);
    assert(animal != nullptr);
    assert(animal->getEnergia() == 45);
    assert(animal->getPosicao() == Vetor(7, 8));
    std::cout << "[OK] Atualizacao\n";

    assert(dao.remove(1));
    assert(dao.read(1) == nullptr);
    assert(dao.readList().size() == 1);
    std::cout << "[OK] Remocao\n";

    assert(dao.read(999) == nullptr);
    assert(!dao.remove(999));
    assert(!dao.update(999, raposa));
    std::cout << "[OK] IDs inexistentes\n";

    AnimalDaoTxt novoDao(caminho);
    auto recuperado = novoDao.read(2);
    assert(recuperado != nullptr);
    assert(recuperado->getEspecie() == Especie::COELHO);
    assert(recuperado->getEnergia() == 60);
    std::cout << "[OK] Persistencia entre instancias\n";
    std::cout << "\nTODOS OS 8 TESTES ANIMAIS PASSARAM!\n";
}

void testarVegetalDaoTxt() {
    std::cout << "\n=== TESTES DE PERSISTENCIA VEGETAL ===\n\n";
    const std::string caminho = "data/teste_vegetais.txt";
    std::filesystem::remove(caminho);
    VegetalDaoTxt dao(caminho);

    assert(dao.readList().empty());
    std::cout << "[OK] Arquivo vazio\n";

    Vegetal planta1(Vetor(2, 3), 80);
    Vegetal planta2(Vetor(4, 5), 40);
    planta1.setEnergiaPorTurno(12);
    planta1.setEnergiaMinimaReproducao(75);
    planta1.setEnergiaPorSemente(15);
    planta1.setQuantidadeMaximaSementes(4);
    planta1.setRaioDispersao(2);
    planta1.setTaxaReproducao(0.45);
    assert(dao.save(planta1));
    assert(dao.save(planta2));
    std::cout << "[OK] Salvamento\n";

    auto vegetal = dao.read(1);
    assert(vegetal != nullptr);
    assert(vegetal->getEspecie() == Especie::PLANTA);
    assert(vegetal->getPosicao() == Vetor(2, 3));
    assert(vegetal->getEnergia() == 80);
    std::cout << "[OK] Leitura individual\n";

    assert(vegetal->getEnergiaPorTurno() == 12);
    assert(vegetal->getEnergiaMinimaReproducao() == 75);
    assert(vegetal->getEnergiaPorSemente() == 15);
    assert(vegetal->getQuantidadeMaximaSementes() == 4);
    assert(vegetal->getRaioDispersao() == 2);
    assert(vegetal->getTaxaReproducao() == 0.45);
    std::cout << "[OK] Restauracao dos atributos\n";

    assert(dao.readList().size() == 2);
    std::cout << "[OK] Leitura da lista\n";

    planta1.setEnergia(55);
    planta1.setPosicao(Vetor(7, 8));
    planta1.setEnergiaPorTurno(15);
    assert(dao.update(1, planta1));
    vegetal = dao.read(1);
    assert(vegetal != nullptr);
    assert(vegetal->getEnergia() == 55);
    assert(vegetal->getPosicao() == Vetor(7, 8));
    assert(vegetal->getEnergiaPorTurno() == 15);
    std::cout << "[OK] Atualizacao\n";

    assert(dao.remove(1));
    assert(dao.read(1) == nullptr);
    assert(dao.readList().size() == 1);
    std::cout << "[OK] Remocao\n";

    assert(dao.read(999) == nullptr);
    assert(!dao.remove(999));
    assert(!dao.update(999, planta1));
    std::cout << "[OK] IDs inexistentes\n";

    VegetalDaoTxt novoDao(caminho);
    auto recuperado = novoDao.read(2);
    assert(recuperado != nullptr);
    assert(recuperado->getEnergia() == 40);
    assert(recuperado->getPosicao() == Vetor(4, 5));
    std::cout << "[OK] Persistencia entre instancias\n";

    int energiaEsperada = std::min(recuperado->getEnergia() +
        recuperado->getEnergiaPorTurno(), recuperado->getEnergiaMaxima());
    assert(recuperado->atualizar());
    assert(recuperado->getEnergia() == energiaEsperada);
    std::cout << "[OK] Fotossintese apos recuperacao\n";

    Vegetal plantaInvalida(Vetor(0, 0), 20);
    plantaInvalida.setEnergia(0);
    assert(!dao.save(plantaInvalida));
    assert(dao.readList().size() == 1);
    std::cout << "[OK] Rejeicao de vegetal invalido\n";

    const std::string corrompido = "data/teste_vegetais_corrompido.txt";
    {
        std::ofstream arquivo(corrompido);
        assert(arquivo.is_open());
        arquivo << "registro;invalido\n";
    }
    VegetalDaoTxt daoCorrompido(corrompido);
    bool excecaoDetectada = false;
    try {
        daoCorrompido.readList();
    } catch (const std::runtime_error&) {
        excecaoDetectada = true;
    }
    assert(excecaoDetectada);
    assert(!daoCorrompido.save(planta1));
    {
        std::ifstream arquivo(corrompido);
        std::string linha;
        assert(std::getline(arquivo, linha));
        assert(linha == "registro;invalido");
        assert(!std::getline(arquivo, linha));
    }
    std::filesystem::remove(corrompido);
    std::cout << "[OK] Deteccao de arquivo corrompido\n";
    std::cout << "\nTODOS OS 12 TESTES VEGETAIS PASSARAM!\n";
}

int main() {
    std::cout << std::unitbuf;
    std::filesystem::create_directories("data");
    testarAnimalDaoTxt();
    testarVegetalDaoTxt();
    std::cout << "\n====================================\n"
              << " TODOS OS 20 TESTES PASSARAM!\n"
              << "====================================\n";
    return 0;
}
