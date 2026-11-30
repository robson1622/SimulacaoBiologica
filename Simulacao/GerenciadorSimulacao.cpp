#include "GerenciadorSimulacao.hpp"

#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <utility>
#include <vector>
#include <array>
#include <limits>

namespace Simulacao {

    // CONSTRUTOR

    GerenciadorSimulacao::GerenciadorSimulacao(
        int largura,
        int altura
    )
        : largura(largura),
          altura(altura),
          turno(0),
          gerador(std::random_device{}()) {

        if (largura <= 0 || altura <= 0) {

            throw std::invalid_argument(
                "Dimensoes invalidas"
            );

        }

    }

    GerenciadorSimulacao::~GerenciadorSimulacao()
        = default;


    // GETTERS

    int GerenciadorSimulacao::getLargura() const {

        return largura;

    }

    int GerenciadorSimulacao::getAltura() const {

        return altura;

    }

    int GerenciadorSimulacao::getTurno() const {

        return turno;

    }

    std::size_t
    GerenciadorSimulacao::getQuantidadeSeresVivos() const {

        return std::count_if(
            seresVivos.begin(),
            seresVivos.end(),

            [](const auto& ser) {

                return ser->estaVivo();

            }
        );

    }

    std::size_t
    GerenciadorSimulacao::getQuantidadeEspecie(
        Especie especie
    ) const {

        return std::count_if(
            seresVivos.begin(),
            seresVivos.end(),

            [especie](const auto& ser) {

                return ser->estaVivo()
                    && ser->getEspecie() == especie;

            }
        );

    }

    const std::list<std::unique_ptr<SerVivo>>&
    GerenciadorSimulacao::getSeresVivos() const {

        return seresVivos;

    }


    // VALIDACAO ESPACIAL

    bool GerenciadorSimulacao::posicaoValida(
        Vetor posicao
    ) const {

        return posicao.getX() >= 0
            && posicao.getX() < largura
            && posicao.getY() >= 0
            && posicao.getY() < altura;

    }

    bool GerenciadorSimulacao::posicaoLivre(
        Vetor posicao
    ) const {

        return posicaoValida(posicao)
            && buscarSerVivo(posicao) == nullptr;

    }


    // BUSCA DE INDIVIDUOS

    SerVivo* GerenciadorSimulacao::buscarSerVivo(
        Vetor posicao
    ) {

        for (auto& ser : seresVivos) {

            if (ser->estaVivo()
                && ser->getPosicao() == posicao) {

                return ser.get();

            }

        }

        return nullptr;

    }

    const SerVivo*
    GerenciadorSimulacao::buscarSerVivo(
        Vetor posicao
    ) const {

        for (const auto& ser : seresVivos) {

            if (ser->estaVivo()
                && ser->getPosicao() == posicao) {

                return ser.get();

            }

        }

        return nullptr;

    }


    // INSERCAO DE INDIVIDUOS

    bool GerenciadorSimulacao::adicionarSerVivo(
        std::unique_ptr<SerVivo> ser
    ) {

        if (!ser
            || !ser->estaVivo()
            || !posicaoLivre(ser->getPosicao())) {

            return false;

        }

        // Encontrar a posicao correta na lista
        // de acordo com a ordem das especies.

        auto it = std::find_if(

            seresVivos.begin(),
            seresVivos.end(),

            [&ser](const auto& atual) {

                return static_cast<int>(
                    atual->getEspecie()
                ) > static_cast<int>(
                    ser->getEspecie()
                );

            }

        );

        seresVivos.insert(
            it,
            std::move(ser)
        );

        return true;

    }

    bool GerenciadorSimulacao::adicionarAnimal(
        Especie especie,
        Vetor posicao,
        int energia
    ) {

        if (especie == Especie::PLANTA) {

            return false;

        }

        return adicionarSerVivo(

            std::make_unique<Animal>(
                posicao,
                especie,
                energia
            )

        );

    }

    bool GerenciadorSimulacao::adicionarVegetal(
        Vetor posicao,
        int energia
    ) {

        return adicionarSerVivo(

            std::make_unique<Vegetal>(
                posicao,
                energia
            )

        );

    }


    // REMOCAO

    void GerenciadorSimulacao::removerMortos() {

        seresVivos.remove_if(

            [](const auto& ser) {

                return !ser->estaVivo();

            }

        );

    }

    void GerenciadorSimulacao::limpar() {

        seresVivos.clear();

        turno = 0;

    }


    // RENDERIZACAO PROVISORIA

    std::string
    GerenciadorSimulacao::renderizarMapa() const {

        std::ostringstream mapa;

        for (int y = 0; y < altura; y++) {

            for (int x = 0; x < largura; x++) {

                const SerVivo* ser =
                    buscarSerVivo(Vetor(x, y));

                if (ser != nullptr) {

                    mapa << ser->renderizar();

                }
                else {

                    mapa << "⬜";

                }

            }

            mapa << '\n';

        }

        return mapa.str();

    }

    // MOVIMENTACAO E PERCEPCAO

    const std::array<Vetor, 8> GerenciadorSimulacao::DIRECOES = {
        Vetor(-1, -1), Vetor(0, -1), Vetor(1, -1),
        Vetor(-1, 0),                Vetor(1, 0),
        Vetor(-1, 1),  Vetor(0, 1),  Vetor(1, 1)
    };

    double GerenciadorSimulacao::distanciaQuadrada(Vetor origem, Vetor destino) {
        double dx = static_cast<double>(destino.getX()) - origem.getX();
        double dy = static_cast<double>(destino.getY()) - origem.getY();
        return dx * dx + dy * dy;
    }

    std::vector<Vetor> GerenciadorSimulacao::buscarPosicoesLivres(Vetor centro, int raio) const {
        std::vector<Vetor> posicoes;
        if (raio <= 0 || !posicaoValida(centro)) return posicoes;
        int xmin = centro.getX() - std::min(raio, centro.getX());
        int xmax = centro.getX() + std::min(raio, largura - 1 - centro.getX());
        int ymin = centro.getY() - std::min(raio, centro.getY());
        int ymax = centro.getY() + std::min(raio, altura - 1 - centro.getY());
        for (int y = ymin; y <= ymax; ++y) {
            for (int x = xmin; x <= xmax; ++x) {
                Vetor posicao(x, y);
                if (posicao != centro && posicaoLivre(posicao))
                    posicoes.push_back(posicao);
            }
        }
        return posicoes;
    }

    std::vector<SerVivo*> GerenciadorSimulacao::buscarSeresVisiveis(const Animal& animal) {
        std::vector<SerVivo*> visiveis;
        if (!animal.estaVivo()) return visiveis;
        for (auto& ser : seresVivos) {
            if (ser.get() != &animal && ser->estaVivo() &&
                animal.estaNoCampoDeVisao(ser->getPosicao()))
                visiveis.push_back(ser.get());
        }
        return visiveis;
    }

    SerVivo* GerenciadorSimulacao::buscarPresaMaisProxima(const Animal& animal) {
        SerVivo* presa = nullptr;
        double menor = std::numeric_limits<double>::infinity();
        for (auto* ser : buscarSeresVisiveis(animal)) {
            if (!animal.ehPresa(ser->getEspecie())) continue;
            double d = distanciaQuadrada(animal.getPosicao(), ser->getPosicao());
            if (d < menor) { menor = d; presa = ser; }
        }
        return presa;
    }

    Animal* GerenciadorSimulacao::buscarPredadorMaisProximo(const Animal& animal) {
        Animal* predador = nullptr;
        double menor = std::numeric_limits<double>::infinity();
        for (auto* ser : buscarSeresVisiveis(animal)) {
            if (!animal.ehPredador(ser->getEspecie())) continue;
            auto* candidato = dynamic_cast<Animal*>(ser);
            if (!candidato) continue;
            double d = distanciaQuadrada(animal.getPosicao(), candidato->getPosicao());
            if (d < menor) { menor = d; predador = candidato; }
        }
        return predador;
    }

    Animal* GerenciadorSimulacao::buscarParceiroMaisProximo(const Animal& animal) {
        if (!animal.podeReproduzir()) return nullptr;
        Animal* parceiro = nullptr;
        double menor = std::numeric_limits<double>::infinity();
        for (auto* ser : buscarSeresVisiveis(animal)) {
            if (ser->getEspecie() != animal.getEspecie()) continue;
            auto* candidato = dynamic_cast<Animal*>(ser);
            if (!candidato || !candidato->podeReproduzir()) continue;
            double d = distanciaQuadrada(animal.getPosicao(), candidato->getPosicao());
            if (d < menor) { menor = d; parceiro = candidato; }
        }
        return parceiro;
    }

    bool GerenciadorSimulacao::moverAnimal(Animal& animal, Vetor direcao) {
        if (!animal.podeMovimentar() ||
            buscarSerVivo(animal.getPosicao()) != &animal ||
            std::find(DIRECOES.begin(), DIRECOES.end(), direcao) == DIRECOES.end())
            return false;
        Vetor destino = animal.getPosicao() + direcao;
        return posicaoLivre(destino) && animal.movimentar(direcao);
    }

    bool GerenciadorSimulacao::moverAleatoriamente(Animal& animal) {
        if (!animal.podeMovimentarAleatoriamente()) return false;
        auto posicoes = buscarPosicoesLivres(animal.getPosicao());
        if (posicoes.empty()) return false;
        std::uniform_int_distribution<std::size_t> distribuicao(0, posicoes.size() - 1);
        return moverAnimal(animal, posicoes[distribuicao(gerador)] - animal.getPosicao());
    }

    bool GerenciadorSimulacao::moverEmDirecao(Animal& animal, Vetor destino) {
        if (!animal.podeMovimentar()) return false;
        Vetor melhor(0, 0);
        double menor = distanciaQuadrada(animal.getPosicao(), destino);
        for (const auto& direcao : DIRECOES) {
            Vetor nova = animal.getPosicao() + direcao;
            if (!posicaoLivre(nova)) continue;
            double d = distanciaQuadrada(nova, destino);
            if (d < menor) { menor = d; melhor = direcao; }
        }
        return melhor != Vetor(0, 0) && moverAnimal(animal, melhor);
    }

    bool GerenciadorSimulacao::moverParaLonge(Animal& animal, Vetor ameaca) {
        if (!animal.podeMovimentar()) return false;
        Vetor melhor(0, 0);
        double maior = distanciaQuadrada(animal.getPosicao(), ameaca);
        for (const auto& direcao : DIRECOES) {
            Vetor nova = animal.getPosicao() + direcao;
            if (!posicaoLivre(nova)) continue;
            double d = distanciaQuadrada(nova, ameaca);
            if (d > maior) { maior = d; melhor = direcao; }
        }
        return melhor != Vetor(0, 0) && moverAnimal(animal, melhor);
    }

}
