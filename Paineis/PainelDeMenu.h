#ifndef PAINEL_DE_MENU_H
#define PAINEL_DE_MENU_H

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "Painel.h"
#include "Preset.h"
#include "PresetDAO.h"
#include "Terminal.h"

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

private:
    static constexpr int VOLTAR = -1;
    static constexpr const char* DIR_LOGS = "logs";

    Acao ultimaAcao = Acao::NENHUMA;
    std::string mensagem;          // aviso mostrado uma vez no proximo desenho
    PresetDAOTxt presetDAO;

public:
    PainelDeMenu(uint32_t largura, uint32_t altura) : Painel(largura, altura) {}

    void executar(Preset& preset) override {
        ultimaAcao = Acao::NENHUMA;
        int sel = 0;
        while (ultimaAcao == Acao::NENHUMA) {
            sel = escolher("MENU", {"Nova Simulacao", "Carregar Preset", "Visualizar Logs", "Sair"}, sel);
            switch (sel) {
                case 0: if (menuNovaSimulacao(preset)) ultimaAcao = Acao::INICIAR_SIMULACAO; break;
                case 1: if (pedirNomePreset(preset))   ultimaAcao = Acao::CARREGAR_PRESET;   break;
                case 2: menuLogs(); break;
                default: ultimaAcao = Acao::SAIR; break;   // "Sair" ou ESC
            }
        }
    }

    Acao getUltimaAcao() const { return ultimaAcao; }
    void setMensagem(const std::string& m) { mensagem = m; }

private:
    // Desenha uma lista, navega com setas/W/S. Devolve o indice ou VOLTAR (ESC).
    int escolher(const std::string& titulo, const std::vector<std::string>& itens, int sel) {
        const int total = static_cast<int>(itens.size());
        while (true) {
            Terminal::limparTela();
            std::cout << "==== " << titulo << " ====\n\n";
            for (int i = 0; i < total; ++i)
                std::cout << (i == sel ? ">> " : "   ") << itens[i] << "\n";
            if (!mensagem.empty()) std::cout << "\n* " << mensagem << "\n";
            std::cout << "\nSetas (ou W/S) + Enter | ESC volta\n" << std::flush;

            auto tecla = Terminal::lerTecla();
            mensagem.clear();
            switch (tecla) {
                case Terminal::Tecla::CIMA:  sel = (sel - 1 + total) % total; break;
                case Terminal::Tecla::BAIXO: sel = (sel + 1) % total; break;
                case Terminal::Tecla::ENTER: return sel;
                case Terminal::Tecla::ESC:   return VOLTAR;
                default: break;
            }
        }
    }

    static std::string lerLinha(const std::string& prompt) {
        std::cout << prompt << std::flush;
        std::string s;
        if (!std::getline(std::cin, s)) return "";
        return s;
    }

    void editarInteiro(const std::string& rotulo, int& valor, int min, int max) {
        Terminal::limparTela();
        std::cout << rotulo << " [" << min << ".." << max << "] (atual: " << valor
                  << ", vazio mantem)\n";
        std::string s = lerLinha("> ");
        if (s.empty()) return;
        try {
            size_t pos = 0;
            int v = std::stoi(s, &pos);
            if (pos != s.size()) throw std::invalid_argument("lixo");
            if (v < min || v > max) { mensagem = "Valor fora do intervalo."; return; }
            valor = v;
        } catch (...) {
            mensagem = "Valor invalido.";
        }
    }

    // ---- Nova Simulacao -------------------------------------------------
    bool menuNovaSimulacao(Preset& p) {
        int sel = 0;
        while (true) {
            sel = escolher("NOVA SIMULACAO", {
                "Tamanho da janela: " + std::to_string(p.tamanhoJanela) + " x " + std::to_string(p.tamanhoJanela),
                "Configuracao de Preset >",
                "Iniciar simulacao",
                "Voltar"}, sel);
            switch (sel) {
                case 0:
                    editarInteiro("Tamanho da janela (lado do quadrado)", p.tamanhoJanela,
                                  Preset::JANELA_MIN, Preset::JANELA_MAX);
                    break;
                case 1: menuPreset(p); break;
                case 2: {
                    std::string erro;
                    if (p.validar(erro)) return true;
                    mensagem = erro;
                    break;
                }
                default: return false;   // "Voltar" ou ESC
            }
        }
    }

    void menuPreset(Preset& p) {
        int sel = 0;
        while (true) {
            sel = escolher("CONFIGURACAO DE PRESET", {
                "Quantidade de seres vivos: " + std::to_string(p.quantidadeSeres),
                "Numero maximo de iteracoes: " + std::to_string(p.quantidadeIteracoes),
                std::string("Parar se uma cadeia quebrar: ") + (p.pararSeCadeiaQuebrar ? "[x]" : "[ ]"),
                std::string("Parar se todos os animais morrerem: [x] (sempre ativo)"),
                "Salvar preset em arquivo",
                "Voltar"}, sel);
            switch (sel) {
                case 0:
                    editarInteiro("Quantidade de seres vivos", p.quantidadeSeres, 1,
                                  p.tamanhoJanela * p.tamanhoJanela);
                    break;
                case 1:
                    editarInteiro("Numero maximo de iteracoes", p.quantidadeIteracoes, 1,
                                  Preset::ITERACOES_MAX);
                    break;
                case 2: p.pararSeCadeiaQuebrar = !p.pararSeCadeiaQuebrar; break;
                case 3: mensagem = "Esta regra esta sempre ativa."; break;
                case 4: {
                    Terminal::limparTela();
                    std::string nome = lerLinha("Nome do arquivo para salvar (vazio cancela): ");
                    if (nome.empty()) break;
                    std::string erro;
                    mensagem = presetDAO.salvar(nome, p, erro) ? "Preset salvo em presets/." : "Erro: " + erro;
                    break;
                }
                default: return;
            }
        }
    }

    // ---- Carregar Preset ------------------------------------------------
    // So coleta o nome; quem carrega de fato e o GerenciadorDePaineis
    // (estado CARREGANDO_PRESET).
    bool pedirNomePreset(Preset& p) {
        namespace fs = std::filesystem;
        Terminal::limparTela();
        std::cout << "==== CARREGAR PRESET ====\n\n";
        std::error_code ec;
        if (fs::is_directory("presets", ec)) {
            std::cout << "Presets em presets/:\n";
            std::vector<std::string> nomes;
            for (auto& e : fs::directory_iterator("presets", ec))
                if (e.is_regular_file(ec)) nomes.push_back(e.path().filename().string());
            std::sort(nomes.begin(), nomes.end());
            for (auto& n : nomes) std::cout << "  " << n << "\n";
            std::cout << "\n";
        }
        std::string nome = lerLinha("Nome do arquivo (vazio volta): ");
        if (nome.empty()) return false;
        p.nomePreset = nome;
        return true;
    }

    // ---- Logs -----------------------------------------------------------
    void menuLogs() {
        namespace fs = std::filesystem;
        std::vector<fs::path> arquivos;
        std::error_code ec;
        if (fs::is_directory(DIR_LOGS, ec))
            for (auto& e : fs::directory_iterator(DIR_LOGS, ec))
                if (e.is_regular_file(ec)) arquivos.push_back(e.path());
        std::sort(arquivos.begin(), arquivos.end());

        if (arquivos.empty()) {
            mensagem = std::string("Nenhum log encontrado em ") + DIR_LOGS + "/";
            return;
        }
        std::vector<std::string> itens;
        for (auto& a : arquivos) itens.push_back(a.filename().string());
        itens.push_back("Voltar");

        int sel = 0;
        while (true) {
            sel = escolher("LOGS", itens, sel);
            if (sel == VOLTAR || sel == static_cast<int>(itens.size()) - 1) return;
            visualizarLog(arquivos[sel]);
        }
    }

    void visualizarLog(const std::filesystem::path& caminho) {
        std::ifstream f(caminho);
        std::vector<std::string> linhas;
        for (std::string l; std::getline(f, l);) linhas.push_back(l);

        const size_t pag = altura > 10 ? altura - 6 : 5;
        size_t ini = 0;
        while (true) {
            const size_t fim = std::min(ini + pag, linhas.size());
            Terminal::limparTela();
            std::cout << "==== LOG: " << caminho.filename().string() << " ====\n\n";
            if (linhas.empty()) std::cout << "(log vazio)\n";
            for (size_t i = ini; i < fim; ++i) std::cout << linhas[i] << "\n";
            std::cout << "\n[" << (linhas.empty() ? 0 : ini + 1) << "-" << fim << " de "
                      << linhas.size() << "]  CIMA/BAIXO: pagina | ESC: voltar\n" << std::flush;

            switch (Terminal::lerTecla()) {
                case Terminal::Tecla::BAIXO: case Terminal::Tecla::ENTER:
                case Terminal::Tecla::ESPACO: case Terminal::Tecla::DIREITA:
                    if (fim < linhas.size()) ini += pag;
                    break;
                case Terminal::Tecla::CIMA: case Terminal::Tecla::ESQUERDA:
                    ini = ini >= pag ? ini - pag : 0;
                    break;
                case Terminal::Tecla::ESC: return;
                default: break;
            }
        }
    }
};

} // namespace Paineis
#endif
