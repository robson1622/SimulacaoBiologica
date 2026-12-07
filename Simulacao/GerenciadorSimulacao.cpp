#include "GerenciadorSimulacao.hpp"

#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <utility>
#include <vector>
#include <array>
#include <limits>
#include <cmath>
#include <iterator>

namespace Simulacao {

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

        const auto w = static_cast<std::size_t>(largura);
        const auto h = static_cast<std::size_t>(altura);
        if (h != 0 && w > matriz.max_size() / h) {
            throw std::length_error("Dimensoes excedem a capacidade do mapa");
        }
        matriz.assign(w * h, Celula{});
        quantidadePorEspecie.fill(0);
        especiePresente.fill(false);

    }

    GerenciadorSimulacao::~GerenciadorSimulacao()
        = default;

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
      return seresVivos.size();
    }

    std::size_t
    GerenciadorSimulacao::getQuantidadeEspecie(Especie especie) const {
        const auto indice = static_cast<std::size_t>(especie);
        return indice < quantidadePorEspecie.size()
            ? quantidadePorEspecie[indice]
            : 0;
    }

    const std::list<std::unique_ptr<SerVivo>>&
    GerenciadorSimulacao::getSeresVivos() const {
        return seresVivos;
    }

    bool GerenciadorSimulacao::posicaoValida(Vetor posicao) const {

        return posicao.getX() >= 0
            && posicao.getX() < largura
            && posicao.getY() >= 0
            && posicao.getY() < altura;

    }

    std::size_t GerenciadorSimulacao::indiceMatriz(Vetor posicao) const {
        return static_cast<std::size_t>(posicao.getY()) *
                   static_cast<std::size_t>(largura) +
               static_cast<std::size_t>(posicao.getX());
    }

    bool GerenciadorSimulacao::posicaoLivre(Vetor posicao) const {
        return posicaoValida(posicao) &&
               matriz[indiceMatriz(posicao)].animal == nullptr;
    }

    std::list<std::unique_ptr<SerVivo>>::iterator
    GerenciadorSimulacao::pontoInsercao(Especie especie) {
        const auto indice = static_cast<std::size_t>(especie);
        for (std::size_t seguinte = indice + 1;
             seguinte < especiePresente.size(); ++seguinte) {
            if (especiePresente[seguinte]) return primeiroPorEspecie[seguinte];
        }
        return seresVivos.end();
    }

    SerVivo* GerenciadorSimulacao::buscarSerVivo(Vetor posicao) {
        return posicaoValida(posicao)
            ? matriz[indiceMatriz(posicao)].visivel()
            : nullptr;
    }

    const SerVivo* GerenciadorSimulacao::buscarSerVivo(Vetor posicao) const {
        return posicaoValida(posicao)
            ? matriz[indiceMatriz(posicao)].visivel()
            : nullptr;
    }

    Animal* GerenciadorSimulacao::buscarAnimal(Vetor posicao) {
        return posicaoValida(posicao) ? matriz[indiceMatriz(posicao)].animal : nullptr;
    }

    const Animal* GerenciadorSimulacao::buscarAnimal(Vetor posicao) const {
        return posicaoValida(posicao) ? matriz[indiceMatriz(posicao)].animal : nullptr;
    }

    Vegetal* GerenciadorSimulacao::buscarVegetal(Vetor posicao) {
        return posicaoValida(posicao) ? matriz[indiceMatriz(posicao)].vegetal : nullptr;
    }

    const Vegetal* GerenciadorSimulacao::buscarVegetal(Vetor posicao) const {
        return posicaoValida(posicao) ? matriz[indiceMatriz(posicao)].vegetal : nullptr;
    }

    bool GerenciadorSimulacao::adicionarSerVivo(std::unique_ptr<SerVivo> ser) {
        if (!ser || ser->getEnergia() <= 0 || !posicaoValida(ser->getPosicao()))
            return false;
        const auto indiceCelula = indiceMatriz(ser->getPosicao());
        auto* animal = dynamic_cast<Animal*>(ser.get());
        auto* vegetal = dynamic_cast<Vegetal*>(ser.get());
        Celula& celula = matriz[indiceCelula];
        if ((!animal && !vegetal) ||
            (animal && celula.animal) ||
            (vegetal && celula.vegetal)) return false;
        SerVivo* ponteiro = ser.get();
        const auto indiceEspecie = static_cast<std::size_t>(ponteiro->getEspecie());
        const auto it = especiePresente[indiceEspecie]
            ? std::next(ultimoPorEspecie[indiceEspecie])
            : pontoInsercao(ponteiro->getEspecie());
        auto inserido = seresVivos.insert(it, std::move(ser));

        if (!especiePresente[indiceEspecie]) {
            primeiroPorEspecie[indiceEspecie] = inserido;
            especiePresente[indiceEspecie] = true;
        }
        ultimoPorEspecie[indiceEspecie] = inserido;

        if (animal) celula.animal = animal;
        else celula.vegetal = vegetal;
        ++quantidadePorEspecie[indiceEspecie];
        iteradoresPorSer.emplace(ponteiro, inserido);
        return true;
    }

    bool GerenciadorSimulacao::adicionarSerVivo(std::unique_ptr<SerVivo> ser, const SerVivo& progenitor) {
        if (!ser || ser->getEnergia() <= 0 || !posicaoValida(ser->getPosicao())) return false;
        const auto indiceCelula = indiceMatriz(ser->getPosicao());
        auto* animal = dynamic_cast<Animal*>(ser.get());
        auto* vegetal = dynamic_cast<Vegetal*>(ser.get());
        Celula& celula = matriz[indiceCelula];
        if ((!animal && !vegetal) ||
            (animal && celula.animal) ||
            (vegetal && celula.vegetal)) return false;

        const auto encontrado = iteradoresPorSer.find(&progenitor);
        if (encontrado == iteradoresPorSer.end()) {
            return false;
        }
        const auto it = encontrado->second;

        SerVivo* ponteiro = ser.get();
        auto inserido = seresVivos.insert(
            std::next(it),
            std::move(ser)
        );
        const auto indiceEspecie = static_cast<std::size_t>(ponteiro->getEspecie());
        if (!especiePresente[indiceEspecie]) {
            primeiroPorEspecie[indiceEspecie] = inserido;
            especiePresente[indiceEspecie] = true;
        }
        if (ultimoPorEspecie[indiceEspecie] == it) {
            ultimoPorEspecie[indiceEspecie] = inserido;
        }
        if (animal) celula.animal = animal;
        else celula.vegetal = vegetal;
        ++quantidadePorEspecie[indiceEspecie];
        iteradoresPorSer.emplace(ponteiro, inserido);
        if (emTurno) recemNascidos.insert(inserido->get());

        return true;
    }   

    bool GerenciadorSimulacao::adicionarAnimal(Especie especie, Vetor posicao, int energia) {
        if (especie == Especie::PLANTA) {
            return false;
        }
        return adicionarSerVivo(std::make_unique<Animal>(posicao, especie, energia));
    }

    bool GerenciadorSimulacao::adicionarVegetal(Vetor posicao, int energia) {

        return adicionarSerVivo(std::make_unique<Vegetal>(posicao, energia));
    }


    bool GerenciadorSimulacao::removerSerVivo(const SerVivo& ser) {
        const auto encontrado = iteradoresPorSer.find(&ser);
        if (encontrado == iteradoresPorSer.end()) return false;
        auto it = encontrado->second;
        desregistrarSerVivo(it->get());
        seresVivos.erase(it);
        return true;
    }

    void GerenciadorSimulacao::desregistrarSerVivo(SerVivo* ser) noexcept {
        if (!ser) return;

        const auto encontrado = iteradoresPorSer.find(ser);
        if (encontrado != iteradoresPorSer.end()) {
            const auto itLista = encontrado->second;
            const auto indiceEspecie = static_cast<std::size_t>(ser->getEspecie());
            const bool eraPrimeiro = itLista == primeiroPorEspecie[indiceEspecie];
            const bool eraUltimo = itLista == ultimoPorEspecie[indiceEspecie];

            if (eraPrimeiro && eraUltimo) {
                especiePresente[indiceEspecie] = false;
            } else if (eraPrimeiro) {
                primeiroPorEspecie[indiceEspecie] = std::next(itLista);
            } else if (eraUltimo) {
                ultimoPorEspecie[indiceEspecie] = std::prev(itLista);
            }
        }

        const Vetor posicao = ser->getPosicao();
        if (posicaoValida(posicao)) {
            const auto indice = indiceMatriz(posicao);
            Celula& celula = matriz[indice];
            if (auto* animal = dynamic_cast<Animal*>(ser)) {
                if (celula.animal == animal) celula.animal = nullptr;
            } else if (auto* vegetal = dynamic_cast<Vegetal*>(ser)) {
                if (celula.vegetal == vegetal) celula.vegetal = nullptr;
            }
        }

        const auto especie = static_cast<std::size_t>(ser->getEspecie());
        if (especie < quantidadePorEspecie.size() &&
            quantidadePorEspecie[especie] > 0) {
            --quantidadePorEspecie[especie];
        }

        recemNascidos.erase(ser);
        if (auto* animal = dynamic_cast<Animal*>(ser)) {
            tentaramReproduzir.erase(animal);
        }
        iteradoresPorSer.erase(ser);
    }

    void GerenciadorSimulacao::registrarMovimento(SerVivo& ser, Vetor origem) {
        const Vetor destino = ser.getPosicao();
        if (origem == destino || !posicaoValida(origem) ||
            !posicaoValida(destino)) return;

        const auto indiceOrigem = indiceMatriz(origem);
        const auto indiceDestino = indiceMatriz(destino);
        if (auto* animal = dynamic_cast<Animal*>(&ser)) {
            Celula& origemCelula = matriz[indiceOrigem];
            Celula& destinoCelula = matriz[indiceDestino];
            if (origemCelula.animal == animal && destinoCelula.animal == nullptr) {
                origemCelula.animal = nullptr;
                destinoCelula.animal = animal;
            }
        }
    }

    void GerenciadorSimulacao::limpar() {

        recemNascidos.clear();
        tentaramReproduzir.clear();
        seresVivos.clear();
        iteradoresPorSer.clear();
        std::fill(matriz.begin(), matriz.end(), Celula{});
        quantidadePorEspecie.fill(0);
        especiePresente.fill(false);
        emTurno = false;
        eventos.clear();

        turno = 0;

    }


    std::string
    GerenciadorSimulacao::renderizarMapa() const {

        std::ostringstream mapa;

        for (int y = 0; y < altura; y++) {

            for (int x = 0; x < largura; x++) {

                const SerVivo* ser = matriz[
                    static_cast<std::size_t>(y) * static_cast<std::size_t>(largura) +
                    static_cast<std::size_t>(x)
                ].visivel();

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
        const int xmin = centro.getX() - std::min(raio, centro.getX());
        const int xmax = centro.getX() + std::min(raio, largura - 1 - centro.getX());
        const int ymin = centro.getY() - std::min(raio, centro.getY());
        const int ymax = centro.getY() + std::min(raio, altura - 1 - centro.getY());
        for (int y = ymin; y <= ymax; ++y) {
            for (int x = xmin; x <= xmax; ++x) {
                const Vetor posicao(x, y);
                const Celula& celula = matriz[indiceMatriz(posicao)];
                if (posicao != centro && !celula.animal && !celula.vegetal)
                    posicoes.push_back(posicao);
            }
        }
        return posicoes;
    }

    std::vector<Vetor> GerenciadorSimulacao::buscarPosicoesSemAnimal(Vetor centro, int raio) const {
        std::vector<Vetor> posicoes;
        if (raio <= 0 || !posicaoValida(centro)) return posicoes;
        const int xmin = centro.getX() - std::min(raio, centro.getX());
        const int xmax = centro.getX() + std::min(raio, largura - 1 - centro.getX());
        const int ymin = centro.getY() - std::min(raio, centro.getY());
        const int ymax = centro.getY() + std::min(raio, altura - 1 - centro.getY());
        for (int y = ymin; y <= ymax; ++y) {
            for (int x = xmin; x <= xmax; ++x) {
                const Vetor posicao(x, y);
                if (posicao != centro && !matriz[indiceMatriz(posicao)].animal)
                    posicoes.push_back(posicao);
            }
        }
        return posicoes;
    }

    std::vector<Vetor> GerenciadorSimulacao::buscarPosicoesSemVegetal(Vetor centro, int raio) const {
        std::vector<Vetor> posicoes;
        if (raio <= 0 || !posicaoValida(centro)) return posicoes;
        const int xmin = centro.getX() - std::min(raio, centro.getX());
        const int xmax = centro.getX() + std::min(raio, largura - 1 - centro.getX());
        const int ymin = centro.getY() - std::min(raio, centro.getY());
        const int ymax = centro.getY() + std::min(raio, altura - 1 - centro.getY());
        for (int y = ymin; y <= ymax; ++y) {
            for (int x = xmin; x <= xmax; ++x) {
                const Vetor posicao(x, y);
                if (posicao != centro && !matriz[indiceMatriz(posicao)].vegetal)
                    posicoes.push_back(posicao);
            }
        }
        return posicoes;
    }

    std::vector<SerVivo*> GerenciadorSimulacao::buscarSeresVisiveis(const Animal& animal) {
        std::vector<SerVivo*> visiveis;
        percorrerCampoVisao(animal, [&visiveis](SerVivo* ser) {
            visiveis.push_back(ser);
        });
        return visiveis;
    }

    SerVivo* GerenciadorSimulacao::buscarPresaMaisProxima(const Animal& animal) {
        SerVivo* presa = nullptr;
        double menor = std::numeric_limits<double>::infinity();
        percorrerCampoVisao(animal, [&](SerVivo* ser) {
            if (!animal.ehPresa(ser->getEspecie())) return;
            if (ser->getEspecie() == Especie::PLANTA) {
                const Animal* ocupante = buscarAnimal(ser->getPosicao());
                if (ocupante && ocupante != &animal) return;
            }
            double d = distanciaQuadrada(animal.getPosicao(), ser->getPosicao());
            if (d < menor) { menor = d; presa = ser; }
        });
        return presa;
    }

    Animal* GerenciadorSimulacao::buscarPredadorMaisProximo(const Animal& animal) {
        Animal* predador = nullptr;
        double menor = std::numeric_limits<double>::infinity();
        percorrerCampoVisao(animal, [&](SerVivo* ser) {
            if (!animal.ehPredador(ser->getEspecie())) return;
            auto* candidato = dynamic_cast<Animal*>(ser);
            if (!candidato) return;
            double d = distanciaQuadrada(animal.getPosicao(), candidato->getPosicao());
            if (d < menor) { menor = d; predador = candidato; }
        });
        return predador;
    }

    Animal* GerenciadorSimulacao::buscarParceiroMaisProximo(const Animal& animal) {
        if (!animal.podeReproduzir() || recemNascidos.count(&animal) ||
            tentaramReproduzir.count(&animal)) return nullptr;
        Animal* parceiro = nullptr;
        double menor = std::numeric_limits<double>::infinity();
        percorrerCampoVisao(animal, [&](SerVivo* ser) {
            if (ser->getEspecie() != animal.getEspecie()) return;
            auto* candidato = dynamic_cast<Animal*>(ser);
            if (!candidato || !candidato->podeReproduzir() ||
                recemNascidos.count(candidato) || tentaramReproduzir.count(candidato)) return;
            double d = distanciaQuadrada(animal.getPosicao(), candidato->getPosicao());
            if (d < menor) { menor = d; parceiro = candidato; }
        });
        return parceiro;
    }

    bool GerenciadorSimulacao::moverAnimal(Animal& animal, Vetor direcao) {
        if (!animal.podeMovimentar() ||
            buscarSerVivo(animal.getPosicao()) != &animal ||
            std::find(DIRECOES.begin(), DIRECOES.end(), direcao) == DIRECOES.end())
            return false;
        Vetor destino = animal.getPosicao() + direcao;
        if (!posicaoValida(destino)) return false;
        if (auto* ocupante = buscarAnimal(destino))
            return tentarCaptura(animal, *ocupante);
        const Vetor origem = animal.getPosicao();
        if (!animal.movimentar(direcao)) return false;
        registrarMovimento(animal, origem);
        return true;
    }

    bool GerenciadorSimulacao::moverAleatoriamente(Animal& animal) {
        if (!animal.podeMovimentarAleatoriamente()) return false;
        auto posicoes = buscarPosicoesSemAnimal(animal.getPosicao());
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
            if (!posicaoValida(nova)) continue;
            auto* ocupante = buscarAnimal(nova);
            if (ocupante && !(nova == destino && animal.podeCacar() &&
                animal.ehPresa(ocupante->getEspecie()))) continue;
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


    bool GerenciadorSimulacao::sortear(double p) {
        return std::bernoulli_distribution(std::clamp(p, 0.0, 1.0))(gerador);
    }

    void GerenciadorSimulacao::definirSemente(std::uint32_t semente) {
        gerador.seed(semente);
    }

    void GerenciadorSimulacao::registrar(const std::string& evento) {
        eventos.push_back("Turno " + std::to_string(turno) + ": " + evento);
    }

    const std::vector<std::string>& GerenciadorSimulacao::getEventos() const {
        return eventos;
    }

    double GerenciadorSimulacao::calcularProbabilidadeFuga(
        const Animal& presa, const Animal& predador) const {
        double a = presa.getVelocidadeMaxima(), b = predador.getVelocidadeMaxima();
        return a+b > 0 ? a/(a+b) : 0.0;
    }

    bool GerenciadorSimulacao::tentarFuga(Animal& presa, const Animal& predador) {
        if (!predador.podeCacar() || !predador.podeMovimentar() ||
            !presa.ehPredador(predador.getEspecie()) ||
            buscarAnimal(presa.getPosicao()) != &presa ||
            buscarAnimal(predador.getPosicao()) != &predador) return false;
        Vetor d = presa.getPosicao() - predador.getPosicao();
        if (std::find(DIRECOES.begin(), DIRECOES.end(), d) == DIRECOES.end()) return false;
        return sortear(calcularProbabilidadeFuga(presa, predador));
    }

    bool GerenciadorSimulacao::tentarCaptura(Animal& predador, SerVivo& presa) {
        const bool mesmaCelula = presa.getPosicao() == predador.getPosicao();
        if (!predador.podeCacar() || (!mesmaCelula && !predador.podeMovimentar()) ||
            !predador.ehPresa(presa.getEspecie()) ||
            buscarAnimal(predador.getPosicao()) != &predador) return false;

        const bool planta = presa.getEspecie() == Especie::PLANTA;
        if (planta) {
            if (buscarVegetal(presa.getPosicao()) != &presa) return false;
            const Animal* ocupante = buscarAnimal(presa.getPosicao());
            if (ocupante && ocupante != &predador) return false;
        } else if (buscarAnimal(presa.getPosicao()) != &presa) {
            return false;
        }

        const Vetor deslocamento = presa.getPosicao() - predador.getPosicao();
        if (!mesmaCelula &&
            std::find(DIRECOES.begin(), DIRECOES.end(), deslocamento) == DIRECOES.end())
            return false;
        if (mesmaCelula && !planta) return false;

        if (auto* animal = dynamic_cast<Animal*>(&presa)) {
            if (tentarFuga(*animal, predador)) {
                predador.imobilizar();
                registrar("Fuga: " + presa.renderizar() + " escapou de " + predador.renderizar());
                return false;
            }
        }

        const auto descricao = predador.renderizar() + " capturou " + presa.renderizar();
        if (!predador.alimentar(presa)) return false;
        if (!removerSerVivo(presa)) return false;
        registrar(descricao);

        if (!mesmaCelula) {
            const Vetor origemPredador = predador.getPosicao();
            if (!predador.movimentar(deslocamento)) return false;
            registrarMovimento(predador, origemPredador);
        }
        return true;
    }

    bool GerenciadorSimulacao::cacar(Animal& predador) {
        while (predador.podeCacar() && predador.podeMovimentar()) {
            auto* presa = buscarPresaMaisProxima(predador);
            if (!presa) return false;
            const Vetor destino = presa->getPosicao();
            if (destino == predador.getPosicao())
                return tentarCaptura(predador, *presa);
            if (!moverEmDirecao(predador, destino)) return false;
            if (predador.getPosicao() == destino) {
                // O animal pode ocupar uma celula que ainda contem uma planta.
                // Na iteracao seguinte, a planta e consumida sem novo deslocamento.
                if (auto* planta = buscarVegetal(destino)) {
                    if (predador.ehPresa(planta->getEspecie())) return tentarCaptura(predador, *planta);
                }
                return true;
            }
        }
        return false;
    }

    bool GerenciadorSimulacao::fugir(Animal& animal) {
        bool moveu = false;
        while (animal.podeMovimentar()) {
            auto* predador = buscarPredadorMaisProximo(animal);
            if (!predador || !moverParaLonge(animal, predador->getPosicao())) break;
            moveu = true;
        }
        return moveu;
    }

    bool GerenciadorSimulacao::tentarReproducaoAnimal(Animal& a, Animal& b) {
        if (buscarAnimal(a.getPosicao()) != &a || buscarAnimal(b.getPosicao()) != &b ||
            !a.podeReproduzirCom(b) || recemNascidos.count(&a) || recemNascidos.count(&b) ||
            tentaramReproduzir.count(&a) || tentaramReproduzir.count(&b) ||
            buscarPredadorMaisProximo(a) || buscarPredadorMaisProximo(b)) return false;
        auto livres = buscarPosicoesSemAnimal(a.getPosicao());
        auto outras = buscarPosicoesSemAnimal(b.getPosicao());
        for (auto pos : outras)
            if (std::find(livres.begin(), livres.end(), pos) == livres.end()) livres.push_back(pos);
        if (livres.empty()) return false;
        if (emTurno) { tentaramReproduzir.insert(&a); tentaramReproduzir.insert(&b); }
        if (!sortear(std::min(a.getTaxaReproducao(), b.getTaxaReproducao()))) return false;
        std::shuffle(livres.begin(), livres.end(), gerador);
        auto filho = a.reproduzir(b, livres.front());
        auto* ptr = filho.get();
        if (!adicionarSerVivo(std::move(filho), a)) return false;
        registrar("Nascimento: " + ptr->renderizar());
        return true;
    }

    bool GerenciadorSimulacao::reproduzirAnimal(Animal& animal) {
        while (animal.podeReproduzir() && !buscarPredadorMaisProximo(animal)) {
            auto* parceiro = buscarParceiroMaisProximo(animal);
            if (!parceiro || buscarPredadorMaisProximo(*parceiro)) return false;
            if (animal.podeReproduzirCom(*parceiro)) return tentarReproducaoAnimal(animal, *parceiro);
            if (!animal.podeMovimentar() || !moverEmDirecao(animal, parceiro->getPosicao())) return false;
        }
        return false;
    }

    int GerenciadorSimulacao::reproduzirVegetal(Vegetal& vegetal) {
        if (buscarVegetal(vegetal.getPosicao()) != &vegetal || !vegetal.podeReproduzir() ||
            recemNascidos.count(&vegetal)) return 0;
        auto livres = buscarPosicoesSemVegetal(vegetal.getPosicao(), vegetal.getRaioDispersao());
        if (livres.empty() || !sortear(vegetal.getTaxaReproducao())) return 0;
        std::shuffle(livres.begin(), livres.end(), gerador);
        int limite = vegetal.calcularQuantidadeSementes(), total = 0;
        const SerVivo* anterior = &vegetal;
        for (auto pos : livres) {
            if (total >= limite) break;
            auto semente = vegetal.gerarSemente(pos);
            auto* ptr = semente.get();
            if (adicionarSerVivo(std::move(semente), *anterior)) {
                anterior = ptr;
                ++total;
            }
        }
        if (total) registrar("Sementes geradas: " + std::to_string(total));
        return total;
    }

    void GerenciadorSimulacao::agirAnimal(Animal& animal) {
        if (animal.estaImobilizado()) return;
        if (buscarPredadorMaisProximo(animal)) { fugir(animal); return; }
        if (animal.podeReproduzir() && !tentaramReproduzir.count(&animal) &&
            buscarParceiroMaisProximo(animal)) {
            if (reproduzirAnimal(animal)) return;
            if (buscarPredadorMaisProximo(animal)) { fugir(animal); return; }
        }
        if (animal.podeCacar() && buscarPresaMaisProxima(animal)) { cacar(animal); return; }
        while (moverAleatoriamente(animal)) {}
    }

    void GerenciadorSimulacao::executarTurno() {
        ++turno;
        emTurno = true;
        recemNascidos.clear();
        tentaramReproduzir.clear();
        // Preparar todos antes das acoes; remover mortes por fome imediatamente.
        for (auto it = seresVivos.begin(); it != seresVivos.end();) {
            auto nome = (*it)->renderizar();
            if (!(*it)->atualizar()) {
                registrar("Morte por falta de energia: " + nome);
                desregistrarSerVivo(it->get());
                it = seresVivos.erase(it);
            } else {
                ++it;
            }
        }
        // A acao pode apagar outros nos, mas nao o no do individuo ativo.
        // Avancar somente depois da acao evita guardar iterador de uma presa.
        for (auto it = seresVivos.begin(); it != seresVivos.end();) {
            auto* ser = it->get();
            if (!recemNascidos.count(ser)) {
                if (auto* animal = dynamic_cast<Animal*>(ser)) agirAnimal(*animal);
                else if (auto* vegetal = dynamic_cast<Vegetal*>(ser)) reproduzirVegetal(*vegetal);
            }
            if (ser->getEnergia() <= 0) {
                registrar("Morte por falta de energia: " + ser->renderizar());
                desregistrarSerVivo(ser);
                it = seresVivos.erase(it);
            } else {
                ++it;
            }
        }
        recemNascidos.clear();
        tentaramReproduzir.clear();
        emTurno = false;
    }

    std::size_t GerenciadorSimulacao::gerarPopulacaoAleatoria(Especie especie, std::size_t quantidade) {
        if (quantidade == 0) return 0;

        // Se a solicitacao pode preencher o mapa inteiro, nao e necessario
        // materializar um vetor de candidatos: insere as celulas livres durante
        // a varredura da matriz.
        if (quantidade >= matriz.size()) {
            std::size_t total = 0;
            for (int y = 0; y < altura; ++y) {
                for (int x = 0; x < largura; ++x) {
                    const auto indice = static_cast<std::size_t>(y) * largura + x;
                    const Celula& celula = matriz[indice];
                    const bool ocupado = especie == Especie::PLANTA
                        ? celula.vegetal != nullptr
                        : celula.animal != nullptr;
                    if (ocupado) continue;
                    const bool criado = especie == Especie::PLANTA
                        ? adicionarVegetal(Vetor(x, y))
                        : adicionarAnimal(especie, Vetor(x, y));
                    if (criado) ++total;
                }
            }
            return total;
        }

        // Amostragem sem reposicao por reservatorio: percorre o mapa uma vez,
        // mantendo memoria proporcional a quantidade solicitada (nao a area).
        const std::size_t limite = std::min(quantidade, matriz.size());
        std::vector<Vetor> livres;
        livres.reserve(limite);
        std::size_t celulasLivresVisitadas = 0;
        for (int y = 0; y < altura; ++y) {
            for (int x = 0; x < largura; ++x) {
                const auto indice = static_cast<std::size_t>(y) * largura + x;
                const Celula& celula = matriz[indice];
                const bool ocupado = especie == Especie::PLANTA
                    ? celula.vegetal != nullptr
                    : celula.animal != nullptr;
                if (ocupado) continue;

                ++celulasLivresVisitadas;
                const Vetor posicao(x, y);
                if (livres.size() < limite) {
                    livres.push_back(posicao);
                } else if (limite > 0) {
                    std::uniform_int_distribution<std::size_t> sorteio(
                        0, celulasLivresVisitadas - 1);
                    const std::size_t indice = sorteio(gerador);
                    if (indice < limite) livres[indice] = posicao;
                }
            }
        }

        std::size_t total = 0;
        for (auto pos : livres) {
            if (total >= quantidade) break;
            if (especie == Especie::PLANTA ? adicionarVegetal(pos) : adicionarAnimal(especie,pos)) ++total;
        }
        return total;
    }

    bool GerenciadorSimulacao::todosAnimaisMortos() const {
        return quantidadePorEspecie[static_cast<std::size_t>(Especie::RAPOSA)] == 0 &&
               quantidadePorEspecie[static_cast<std::size_t>(Especie::AGUIA)] == 0 &&
               quantidadePorEspecie[static_cast<std::size_t>(Especie::COBRA)] == 0 &&
               quantidadePorEspecie[static_cast<std::size_t>(Especie::GALINHA)] == 0 &&
               quantidadePorEspecie[static_cast<std::size_t>(Especie::COELHO)] == 0;
    }

    bool GerenciadorSimulacao::cadeiaAlimentarQuebrada() const {
        // Mantem a mesma regra do algoritmo original, usando contadores O(1).
        const auto presente = [this](Especie especie) {
            return quantidadePorEspecie[static_cast<std::size_t>(especie)] > 0;
        };
        if (presente(Especie::RAPOSA) &&
            !presente(Especie::GALINHA) && !presente(Especie::COELHO)) return true;
        if (presente(Especie::AGUIA) &&
            !presente(Especie::COBRA) && !presente(Especie::COELHO)) return true;
        if (presente(Especie::COBRA) &&
            !presente(Especie::GALINHA) && !presente(Especie::COELHO)) return true;
        if (presente(Especie::GALINHA) && !presente(Especie::PLANTA)) return true;
        if (presente(Especie::COELHO) && !presente(Especie::PLANTA)) return true;
        return false;
    }

    std::string GerenciadorSimulacao::motivoEncerramento(int limite, bool cadeia, bool extincao) const {
        if (limite > 0 && turno >= limite) return "Limite de turnos";
        if (extincao && todosAnimaisMortos()) return "Todos os animais morreram";
        if (cadeia && cadeiaAlimentarQuebrada()) return "Cadeia alimentar quebrada";
        return {};
    }
}
