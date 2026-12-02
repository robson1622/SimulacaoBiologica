#include "PresetDaoTxt.hpp"

#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <filesystem>
#include <limits>
#include <unordered_set>
#include <charconv>

namespace Persistencia {

namespace {

    const std::string CABECALHO =
        "id;nome;largura;altura;limiteTurnos;"
        "raposas;aguias;cobras;galinhas;coelhos;"
        "plantas;encerrarPorExtincao;"
        "encerrarPorCadeiaQuebrada;"
        "modoAutomatico;intervaloTurnosMs";

    // Converte uma string em inteiro.
    // Rejeita caracteres adicionais e overflow.

    int converterInteiro(const std::string& texto) {

        int valor = 0;

        auto resultado = std::from_chars(
            texto.data(),
            texto.data() + texto.size(),
            valor
        );

        if (resultado.ec != std::errc() ||
            resultado.ptr !=
                texto.data() + texto.size()) {

            throw std::runtime_error(
                "Valor inteiro invalido: " + texto
            );
        }

        return valor;
    }

    // Aceita exclusivamente 0 ou 1.

    bool converterBooleano(const std::string& texto) {

        if (texto == "0") {
            return false;
        }

        if (texto == "1") {
            return true;
        }

        throw std::runtime_error(
            "Valor booleano invalido: " + texto
        );
    }

}

// ==================================================
// CONSTRUTOR
// ==================================================

PresetDaoTxt::PresetDaoTxt(
    const std::string& caminhoArquivo
)
    : caminhoArquivo(caminhoArquivo)
{
}

// ==================================================
// SERIALIZACAO
// ==================================================

std::string PresetDaoTxt::serializar(
    int id,
    const Preset& preset
) const {

    if (id <= 0 || !preset.validar()) {

        throw std::runtime_error(
            "Preset invalido"
        );
    }

    std::ostringstream linha;

    linha
        << id << ";"
        << preset.getNome() << ";"
        << preset.getLargura() << ";"
        << preset.getAltura() << ";"
        << preset.getLimiteTurnos() << ";"
        << preset.getQuantidadeRaposas() << ";"
        << preset.getQuantidadeAguias() << ";"
        << preset.getQuantidadeCobras() << ";"
        << preset.getQuantidadeGalinhas() << ";"
        << preset.getQuantidadeCoelhos() << ";"
        << preset.getQuantidadePlantas() << ";"
        << preset.getEncerrarPorExtincao() << ";"
        << preset.getEncerrarPorCadeiaQuebrada() << ";"
        << preset.getModoAutomatico() << ";"
        << preset.getIntervaloTurnosMs();

    return linha.str();
}

// ==================================================
// DESSERIALIZACAO
// ==================================================

PresetDaoTxt::Registro PresetDaoTxt::desserializar(
    const std::string& linha
) const {

    std::vector<std::string> campos;

    std::istringstream entrada(linha);

    std::string campo;

    // Separa os campos pelo caractere ';'.

    while (std::getline(entrada, campo, ';')) {

        campos.push_back(campo);
    }

    // Preserva um eventual campo vazio no final.

    if (!linha.empty() && linha.back() == ';') {

        campos.emplace_back();
    }

    // Cada registro deve possuir 15 campos.

    if (campos.size() != 15) {

        throw std::runtime_error(
            "Quantidade de campos invalida: " + linha
        );
    }

    int id = converterInteiro(campos[0]);

    if (id <= 0) {

        throw std::runtime_error(
            "Identificador invalido"
        );
    }

    auto preset = std::make_unique<Preset>();

    // Configuracoes gerais

    preset->setNome(campos[1]);

    preset->setLargura(
        converterInteiro(campos[2])
    );

    preset->setAltura(
        converterInteiro(campos[3])
    );

    preset->setLimiteTurnos(
        converterInteiro(campos[4])
    );

    // Populacoes iniciais

    preset->setQuantidadeRaposas(
        converterInteiro(campos[5])
    );

    preset->setQuantidadeAguias(
        converterInteiro(campos[6])
    );

    preset->setQuantidadeCobras(
        converterInteiro(campos[7])
    );

    preset->setQuantidadeGalinhas(
        converterInteiro(campos[8])
    );

    preset->setQuantidadeCoelhos(
        converterInteiro(campos[9])
    );

    preset->setQuantidadePlantas(
        converterInteiro(campos[10])
    );

    // Condicoes de encerramento

    preset->setEncerrarPorExtincao(
        converterBooleano(campos[11])
    );

    preset->setEncerrarPorCadeiaQuebrada(
        converterBooleano(campos[12])
    );

    // Configuracoes de execucao

    preset->setModoAutomatico(
        converterBooleano(campos[13])
    );

    preset->setIntervaloTurnosMs(
        converterInteiro(campos[14])
    );

    // Valida a configuracao completa.

    if (!preset->validar()) {

        throw std::runtime_error(
            "Configuracao invalida: " +
            preset->getNome()
        );
    }

    return {id, std::move(preset)};
}

// ==================================================
// CARREGAMENTO DOS REGISTROS
// ==================================================

std::vector<PresetDaoTxt::Registro>
PresetDaoTxt::carregarRegistros() const {

    std::vector<Registro> registros;

    std::unordered_set<int> ids;

    std::ifstream arquivo(caminhoArquivo);

    if (!arquivo.is_open()) {

        if (!std::filesystem::exists(caminhoArquivo)) {

            return registros;
        }

        throw std::runtime_error(
            "Nao foi possivel abrir: " + caminhoArquivo
        );
    }

    std::string linha;

    bool primeiraLinha = true;

    int numeroLinha = 0;

    while (std::getline(arquivo, linha)) {

        ++numeroLinha;

        // Compatibilidade com arquivos CRLF.

        if (!linha.empty() && linha.back() == '\r') {

            linha.pop_back();
        }

        // Ignora linhas vazias.

        if (linha.empty()) {
            continue;
        }

        // Ignora comentarios iniciados por '#'.

        if (linha.front() == '#') {
            continue;
        }

        // O cabecalho e opcional.

        if (primeiraLinha) {

            primeiraLinha = false;

            if (linha == CABECALHO) {
                continue;
            }
        }

        try {

            auto registro = desserializar(linha);

            // Verifica identificadores duplicados.

            if (!ids.insert(registro.first).second) {

                throw std::runtime_error(
                    "Identificador duplicado"
                );
            }

            registros.push_back(
                std::move(registro)
            );

        } catch (const std::exception& erro) {

            throw std::runtime_error(
                caminhoArquivo +
                " - linha " +
                std::to_string(numeroLinha) +
                ": " +
                erro.what()
            );
        }
    }

    if (arquivo.bad() || !arquivo.eof()) {

        throw std::runtime_error(
            "Erro durante a leitura do arquivo"
        );
    }

    return registros;
}

// ==================================================
// GRAVACAO DOS REGISTROS
// ==================================================

bool PresetDaoTxt::gravarRegistros(
    const std::vector<Registro>& registros
) const {

    std::filesystem::path caminho(caminhoArquivo);

    std::error_code erro;

    // Cria os diretorios necessarios.

    if (!caminho.parent_path().empty()) {

        std::filesystem::create_directories(
            caminho.parent_path(),
            erro
        );

        if (erro) {
            return false;
        }
    }

    // Cria um arquivo temporario.

    std::string temporario =
        caminhoArquivo + ".tmp";

    std::ofstream arquivo(
        temporario,
        std::ios::trunc
    );

    if (!arquivo.is_open()) {

        return false;
    }

    // Escreve o cabecalho.

    arquivo << CABECALHO << '\n';

    // Escreve todos os registros.

    try {

        for (const auto& registro : registros) {

            arquivo << serializar(
                registro.first,
                *registro.second
            ) << '\n';
        }

    } catch (const std::exception&) {

        arquivo.close();

        std::filesystem::remove(
            temporario,
            erro
        );

        return false;
    }

    arquivo.close();

    // Verifica falhas de escrita.

    if (!arquivo) {

        std::filesystem::remove(
            temporario,
            erro
        );

        return false;
    }

    // Substitui o arquivo original.

    std::filesystem::rename(
        temporario,
        caminhoArquivo,
        erro
    );

    if (erro) {

        std::filesystem::remove(
            temporario,
            erro
        );

        return false;
    }

    return true;
}

// ==================================================
// GERACAO DE IDENTIFICADOR
// ==================================================

int PresetDaoTxt::gerarId(
    const std::vector<Registro>& registros
) const {

    int maiorId = 0;

    for (const auto& registro : registros) {

        maiorId = std::max(
            maiorId,
            registro.first
        );
    }

    if (maiorId == std::numeric_limits<int>::max()) {

        throw std::overflow_error(
            "Limite de identificadores atingido"
        );
    }

    return maiorId + 1;
}

// ==================================================
// READ - LEITURA INDIVIDUAL
// ==================================================

std::unique_ptr<Preset>
PresetDaoTxt::read(int id) {

    auto registros = carregarRegistros();

    for (auto& registro : registros) {

        if (registro.first == id) {

            return std::move(registro.second);
        }
    }

    return nullptr;
}

// ==================================================
// READLIST - LEITURA DE TODOS OS PRESETS
// ==================================================

std::list<std::unique_ptr<Preset>>
PresetDaoTxt::readList() {

    auto registros = carregarRegistros();

    std::list<std::unique_ptr<Preset>> presets;

    for (auto& registro : registros) {

        presets.push_back(
            std::move(registro.second)
        );
    }

    return presets;
}

// ==================================================
// SAVE - SALVAMENTO DE UM NOVO PRESET
// ==================================================

bool PresetDaoTxt::save(
    const Preset& preset
) {

    if (!preset.validar()) {
        return false;
    }

    try {

        auto registros = carregarRegistros();

        int id = gerarId(registros);

        registros.push_back({
            id,
            std::make_unique<Preset>(preset)
        });

        return gravarRegistros(registros);

    } catch (const std::exception&) {

        return false;
    }
}

// ==================================================
// REMOVE - REMOCAO DE UM PRESET
// ==================================================

bool PresetDaoTxt::remove(int id) {

    try {

        auto registros = carregarRegistros();

        auto it = std::find_if(
            registros.begin(),
            registros.end(),

            [id](const Registro& registro) {

                return registro.first == id;
            }
        );

        if (it == registros.end()) {

            return false;
        }

        registros.erase(it);

        return gravarRegistros(registros);

    } catch (const std::exception&) {

        return false;
    }
}

// ==================================================
// UPDATE - ATUALIZACAO DE UM PRESET
// ==================================================

bool PresetDaoTxt::update(
    int id,
    const Preset& preset
) {

    if (!preset.validar()) {
        return false;
    }

    try {

        auto registros = carregarRegistros();

        for (auto& registro : registros) {

            if (registro.first == id) {

                registro.second =
                    std::make_unique<Preset>(preset);

                return gravarRegistros(registros);
            }
        }

        return false;

    } catch (const std::exception&) {

        return false;
    }
}

} // namespace Persistencia