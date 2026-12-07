#ifndef PAINEL_DE_MENU_H
#define PAINEL_DE_MENU_H

#include "../Preset.hpp"
#include "../Persistencia/ModelosPersistencia.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace Paineis {

void limparTela();
void dimenssionarTela(int largura, int altura);

// Camada de apresentacao/entrada dos menus. Nao acessa DAOs diretamente:
// recebe os dados preparados por GerenciadorDePaineis/GerenciadorDePersistencia.
class PainelDeMenu {
public:
    int mostrarMenuPrincipal();
    int mostrarMenuOrigemPreset();

    void configurarPreset(Preset& preset);
    bool confirmarPreset(Preset& preset);

    // Retorna uma opcao de 1 a N; zero cancela/volta.
    int selecionarItem(const std::string& titulo,
                       const std::vector<std::string>& itens);
    int selecionarExecucao(const std::vector<Persistencia::ResumoExecucao>& execucoes);

    void exibirCatalogos(const std::vector<std::string>& presetsTxt,
                         const std::vector<std::string>& presetsSqlite,
                         const std::vector<Persistencia::ResumoExecucao>& execucoes);
    void exibirDetalhes(const Persistencia::DetalhesExecucao& detalhes);
    void exibirLogs(const std::vector<std::string>& eventos);
    void exibirResumoFinal(const std::string& motivo,
                           const std::string& diretorio,
                           int idExecucao,
                           std::size_t animais,
                           std::size_t vegetais,
                           std::size_t eventos);
    void aguardarEnter(const std::string& mensagem = "Pressione ENTER para continuar.");

    static int lerInteiro(const std::string& mensagem, int valorPadrao);
    static std::string lerTexto(const std::string& mensagem,
                                const std::string& valorPadrao);
    static bool lerBooleano(const std::string& mensagem, bool valorPadrao);
};

} // namespace Paineis

#endif
