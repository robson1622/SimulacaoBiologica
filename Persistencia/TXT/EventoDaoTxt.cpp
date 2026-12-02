#include "EventoDaoTxt.hpp"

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

    const std::string CABECALHO = "id;evento";

}

EventoDaoTxt::EventoDaoTxt(const std::string& caminhoArquivo) : caminhoArquivo(caminhoArquivo){}


bool EventoDaoTxt::eventoValido(const std::string& evento) const {
    if (evento.empty()) {
        return false;
    }

    // Cada evento ocupa uma unica linha.
    if (evento.find_first_of("\r\n") != std::string::npos) {
        return false;
    }

    if (evento.find('\0') != std::string::npos) {
        return false;
    }

    // Rejeita mensagens compostas apenas por espacos.
    if (evento.find_first_not_of(" \t") ==
        std::string::npos) {
        return false;
    }

    return true;
}

std::string EventoDaoTxt::serializar(const Registro& registro) const {
    if (registro.first <= 0 || !eventoValido(registro.second)) {
        throw std::runtime_error(
            "Registro de evento invalido"
        );
    }

    return std::to_string(registro.first)+ ";" + registro.second;
}

EventoDaoTxt::Registro
EventoDaoTxt::desserializar(const std::string& linha) const {
    auto separador = linha.find(';');
    if (separador == std::string::npos) {
        throw std::runtime_error(
            "Separador nao encontrado"
        );
    }

    std::string textoId =linha.substr(0, separador);
    std::string evento =linha.substr(separador + 1);

    int id = 0;

    auto resultado = std::from_chars(textoId.data(), textoId.data() + textoId.size(), id);

    if (resultado.ec != std::errc() || resultado.ptr != textoId.data() + textoId.size() || id <= 0) {
        throw std::runtime_error(
            "Identificador invalido"
        );
    }

    if (!eventoValido(evento)) {
        throw std::runtime_error(
            "Mensagem de evento invalida"
        );
    }

    return {id, evento};
}


std::vector<EventoDaoTxt::Registro>
EventoDaoTxt::carregarRegistros() const {
    std::vector<Registro> registros;
    std::unordered_set<int> ids;
    std::ifstream arquivo(caminhoArquivo);

    if (!arquivo.is_open()) {
        if (!std::filesystem::exists(caminhoArquivo)) {
            return registros;
        }

        throw std::runtime_error(
            "Nao foi possivel abrir: " +
            caminhoArquivo
        );
    }

    std::string linha;
    bool primeiraLinha = true;
    int numeroLinha = 0;

    while (std::getline(arquivo, linha)) {
        ++numeroLinha;
        if (!linha.empty() && linha.back() == '\r') {
            linha.pop_back();
        }

        if (linha.empty()) {
            continue;
        }

        if (primeiraLinha) {
            primeiraLinha = false;

            if (linha == CABECALHO) {
                continue;
            }
        }

        try {
            auto registro = desserializar(linha);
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
            "Erro durante a leitura dos eventos"
        );
    }

    return registros;
}

// ==================================================
// REESCRITA COMPLETA DO ARQUIVO
// ==================================================

bool EventoDaoTxt::gravarRegistros(
    const std::vector<Registro>& registros
) const {

    std::filesystem::path caminho(caminhoArquivo);

    std::error_code erro;

    if (!caminho.parent_path().empty()) {

        std::filesystem::create_directories(
            caminho.parent_path(),
            erro
        );

        if (erro) {
            return false;
        }
    }

    std::string temporario =
        caminhoArquivo + ".tmp";

    std::ofstream arquivo(
        temporario,
        std::ios::trunc
    );

    if (!arquivo.is_open()) {
        return false;
    }

    arquivo << CABECALHO << '\n';

    try {

        for (const auto& registro : registros) {

            arquivo << serializar(registro)
                    << '\n';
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

    if (!arquivo) {

        std::filesystem::remove(
            temporario,
            erro
        );

        return false;
    }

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
// GRAVACAO INCREMENTAL
// ==================================================

bool EventoDaoTxt::acrescentarRegistros(
    const std::vector<Registro>& registros
) const {

    if (registros.empty()) {
        return true;
    }

    // Serializa todo o lote antes de modificar
    // o arquivo.

    std::ostringstream conteudo;

    for (const auto& registro : registros) {

        conteudo << serializar(registro)
                 << '\n';
    }

    std::filesystem::path caminho(caminhoArquivo);

    std::error_code erro;

    if (!caminho.parent_path().empty()) {

        std::filesystem::create_directories(
            caminho.parent_path(),
            erro
        );

        if (erro) {
            return false;
        }
    }

    bool escreverCabecalho = true;

    bool adicionarQuebraLinha = false;

    if (std::filesystem::exists(caminhoArquivo)) {

        auto tamanho = std::filesystem::file_size(
            caminhoArquivo
        );

        escreverCabecalho = (tamanho == 0);

        // Verifica se o ultimo registro termina
        // com uma quebra de linha.

        if (tamanho > 0) {

            std::ifstream leitura(
                caminhoArquivo,
                std::ios::binary
            );

            if (!leitura.is_open()) {
                return false;
            }

            leitura.seekg(-1, std::ios::end);

            char ultimoCaractere;

            if (!leitura.get(ultimoCaractere)) {
                return false;
            }

            adicionarQuebraLinha =
                ultimoCaractere != '\n';
        }
    }

    std::ofstream arquivo(
        caminhoArquivo,
        std::ios::app
    );

    if (!arquivo.is_open()) {
        return false;
    }

    if (escreverCabecalho) {

        arquivo << CABECALHO << '\n';

    } else if (adicionarQuebraLinha) {

        arquivo << '\n';
    }

    arquivo << conteudo.str();

    arquivo.close();

    return static_cast<bool>(arquivo);
}

// ==================================================
// IDENTIFICADORES
// ==================================================

int EventoDaoTxt::obterMaiorId(
    const std::vector<Registro>& registros
) const {

    int maiorId = 0;

    for (const auto& registro : registros) {

        maiorId = std::max(
            maiorId,
            registro.first
        );
    }

    return maiorId;
}

// ==================================================
// READ
// ==================================================

std::unique_ptr<std::string>
EventoDaoTxt::read(int id) {

    auto registros = carregarRegistros();

    for (const auto& registro : registros) {

        if (registro.first == id) {

            return std::make_unique<std::string>(
                registro.second
            );
        }
    }

    return nullptr;
}

// ==================================================
// READLIST
// ==================================================

std::list<std::unique_ptr<std::string>>
EventoDaoTxt::readList() {

    auto registros = carregarRegistros();

    std::list<std::unique_ptr<std::string>> eventos;

    for (auto& registro : registros) {

        eventos.push_back(
            std::make_unique<std::string>(
                std::move(registro.second)
            )
        );
    }

    return eventos;
}

// ==================================================
// SAVE
// ==================================================

bool EventoDaoTxt::save(
    const std::string& evento
) {

    return saveList({evento});
}

// ==================================================
// SAVELIST
// ==================================================

bool EventoDaoTxt::saveList(
    const std::vector<std::string>& eventos
) {

    if (eventos.empty()) {
        return true;
    }

    // Valida todos os eventos antes da gravacao.

    for (const auto& evento : eventos) {

        if (!eventoValido(evento)) {
            return false;
        }
    }

    try {

        auto registros = carregarRegistros();

        int maiorId = obterMaiorId(registros);

        // Evita overflow dos identificadores.

        auto idsDisponiveis =
            static_cast<std::size_t>(
                std::numeric_limits<int>::max()
                - maiorId
            );

        if (eventos.size() > idsDisponiveis) {
            return false;
        }

        std::vector<Registro> novosRegistros;

        novosRegistros.reserve(eventos.size());

        for (const auto& evento : eventos) {

            ++maiorId;

            novosRegistros.emplace_back(
                maiorId,
                evento
            );
        }

        return acrescentarRegistros(
            novosRegistros
        );

    } catch (const std::exception&) {

        return false;
    }
}

// ==================================================
// REMOVE
// ==================================================

bool EventoDaoTxt::remove(int id) {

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
// UPDATE
// ==================================================

bool EventoDaoTxt::update(
    int id,
    const std::string& evento
) {

    if (!eventoValido(evento)) {
        return false;
    }

    try {

        auto registros = carregarRegistros();

        for (auto& registro : registros) {

            if (registro.first == id) {

                registro.second = evento;

                return gravarRegistros(registros);
            }
        }

        return false;

    } catch (const std::exception&) {

        return false;
    }
}

} // namespace Persistencia