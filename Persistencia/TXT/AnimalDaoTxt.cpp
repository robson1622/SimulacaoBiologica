#include "AnimalDaoTxt.hpp"

#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <filesystem>
#include <iomanip>
#include <limits>
#include <cmath>

namespace Persistencia {

// ==================================================
// CONSTRUTOR
// ==================================================

AnimalDaoTxt::AnimalDaoTxt(
    const std::string& caminhoArquivo
)
    : caminhoArquivo(caminhoArquivo)
{
}

// ==================================================
// SERIALIZACAO
// ==================================================

std::string AnimalDaoTxt::serializar(
    int id,
    const Simulacao::Animal& animal
) const {

    std::ostringstream linha;

    linha << std::setprecision(
        std::numeric_limits<double>::max_digits10
    );

    linha
        << id << ";"
        << static_cast<int>(animal.getEspecie()) << ";"
        << animal.getPosicao().getX() << ";"
        << animal.getPosicao().getY() << ";"
        << animal.getEnergia() << ";"
        << animal.getVelocidadeMaxima() << ";"
        << animal.getRaioVisao() << ";"
        << animal.getAlcanceAtaque() << ";"
        << animal.getTaxaReproducao();

    return linha.str();
}

// ==================================================
// DESSERIALIZACAO
// ==================================================

AnimalDaoTxt::Registro AnimalDaoTxt::desserializar(
    const std::string& linha
) const {

    std::istringstream entrada(linha);

    int id;
    int especie;
    int x;
    int y;
    int energia;
    int velocidade;
    int raioVisao;
    int alcanceAtaque;

    double taxaReproducao;

    char s1, s2, s3, s4;
    char s5, s6, s7, s8;

    // Extracao dos atributos

    if (!(entrada
        >> id >> s1
        >> especie >> s2
        >> x >> s3
        >> y >> s4
        >> energia >> s5
        >> velocidade >> s6
        >> raioVisao >> s7
        >> alcanceAtaque >> s8
        >> taxaReproducao)) {

        throw std::runtime_error(
            "Registro animal invalido: " + linha
        );
    }

    // Validacao dos separadores

    if (s1 != ';' || s2 != ';' ||
        s3 != ';' || s4 != ';' ||
        s5 != ';' || s6 != ';' ||
        s7 != ';' || s8 != ';') {

        throw std::runtime_error(
            "Separadores invalidos"
        );
    }

    // Verifica se existem dados adicionais

    entrada >> std::ws;

    if (!entrada.eof()) {

        throw std::runtime_error(
            "Dados adicionais no registro"
        );
    }

    // Validacao dos atributos

    if (id <= 0 ||
        especie < 0 || especie > 4 ||
        x < 0 || y < 0 ||
        energia <= 0 ||
        velocidade < 0 ||
        raioVisao < 0 ||
        alcanceAtaque < 1 ||
        !std::isfinite(taxaReproducao) ||
        taxaReproducao < 0.0 ||
        taxaReproducao > 1.0) {

        throw std::runtime_error(
            "Atributos do animal invalidos"
        );
    }

    // Reconstrucao do objeto

    auto animal =
        std::make_unique<Simulacao::Animal>(
            Vetor(x, y),
            static_cast<Simulacao::Especie>(especie),
            energia
        );

    if (energia > animal->getEnergiaMaxima()) {

        throw std::runtime_error(
            "Energia acima do limite permitido"
        );
    }

    animal->setVelocidadeMaxima(velocidade);
    animal->setRaioVisao(raioVisao);
    animal->setAlcanceAtaque(alcanceAtaque);
    animal->setTaxaReproducao(taxaReproducao);

    return {id, std::move(animal)};
}

// ==================================================
// CARREGAMENTO DOS REGISTROS
// ==================================================

std::vector<AnimalDaoTxt::Registro>
AnimalDaoTxt::carregarRegistros() const {

    std::vector<Registro> registros;

    std::ifstream arquivo(caminhoArquivo);

    // Verifica se o arquivo existe e pode ser aberto

    if (!arquivo.is_open()) {

        if (!std::filesystem::exists(caminhoArquivo)) {

            return registros;
        }

        throw std::runtime_error(
            "Nao foi possivel abrir: " + caminhoArquivo
        );
    }

    std::string linha;

    while (std::getline(arquivo, linha)) {

        // Ignora linhas vazias

        if (linha.empty()) {
            continue;
        }

        // Ignora o cabecalho

        if (linha.rfind("id;", 0) == 0) {
            continue;
        }

        auto registro = desserializar(linha);

        // Verifica se o identificador ja existe

        auto duplicado = std::find_if(
            registros.begin(),
            registros.end(),

            [&](const Registro& existente) {

                return existente.first ==
                       registro.first;
            }
        );

        if (duplicado != registros.end()) {

            throw std::runtime_error(
                "ID duplicado no arquivo"
            );
        }

        registros.push_back(std::move(registro));
    }

    // Verifica falhas durante a leitura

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

bool AnimalDaoTxt::gravarRegistros(
    const std::vector<Registro>& registros
) const {

    std::filesystem::path caminho(caminhoArquivo);

    std::error_code erro;

    // Cria os diretorios necessarios

    if (!caminho.parent_path().empty()) {

        std::filesystem::create_directories(
            caminho.parent_path(),
            erro
        );

        if (erro) {
            return false;
        }
    }

    // Cria um arquivo temporario

    std::string temporario =
        caminhoArquivo + ".tmp";

    std::ofstream arquivo(
        temporario,
        std::ios::trunc
    );

    if (!arquivo.is_open()) {
        return false;
    }

    // Escreve o cabecalho

    arquivo
        << "id;especie;x;y;energia;"
        << "velocidadeMaxima;raioVisao;"
        << "alcanceAtaque;taxaReproducao\n";

    // Escreve todos os registros

    for (const auto& registro : registros) {

        arquivo << serializar(
            registro.first,
            *registro.second
        ) << '\n';
    }

    arquivo.close();

    // Verifica se a escrita foi concluida

    if (!arquivo) {

        std::filesystem::remove(
            temporario,
            erro
        );

        return false;
    }

    // Substitui o arquivo original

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

int AnimalDaoTxt::gerarId(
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

std::unique_ptr<Simulacao::Animal>
AnimalDaoTxt::read(int id) {

    auto registros = carregarRegistros();

    for (auto& registro : registros) {

        if (registro.first == id) {

            return std::move(registro.second);
        }
    }

    return nullptr;
}

// ==================================================
// READLIST - LEITURA DE TODOS OS ANIMAIS
// ==================================================

std::list<std::unique_ptr<Simulacao::Animal>>
AnimalDaoTxt::readList() {

    auto registros = carregarRegistros();

    std::list<std::unique_ptr<Simulacao::Animal>>
        animais;

    for (auto& registro : registros) {

        animais.push_back(
            std::move(registro.second)
        );
    }

    return animais;
}

// ==================================================
// SAVE - SALVAMENTO DE UM NOVO ANIMAL
// ==================================================

bool AnimalDaoTxt::save(
    const Simulacao::Animal& animal
) {

    try {

        auto registros = carregarRegistros();

        int id = gerarId(registros);

        registros.push_back(
            desserializar(
                serializar(id, animal)
            )
        );

        return gravarRegistros(registros);

    } catch (const std::exception&) {

        return false;
    }
}

// ==================================================
// REMOVE - REMOCAO DE UM ANIMAL
// ==================================================

bool AnimalDaoTxt::remove(int id) {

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
// UPDATE - ATUALIZACAO DE UM ANIMAL
// ==================================================

bool AnimalDaoTxt::update(
    int id,
    const Simulacao::Animal& animal
) {

    try {

        auto registros = carregarRegistros();

        for (auto& registro : registros) {

            if (registro.first == id) {

                registro = desserializar(
                    serializar(id, animal)
                );

                return gravarRegistros(registros);
            }
        }

        return false;

    } catch (const std::exception&) {

        return false;
    }
}

} // namespace Persistencia