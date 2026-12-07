#ifndef GERENCIADORPAINEIS_H
#define GERENCIADORPAINEIS_H

#include "PainelDeControle.h"
#include "PainelDeInformacoes.h"
#include "PainelDeMenu.h"
#include "PainelDeSimulacao.h"

#include "../Preset.hpp"
#include "../Simulacao/GerenciadorSimulacao.hpp"


#include <functional>
#include <memory>
#include <string>

namespace Persistencia { class GerenciadorDePersistencia; }

namespace Paineis {

struct ResultadoMenuPrincipal {
    std::unique_ptr<Preset> preset;
    bool sair = false;
};

// Orquestra os quatro paineis da arquitetura UML. Concentra interacao com o
// terminal, mas delega as regras biologicas e o acesso aos dados aos seus
// respectivos gerenciadores.
class GerenciadorDePaineis {
private:
    unsigned int largura = 0;
    unsigned int altura = 0;
    PainelDeControle pControle;
    PainelDeMenu pMenu;
    PainelDeInformacoes pInformacoes;
    PainelDeSimulacao pSimulacao;

    void atualizar(bool modoAutomatico);
    std::unique_ptr<Preset> selecionarPresetTxt(Persistencia::GerenciadorDePersistencia& persistencia);
    std::unique_ptr<Preset> selecionarPresetSqlite(Persistencia::GerenciadorDePersistencia& persistencia);
    bool confirmarEEditar(Preset& preset);

public:
    GerenciadorDePaineis() = default;

    void setGSimulacao(Simulacao::GerenciadorSimulacao* simulacao);
    ResultadoMenuPrincipal selecionarPreset(Persistencia::GerenciadorDePersistencia& catalogo);

    // Executa a interface de simulacao. O callback e chamado depois de cada
    // turno para que GerenciadorPrincipal coordene a persistencia incremental.
    std::string executarSimulacao(
        Simulacao::GerenciadorSimulacao& simulacao,
        const Preset& preset,
        const std::function<void()>& aposExecutarTurno
    );

    void exibirResumoFinal(const std::string& motivo,
                           const std::string& diretorio,
                           int idExecucao,
                           std::size_t animais,
                           std::size_t vegetais,
                           std::size_t eventos);
};

} // namespace Paineis

#endif
