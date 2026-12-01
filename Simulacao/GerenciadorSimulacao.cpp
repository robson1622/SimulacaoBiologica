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

        return std::count_if(
            seresVivos.begin(),
            seresVivos.end(),
            [especie](const auto& ser) {

                return ser->getEspecie() == especie;

            }
        );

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

    bool GerenciadorSimulacao::posicaoLivre(Vetor posicao) const {

        return posicaoValida(posicao) && buscarSerVivo(posicao) == nullptr;

    }

    SerVivo* GerenciadorSimulacao::buscarSerVivo(Vetor posicao) {

        for (auto& ser : seresVivos) {
            if (ser->getPosicao() == posicao) {
                return ser.get();
            }
        }
        return nullptr;
    }

    const SerVivo*GerenciadorSimulacao::buscarSerVivo(Vetor posicao) const {
        for (const auto& ser : seresVivos) {
            if (ser->getPosicao() == posicao) {
                return ser.get();
            }
        }
        return nullptr;
    }

    bool GerenciadorSimulacao::adicionarSerVivo(std::unique_ptr<SerVivo> ser) {
        if (!ser || ser->getEnergia() <= 0 || !posicaoLivre(ser->getPosicao()))
            return false;
        auto it = std::find_if(seresVivos.begin(), seresVivos.end(),
            [&ser](const auto& outro) {
                return static_cast<int>(outro->getEspecie()) >
                       static_cast<int>(ser->getEspecie());
            });
        seresVivos.insert(it, std::move(ser));
        return true;
    }

    bool GerenciadorSimulacao::adicionarSerVivo(std::unique_ptr<SerVivo> ser, const SerVivo& progenitor) {
        if (!ser || ser->getEnergia() <= 0 || !posicaoLivre(ser->getPosicao())) {
            return false;
        }

        auto it = std::find_if(
            seresVivos.begin(),
            seresVivos.end(),
            [&progenitor](const auto& elemento) {
                return elemento.get() == &progenitor;
            }
        );

        if (it == seresVivos.end()) {
            return false;
        }

        auto inserido = seresVivos.insert(
            std::next(it),
            std::move(ser)
        );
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

        auto it = std::find_if(
            seresVivos.begin(),
            seresVivos.end(),
        
            [&ser](const auto& elemento) {
                return elemento.get() == &ser;
            }
        );
    
        if (it == seresVivos.end()) {
            return false;
        }
    
        recemNascidos.erase(it->get());
    
        if (auto* animal = dynamic_cast<Animal*>(it->get())) {
            tentaramReproduzir.erase(animal);
        }
    
        seresVivos.erase(it);
    
        return true;
    }

    void GerenciadorSimulacao::limpar() {

        recemNascidos.clear();
        tentaramReproduzir.clear();
        seresVivos.clear();
        emTurno = false;
        eventos.clear();

        turno = 0;

    }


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
        if (buscarSerVivo(animal.getPosicao()) != &animal) return visiveis;
        for (auto& ser : seresVivos) {
            if (ser.get() != &animal &&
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
        if (!animal.podeReproduzir() || recemNascidos.count(&animal) ||
            tentaramReproduzir.count(&animal)) return nullptr;
        Animal* parceiro = nullptr;
        double menor = std::numeric_limits<double>::infinity();
        for (auto* ser : buscarSeresVisiveis(animal)) {
            if (ser->getEspecie() != animal.getEspecie()) continue;
            auto* candidato = dynamic_cast<Animal*>(ser);
            if (!candidato || !candidato->podeReproduzir() ||
                recemNascidos.count(candidato) || tentaramReproduzir.count(candidato)) continue;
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
        if (!posicaoValida(destino)) return false;
        if (auto* ocupante = buscarSerVivo(destino))
            return tentarCaptura(animal, *ocupante);
        return animal.movimentar(direcao);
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
            if (!posicaoValida(nova)) continue;
            auto* ocupante = buscarSerVivo(nova);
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
            buscarSerVivo(presa.getPosicao()) != &presa ||
            buscarSerVivo(predador.getPosicao()) != &predador) return false;
        Vetor d = presa.getPosicao() - predador.getPosicao();
        if (std::find(DIRECOES.begin(), DIRECOES.end(), d) == DIRECOES.end()) return false;
        return sortear(calcularProbabilidadeFuga(presa, predador));
    }

    bool GerenciadorSimulacao::tentarCaptura(Animal& predador, SerVivo& presa) {
        if (!predador.podeCacar() || !predador.podeMovimentar() ||
            !predador.ehPresa(presa.getEspecie()) ||
            buscarSerVivo(predador.getPosicao()) != &predador ||
            buscarSerVivo(presa.getPosicao()) != &presa) return false;
        Vetor d = presa.getPosicao() - predador.getPosicao();
        if (std::find(DIRECOES.begin(), DIRECOES.end(), d) == DIRECOES.end()) return false;
        if (auto* animal = dynamic_cast<Animal*>(&presa)) {
            if (tentarFuga(*animal, predador)) {
                predador.imobilizar();
                registrar("Fuga: " + presa.renderizar() + " escapou de " + predador.renderizar());
                return false;
            }
        }
        auto descricao = predador.renderizar() + " capturou " + presa.renderizar();
        if (!predador.alimentar(presa)) return false;
        registrar(descricao);
        if (!removerSerVivo(presa)) return false;
        return predador.movimentar(d);
    }

    bool GerenciadorSimulacao::cacar(Animal& predador) {
        while (predador.podeCacar() && predador.podeMovimentar()) {
            auto* presa = buscarPresaMaisProxima(predador);
            if (!presa) return false;
            const Vetor destino = presa->getPosicao();
            if (!moverEmDirecao(predador, destino)) return false;
            if (predador.getPosicao() == destino) return true;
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
        if (buscarSerVivo(a.getPosicao()) != &a || buscarSerVivo(b.getPosicao()) != &b ||
            !a.podeReproduzirCom(b) || recemNascidos.count(&a) || recemNascidos.count(&b) ||
            tentaramReproduzir.count(&a) || tentaramReproduzir.count(&b) ||
            buscarPredadorMaisProximo(a) || buscarPredadorMaisProximo(b)) return false;
        auto livres = buscarPosicoesLivres(a.getPosicao());
        auto outras = buscarPosicoesLivres(b.getPosicao());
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
        if (buscarSerVivo(vegetal.getPosicao()) != &vegetal || !vegetal.podeReproduzir() ||
            recemNascidos.count(&vegetal)) return 0;
        auto livres = buscarPosicoesLivres(vegetal.getPosicao(), vegetal.getRaioDispersao());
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
                recemNascidos.erase(ser);
                if (auto* animal = dynamic_cast<Animal*>(ser)) {
                    tentaramReproduzir.erase(animal);
                }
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
        std::vector<Vetor> livres;
        for (int y=0; y<altura; ++y) for (int x=0; x<largura; ++x)
            if (posicaoLivre(Vetor(x,y))) livres.emplace_back(x,y);
        std::shuffle(livres.begin(), livres.end(), gerador);
        std::size_t total = 0;
        for (auto pos : livres) {
            if (total >= quantidade) break;
            if (especie == Especie::PLANTA ? adicionarVegetal(pos) : adicionarAnimal(especie,pos)) ++total;
        }
        return total;
    }

    bool GerenciadorSimulacao::todosAnimaisMortos() const {
        for (const auto& ser : seresVivos)
            if (dynamic_cast<const Animal*>(ser.get())) return false;
        return true;
    }

    bool GerenciadorSimulacao::cadeiaAlimentarQuebrada() const {
        // Quebra: pelo menos uma especie animal presente perdeu todas as suas fontes de alimento.
        for (const auto& ser : seresVivos) {
            auto* animal = dynamic_cast<const Animal*>(ser.get());
            if (!animal) continue;
            bool alimento = false;
            for (const auto& outro : seresVivos)
                if (animal->ehPresa(outro->getEspecie())) { alimento = true; break; }
            if (!alimento) return true;
        }
        return false;
    }

    std::string GerenciadorSimulacao::motivoEncerramento(int limite, bool cadeia, bool extincao) const {
        if (limite > 0 && turno >= limite) return "Limite de turnos";
        if (extincao && todosAnimaisMortos()) return "Todos os animais morreram";
        if (cadeia && cadeiaAlimentarQuebrada()) return "Cadeia alimentar quebrada";
        return {};
    }
}
