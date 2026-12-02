#include "../Persistencia/GerenciadorDePersistencia.hpp"

#include "../Simulacao/Animal.hpp"
#include "../Simulacao/Vegetal.hpp"

#include <iostream>
#include <cassert>
#include <filesystem>
#include <memory>
#include <list>

using namespace Simulacao;
using namespace Persistencia;

int main() {

    const std::string diretorio =
        "data/teste_gerenciador";

    // Remove os arquivos utilizados no teste anterior.

    std::filesystem::remove_all(diretorio);

    std::list<std::unique_ptr<SerVivo>> seresVivos;

    seresVivos.push_back(
        std::make_unique<Animal>(
            Vetor(1, 2),
            Especie::RAPOSA,
            85
        )
    );

    seresVivos.push_back(
        std::make_unique<Animal>(
            Vetor(3, 4),
            Especie::COELHO,
            60
        )
    );

    seresVivos.push_back(
        std::make_unique<Vegetal>(
            Vetor(5, 6),
            40
        )
    );

    Preset preset;

    preset.setNome("Teste Gerenciador");

    GerenciadorDePersistencia persistencia(
        &seresVivos,
        &preset,
        diretorio
    );

    std::cout
        << "\n=== TESTES DO GERENCIADOR "
        << "DE PERSISTENCIA ===\n\n";

    // TESTE 1

    assert(persistencia.save());

    std::cout << "[OK] Salvamento geral\n";

    // TESTE 2

    auto animais = persistencia.carregarAnimais();

    assert(animais.size() == 2);

    std::cout << "[OK] Carregamento dos animais\n";

    // TESTE 3

    auto vegetais = persistencia.carregarVegetais();

    assert(vegetais.size() == 1);

    std::cout << "[OK] Carregamento dos vegetais\n";

    // TESTE 4

    assert(animais.front()->getEspecie()
           == Especie::RAPOSA);

    assert(animais.front()->getEnergia() == 85);

    assert(animais.front()->getPosicao()
           == Vetor(1, 2));

    std::cout << "[OK] Restauracao dos atributos\n";

    // TESTE 5

    auto presetCarregado =
        persistencia.carregarPreset(1);

    assert(presetCarregado);

    assert(presetCarregado->getNome()
           == "Teste Gerenciador");

    std::cout << "[OK] Carregamento do preset\n";

    // TESTE 6

    auto presets = persistencia.carregarPresets();

    assert(presets.size() == 1);

    std::cout << "[OK] Carregamento dos presets\n";

    // TESTE 7

    assert(persistencia.salvarEvento(
        "Turno 1: Inicio da simulacao"
    ));

    std::cout << "[OK] Salvamento de evento\n";

    // TESTE 8

    assert(persistencia.salvarEventos({
        "Turno 2: Nascimento",
        "Turno 3: Captura"
    }));

    std::cout << "[OK] Salvamento de eventos em lote\n";

    // TESTE 9

    auto eventos = persistencia.carregarEventos();

    assert(eventos.size() == 3);

    assert(*eventos.front()
           == "Turno 1: Inicio da simulacao");

    std::cout << "[OK] Carregamento dos eventos\n";

    // TESTE 10

    GerenciadorDePersistencia novaInstancia(
        &seresVivos,
        &preset,
        diretorio
    );

    assert(novaInstancia.carregarAnimais().size()
           == 2);

    assert(novaInstancia.carregarVegetais().size()
           == 1);

    assert(novaInstancia.carregarEventos().size()
           == 3);

    std::cout << "[OK] Persistencia entre instancias\n";

    // TESTE 11

    GerenciadorDePersistencia invalido(
        nullptr,
        nullptr,
        diretorio
    );

    assert(!invalido.save());
    assert(!invalido.salvarSeresVivos());

    std::cout << "[OK] Tratamento de ponteiros nulos\n";

    // TESTE 12

    preset.setLargura(0);

    assert(!persistencia.save());

    assert(persistencia.carregarAnimais().size()
           == 2);

    std::cout << "[OK] Rejeicao de preset invalido\n";

    std::filesystem::remove_all(diretorio);

    std::cout
        << "\n====================================\n"
        << " TODOS OS 12 TESTES PASSARAM!\n"
        << "====================================\n";

    return 0;
}