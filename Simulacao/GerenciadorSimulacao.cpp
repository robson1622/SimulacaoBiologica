#include "GerenciadorSimulacao.hpp"

#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <utility>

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

}