#include "Animal.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace Simulacao {

    // CONSTRUTOR

    Animal::Animal(
        Vetor posicao,
        Especie especie,
        int energiaInicial
    )
        : SerVivo(
            posicao,
            Renderizacao::Tipo::ANIMAL,
            especie,
            energiaInicial,
            100,
            Vetor(0, 0),
            0.0
        ),
          velocidadeMaxima(0),
          raioVisao(0),
          alcanceAtaque(1),
          movimentosRestantes(0),
          comFome(true),
          reproduziuNoTurno(false),
          turnosImobilizado(0),
          imobilizadoNoTurno(false) {

        configurarEspecie();

        movimentosRestantes = velocidadeMaxima;

        atualizarFome();

    }

    Animal::~Animal() = default;

    void Animal::configurarEspecie() {

        switch (especie) {

            case Especie::RAPOSA:

                velocidadeMaxima = 3;
                raioVisao = 6;
                taxaReproducao = 0.08;

                break;

            case Especie::AGUIA:

                velocidadeMaxima = 4;
                raioVisao = 8;
                taxaReproducao = 0.05;

                break;

            case Especie::COBRA:

                velocidadeMaxima = 2;
                raioVisao = 4;
                taxaReproducao = 0.10;

                break;

            case Especie::GALINHA:

                velocidadeMaxima = 2;
                raioVisao = 4;
                taxaReproducao = 0.20;

                break;

            case Especie::COELHO:

                velocidadeMaxima = 3;
                raioVisao = 5;
                taxaReproducao = 0.25;

                break;

            default:

                throw std::invalid_argument(
                    "Especie animal invalida"
                );

        }

    }


    int Animal::getVelocidadeMaxima() const {
        return velocidadeMaxima;
    }

    int Animal::getRaioVisao() const {
        return raioVisao;
    }

    int Animal::getAlcanceAtaque() const {
        return alcanceAtaque;
    }

    int Animal::getMovimentosRestantes() const {
        return movimentosRestantes;
    }

    bool Animal::estaComFome() const {
        return comFome;
    }

    bool Animal::jaReproduziu() const {
        return reproduziuNoTurno;
    }


    int Animal::getTurnosImobilizado() const {
        return turnosImobilizado;
    }

    bool Animal::estaImobilizado() const {
        return imobilizadoNoTurno;
    }

    void Animal::imobilizar(int turnos) {

        if (turnos <= 0) {
            return;
        }

        turnosImobilizado = std::max(turnosImobilizado, turnos);
        imobilizadoNoTurno = true;
        movimentosRestantes = 0;
        velocidade = Vetor(0, 0);

    }

    void Animal::setVelocidadeMaxima(int velocidade) {

        velocidadeMaxima = std::max(0, velocidade);
        movimentosRestantes = std::min(movimentosRestantes, velocidadeMaxima);

    }

    void Animal::setRaioVisao(int raio) {
        raioVisao = std::max(0, raio);
    }

    void Animal::setAlcanceAtaque(int alcance) {
        alcanceAtaque = std::max(1, alcance);
    }

    void Animal::atualizarFome() {
        double percentual = getPercentualEnergia();
        if (percentual <= LIMITE_INFERIOR_FOME) {
            comFome = true;
        }
        else if (percentual >= LIMITE_SUPERIOR_FOME) {
            comFome = false;
        }

    }


    bool Animal::atualizar() {
        reproduziuNoTurno = false;

        velocidade = Vetor(0, 0);

        if (!perderEnergia(CUSTO_TURNO)) {
            movimentosRestantes = 0;
            return false;
        }

        atualizarFome();

        imobilizadoNoTurno = turnosImobilizado > 0;

        if (imobilizadoNoTurno) {
            --turnosImobilizado;
            movimentosRestantes = 0;
        } else {
            movimentosRestantes = velocidadeMaxima;
        }

        return true;
    }


    bool Animal::podeCacar() const {
        return comFome && !estaImobilizado();
    }

    bool Animal::podeReproduzir() const {
        return !estaImobilizado()
            && !reproduziuNoTurno
            && energia >= ENERGIA_REPRODUCAO;
    }

    bool Animal::podeMovimentar() const {
        return !estaImobilizado()
            && movimentosRestantes > 0
            && energia > CUSTO_MOVIMENTO;
    }

    bool Animal::podeMovimentarAleatoriamente() const {
        return podeMovimentar()
            && energia >= ENERGIA_MOVIMENTO;
    }

    bool Animal::ehPresa(Especie alvo) const {
        switch (especie) {
            case Especie::RAPOSA:
                return alvo == Especie::GALINHA
                    || alvo == Especie::COELHO;

            case Especie::AGUIA:
                return alvo == Especie::COBRA
                    || alvo == Especie::COELHO;

            case Especie::COBRA:
                return alvo == Especie::GALINHA
                    || alvo == Especie::COELHO;

            case Especie::GALINHA:
            case Especie::COELHO:
                return alvo == Especie::PLANTA;

            default:
                return false;

        }

    }

    bool Animal::ehPredador(Especie alvo) const {

        switch (especie) {
            case Especie::RAPOSA:
            case Especie::AGUIA:
                return false;

            case Especie::COBRA:
                return alvo == Especie::AGUIA;

            case Especie::GALINHA:
                return alvo == Especie::RAPOSA
                    || alvo == Especie::COBRA;

            case Especie::COELHO:
                return alvo == Especie::RAPOSA
                    || alvo == Especie::AGUIA
                    || alvo == Especie::COBRA;

            default:
                return false;

        }

    }

    bool Animal::alimentar(const SerVivo& alimento) {

        if (!podeCacar()
            || !ehPresa(alimento.getEspecie())
            || !estaAoAlcance(alimento.getPosicao())) {

            return false;
        }

        if (alimento.getEspecie() == Especie::PLANTA) {
            ganharEnergia(ENERGIA_ALIMENTO_VEGETAL);
        }
        else {
            ganharEnergia(ENERGIA_ALIMENTO_ANIMAL);
        }

        atualizarFome();

        return true;
    }


    bool Animal::movimentar(Vetor direcao) {
        if (!podeMovimentar()) {
            return false;

        }

        int dx = direcao.getX();
        int dy = direcao.getY();

        if (dx < -1 || dx > 1
            || dy < -1 || dy > 1
            || (dx == 0 && dy == 0)) {
            return false;
        }

        posicao = posicao + direcao;
        velocidade = direcao;
        movimentosRestantes--;
        perderEnergia(CUSTO_MOVIMENTO);
        atualizarFome();
        return true;
    }

    bool Animal::estaNoCampoDeVisao(Vetor alvo) const {
        double dx = static_cast<double>(alvo.getX()) - posicao.getX();

        double dy = static_cast<double>(alvo.getY()) - posicao.getY();

        double distanciaQuadrada = dx * dx + dy * dy;

        double raio = raioVisao;

        return distanciaQuadrada <= raio * raio;

    }

    bool Animal::estaAoAlcance(Vetor alvo) const {
        double dx = std::abs(static_cast<double>(alvo.getX()) - posicao.getX());

        double dy = std::abs(static_cast<double>(alvo.getY())- posicao.getY());

        return std::max(dx, dy) <= alcanceAtaque;

    }


    bool Animal::podeReproduzirCom(const Animal& parceiro) const {
        return this != &parceiro
            && especie == parceiro.especie
            && podeReproduzir()
            && parceiro.podeReproduzir()
            && posicao != parceiro.posicao
            && estaAoAlcance(parceiro.posicao);
    }

    std::unique_ptr<Animal> Animal::reproduzir(Animal& parceiro,Vetor posicaoFilhote) {
        if (!podeReproduzirCom(parceiro)) {
            return nullptr;
        }

        int energiaFilhote = CUSTO_REPRODUCAO * 2;
        auto filhote = std::make_unique<Animal>(
            posicaoFilhote,
            especie,
            energiaFilhote
        );

        perderEnergia(CUSTO_REPRODUCAO);
        parceiro.perderEnergia(CUSTO_REPRODUCAO);
        reproduziuNoTurno = true;
        parceiro.reproduziuNoTurno = true;
        atualizarFome();
        parceiro.atualizarFome();
        return filhote;

    }


    std::string Animal::renderizar() const {
        switch (especie) {

            case Especie::RAPOSA:
                return "🦊";

            case Especie::AGUIA:
                return "🦅";

            case Especie::COBRA:
                return "🐍";

            case Especie::GALINHA:
                return "🐔";

            case Especie::COELHO:
                return "🐇";

            default:
                return "?";

        }

    }

}