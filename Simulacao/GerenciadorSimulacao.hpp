#ifndef GERENCIADOR_SIMULACAO_HPP
#define GERENCIADOR_SIMULACAO_HPP

#include "SerVivo.hpp"
#include "Animal.hpp"
#include "Vegetal.hpp"
#include <list>
#include <memory>
#include <random>
#include <string>
#include <cstddef>
#include <vector>
#include <array>
#include <set>
#include <cstdint>
#include <unordered_map>
#include <algorithm>

namespace Simulacao {
class GerenciadorSimulacao {
private:
    int largura;
    int altura;
    int turno;
    std::list<std::unique_ptr<SerVivo>> seresVivos;
    std::array<std::list<std::unique_ptr<SerVivo>>::iterator, 6> primeiroPorEspecie{};
    std::array<std::list<std::unique_ptr<SerVivo>>::iterator, 6> ultimoPorEspecie{};
    std::array<bool, 6> especiePresente{};
    // Indice espacial contiguo em ordem de linhas: indice = y * largura + x.
    // A lista seresVivos e a unica proprietaria dos objetos; a matriz guarda
    // apenas ponteiros nao proprietarios para consultas O(1).
    // Cada celula aceita um Animal e um Vegetal simultaneamente. A camada
    // animal tem prioridade de exibicao, sem apagar a planta subjacente.
    struct Celula {
        Animal* animal = nullptr;
        Vegetal* vegetal = nullptr;

        SerVivo* visivel() const noexcept {
            return animal ? static_cast<SerVivo*>(animal)
                          : static_cast<SerVivo*>(vegetal);
        }
    };
    std::vector<Celula> matriz;
    std::array<std::size_t, 6> quantidadePorEspecie{};
    std::unordered_map<const SerVivo*,
        std::list<std::unique_ptr<SerVivo>>::iterator> iteradoresPorSer;
    std::mt19937 gerador;
    std::set<const SerVivo*> recemNascidos;
    std::set<const Animal*> tentaramReproduzir;
    std::vector<std::string> eventos;
    bool emTurno = false;
    bool sortear(double probabilidade);
    void registrar(const std::string& evento);
    void agirAnimal(Animal& animal);
    std::size_t indiceMatriz(Vetor posicao) const;
    std::list<std::unique_ptr<SerVivo>>::iterator pontoInsercao(Especie especie);
    void registrarMovimento(SerVivo& ser, Vetor origem);
    void desregistrarSerVivo(SerVivo* ser) noexcept;

    template <typename Funcao>
    void percorrerCampoVisao(const Animal& animal, Funcao&& funcao) const {
        if (buscarSerVivo(animal.getPosicao()) != &animal) return;

        const Vetor centro = animal.getPosicao();
        const int raio = animal.getRaioVisao();
        const int xmin = std::max(0, centro.getX() - raio);
        const int xmax = std::min(largura - 1, centro.getX() + raio);
        const int ymin = std::max(0, centro.getY() - raio);
        const int ymax = std::min(altura - 1, centro.getY() + raio);

        for (int y = ymin; y <= ymax; ++y) {
            for (int x = xmin; x <= xmax; ++x) {
                const Vetor posicao(x, y);
                const auto indice = indiceMatriz(posicao);
                const Celula& celula = matriz[indice];
                Animal* outroAnimal = celula.animal;
                Vegetal* vegetal = celula.vegetal;
                if (!animal.estaNoCampoDeVisao(posicao)) continue;
                if (outroAnimal && outroAnimal != &animal) funcao(outroAnimal);
                if (vegetal) funcao(vegetal);
            }
        }
    }
    static const std::array<Vetor, 8> DIRECOES;
    static double distanciaQuadrada(Vetor origem, Vetor destino);

public:
    GerenciadorSimulacao(int largura, int altura);
    ~GerenciadorSimulacao();
    int getLargura() const;
    int getAltura() const;
    int getTurno() const;
    std::size_t getQuantidadeSeresVivos() const;
    std::size_t getQuantidadeEspecie(Especie especie) const;
    const std::list<std::unique_ptr<SerVivo>>& getSeresVivos() const;
    bool posicaoValida(Vetor posicao) const;
    // Indica que nao ha animal na celula; uma planta pode estar presente.
    bool posicaoLivre(Vetor posicao) const;
    SerVivo* buscarSerVivo(Vetor posicao);
    const SerVivo* buscarSerVivo(Vetor posicao) const;
    Animal* buscarAnimal(Vetor posicao);
    const Animal* buscarAnimal(Vetor posicao) const;
    Vegetal* buscarVegetal(Vetor posicao);
    const Vegetal* buscarVegetal(Vetor posicao) const;
    bool adicionarSerVivo(std::unique_ptr<SerVivo> ser);
    bool adicionarSerVivo(std::unique_ptr<SerVivo> ser, const SerVivo& progenitor);
    bool adicionarAnimal(Especie especie, Vetor posicao, int energia = 100);
    bool adicionarVegetal(Vetor posicao, int energia = 20);
    bool removerSerVivo(const SerVivo& ser);
    void limpar();
    std::vector<Vetor> buscarPosicoesLivres(Vetor centro, int raio = 1) const;
    std::vector<Vetor> buscarPosicoesSemAnimal(Vetor centro, int raio = 1) const;
    std::vector<Vetor> buscarPosicoesSemVegetal(Vetor centro, int raio = 1) const;
    std::vector<SerVivo*> buscarSeresVisiveis(const Animal& animal);
    SerVivo* buscarPresaMaisProxima(const Animal& animal);
    Animal* buscarPredadorMaisProximo(const Animal& animal);
    Animal* buscarParceiroMaisProximo(const Animal& animal);
    bool moverAnimal(Animal& animal, Vetor direcao);
    bool moverAleatoriamente(Animal& animal);
    bool moverEmDirecao(Animal& animal, Vetor destino);
    bool moverParaLonge(Animal& animal, Vetor ameaca);
    std::string renderizarMapa() const;
    double calcularProbabilidadeFuga(const Animal& presa, const Animal& predador) const;
    bool tentarFuga(Animal& presa, const Animal& predador);
    bool tentarCaptura(Animal& predador, SerVivo& presa);
    bool cacar(Animal& predador);
    bool fugir(Animal& animal);
    bool tentarReproducaoAnimal(Animal& animal, Animal& parceiro);
    bool reproduzirAnimal(Animal& animal);
    int reproduzirVegetal(Vegetal& vegetal);
    void executarTurno();
    void definirSemente(std::uint32_t semente);
    std::size_t gerarPopulacaoAleatoria(Especie especie, std::size_t quantidade);
    bool todosAnimaisMortos() const;
    bool cadeiaAlimentarQuebrada() const;
    std::string motivoEncerramento(int limiteTurnos = 0, bool verificarCadeia = true, bool verificarExtincao = true) const;
    const std::vector<std::string>& getEventos() const;
};
}
#endif
