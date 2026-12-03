#ifndef PRESET_DAO_H
#define PRESET_DAO_H

#include <filesystem>
#include <fstream>
#include <string>
#include "Preset.h"

// Padrao DAO (requisito 13): o resto do sistema so conhece esta interface.
// Para banco relacional, basta criar PresetDAOSqlite : PresetDAO.
class PresetDAO {
public:
    virtual ~PresetDAO() = default;
    virtual bool carregar(const std::string& nome, Preset& out, std::string& erro) = 0;
    virtual bool salvar(const std::string& nome, const Preset& p, std::string& erro) = 0;
};

// Formato texto, uma chave=valor por linha. Ex.:
//   tamanhoJanela=20
//   quantidadeSeres=30
//   quantidadeIteracoes=200
//   pararSeCadeiaQuebrar=1
class PresetDAOTxt : public PresetDAO {
    static constexpr const char* DIR = "presets";

    static std::string trim(const std::string& s) {
        const char* esp = " \t\r\n";
        auto a = s.find_first_not_of(esp);
        if (a == std::string::npos) return "";
        return s.substr(a, s.find_last_not_of(esp) - a + 1);
    }

    // Aceita: nome | presets/nome | nome.txt | presets/nome.txt
    static bool localizar(const std::string& nome, std::filesystem::path& out) {
        namespace fs = std::filesystem;
        const fs::path candidatos[] = {
            fs::path(nome), fs::path(DIR) / nome,
            fs::path(nome + ".txt"), fs::path(DIR) / (nome + ".txt")
        };
        std::error_code ec;
        for (const auto& c : candidatos)
            if (fs::is_regular_file(c, ec)) { out = c; return true; }
        return false;
    }

public:
    bool carregar(const std::string& nome, Preset& out, std::string& erro) override {
        std::filesystem::path caminho;
        if (nome.empty() || !localizar(nome, caminho)) {
            erro = "arquivo '" + nome + "' nao encontrado";
            return false;
        }
        std::ifstream f(caminho);
        if (!f) { erro = "nao foi possivel abrir " + caminho.string(); return false; }

        Preset p;
        std::string linha;
        int n = 0;
        while (std::getline(f, linha)) {
            ++n;
            linha = trim(linha);
            if (linha.empty() || linha[0] == '#') continue;
            auto eq = linha.find('=');
            if (eq == std::string::npos) { erro = "linha " + std::to_string(n) + " invalida"; return false; }
            std::string chave = trim(linha.substr(0, eq)), valor = trim(linha.substr(eq + 1));
            try {
                if      (chave == "tamanhoJanela")        p.tamanhoJanela = std::stoi(valor);
                else if (chave == "quantidadeSeres")      p.quantidadeSeres = std::stoi(valor);
                else if (chave == "quantidadeIteracoes")  p.quantidadeIteracoes = std::stoi(valor);
                else if (chave == "pararSeCadeiaQuebrar") p.pararSeCadeiaQuebrar = (valor == "1" || valor == "true");
                else { erro = "chave desconhecida '" + chave + "' (linha " + std::to_string(n) + ")"; return false; }
            } catch (...) {
                erro = "valor invalido na linha " + std::to_string(n);
                return false;
            }
        }
        if (!p.validar(erro)) return false;
        p.nomePreset = nome;
        out = p;
        return true;
    }

    bool salvar(const std::string& nome, const Preset& p, std::string& erro) override {
        namespace fs = std::filesystem;
        std::string arq = fs::path(nome).filename().string();   // evita sair da pasta
        if (arq.empty()) { erro = "nome vazio"; return false; }
        if (fs::path(arq).extension() != ".txt") arq += ".txt";

        std::error_code ec;
        fs::create_directories(DIR, ec);
        std::ofstream f(fs::path(DIR) / arq);
        if (!f) { erro = "nao foi possivel escrever em " + std::string(DIR) + "/" + arq; return false; }
        f << "tamanhoJanela=" << p.tamanhoJanela << "\n"
          << "quantidadeSeres=" << p.quantidadeSeres << "\n"
          << "quantidadeIteracoes=" << p.quantidadeIteracoes << "\n"
          << "pararSeCadeiaQuebrar=" << (p.pararSeCadeiaQuebrar ? 1 : 0) << "\n";
        return true;
    }
};
#endif
