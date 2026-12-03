#ifndef PAINEL_DE_MENU_H
#define PAINEL_DE_MENU_H

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

#include "Painel.h"
#include "../Preset.hpp"
#include "../Persistencia/PresetDAO.hpp"

namespace Paineis {

// Navegacao:
//   Menu principal
//   |- Nova Simulacao
//   |   |- Tamanho da janela (quadrado)
//   |   |- Configuracao de Preset (seres, iteracoes, cadeia, salvar)
//   |   '- Iniciar simulacao
//   |- Carregar Preset  -> nome do arquivo
//   |- Visualizar Logs  -> lista -> visualiza no terminal
//   '- Sair
// ESC volta um nivel (no menu principal, sai).
class PainelDeMenu : public Painel {
public:
    enum class Acao { NENHUMA, INICIAR_SIMULACAO, CARREGAR_PRESET, SAIR };

    PainelDeMenu(uint32_t largura, uint32_t altura);

    void executar(Preset& preset) override;

    Acao getUltimaAcao() const;
    void setMensagem(const std::string& m);

private:
    static constexpr int VOLTAR = -1;
    static constexpr const char* DIR_LOGS = "logs";

    Acao ultimaAcao = Acao::NENHUMA;
    std::string mensagem;
    PresetDAOTxt presetDAO;

    int escolher(const std::string& titulo, const std::vector<std::string>& itens, int sel);

    static std::string lerLinha(const std::string& prompt);
    void editarInteiro(const std::string& rotulo, int& valor, int min, int max);

    bool menuNovaSimulacao(Preset& p);
    void menuPreset(Preset& p);
    bool pedirNomePreset(Preset& p);
    void menuLogs();
    void visualizarLog(const std::filesystem::path& caminho);
};

} // namespace Paineis
#endif