#include "VegetalDaoTxt.hpp"

#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <filesystem>
#include <iomanip>
#include <limits>
#include <cmath>
#include <unordered_set>
#include <locale>

namespace Persistencia {

// ==================================================
// CONSTRUTOR
// ==================================================

VegetalDaoTxt::VegetalDaoTxt(
    const std::string& caminhoArquivo
)
    : caminhoArquivo(caminhoArquivo)
{
}

// ==================================================
// SERIALIZACAO
// ==================================================

std::string VegetalDaoTxt::serializar(
    int id,
    const Simulacao::Vegetal& vegetal
) const {

    std::ostringstream linha;

    linha.imbue(std::locale::classic());

    linha << std::setprecision(
        std::numeric_limits<double>::max_digits10
    );

    linha
        << id << ";"
        << vegetal.getPosicao().getX() << ";"
        << vegetal.getPosicao().getY() << ";"
        << vegetal.getEnergia() << ";"
        << vegetal.getEnergiaPorTurno() << ";"
        << vegetal.getEnergiaMinimaReproducao() << ";"
        << vegetal.getEnergiaPorSemente() << ";"
        << vegetal.getQuantidadeMaximaSementes() << ";"
        << vegetal.getRaioDispersao() << ";"
        << vegetal.getTaxaReproducao();

    return linha.str();
}

// ==================================================
// DESSERIALIZACAO
// ==================================================

VegetalDaoTxt::Registro VegetalDaoTxt::desserializar(
    const std::string& linha
) const {

    std::istringstream entrada(linha);

    entrada.imbue(std::locale::classic());

    int id;
    int x;
    int y;
    int energia;
    int energiaPorTurno;
    int energiaMinimaReproducao;
    int energiaPorSemente;
    int quantidadeMaximaSementes;
    int raioDispersao;

    double taxaReproducao;

    char s1, s2, s3, s4, s5;
    char s6, s7, s8, s9;

    // Extracao dos atributos

    if (!(entrada
        >> id >> s1
        >> x >> s2
        >> y >> s3
        >> energia >> s4
        >> energiaPorTurno >> s5
        >> energiaMinimaReproducao >> s6
        >> energiaPorSemente >> s7
        >> quantidadeMaximaSementes >> s8
        >> raioDispersao >> s9
        >> taxaReproducao)) {

        throw std::runtime_error(
            "Registro vegetal invalido: " + linha
        );
    }

    // Validacao dos separadores

    if (s1 != ';' || s2 != ';' ||
        s3 != ';' || s4 != ';' ||
        s5 != ';' || s6 != ';' ||
        s7 != ';' || s8 != ';' ||
        s9 != ';') {

        throw std::runtime_error(
            "Separadores invalidos"
        );
    }

    // Verifica dados adicionais

    entrada >> std::ws;

    if (!entrada.eof()) {

        throw std::runtime_error(
            "Dados adicionais no registro"
        );
    }

    // Validacao dos atributos

    if (id <= 0 ||
        x < 0 ||
        y < 0 ||
        energia <= 0 ||
        energiaPorTurno < 0 ||
        energiaMinimaReproducao < 1 ||
        energiaPorSemente < 1 ||
        quantidadeMaximaSementes < 0 ||
        raioDispersao < 1 ||
        !std::isfinite(taxaReproducao) ||
        taxaReproducao < 0.0 ||
        taxaReproducao > 1.0) {

        throw std::runtime_error(
            "Atributos do vegetal invalidos"
        );
    }

    // Reconstrucao do objeto

    auto vegetal =
        std::make_unique<Simulacao::Vegetal>(
            Vetor(x, y),
            energia
        );

    // Validacao dos limites de energia

    if (energia > vegetal->getEnergiaMaxima() ||
        energiaMinimaReproducao >
            vegetal->getEnergiaMaxima() ||
        energiaPorSemente >
            vegetal->getEnergiaMaxima()) {

        throw std::runtime_error(
            "Limites de energia invalidos"
        );
    }

    // Restauracao dos atributos

    vegetal->setEnergiaPorTurno(
        energiaPorTurno
    );

    vegetal->setEnergiaMinimaReproducao(
        energiaMinimaReproducao
    );

    vegetal->setEnergiaPorSemente(
        energiaPorSemente
    );

    vegetal->setQuantidadeMaximaSementes(
        quantidadeMaximaSementes
    );

    vegetal->setRaioDispersao(
        raioDispersao
    );

    vegetal->setTaxaReproducao(
        taxaReproducao
    );

    return {id, std::move(vegetal)};
}

// ==================================================
// CARREGAMENTO DOS REGISTROS
// ==================================================

std::vector<VegetalDaoTxt::Registro>
VegetalDaoTxt::carregarRegistros() const {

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

    const std::string cabecalho =
        "id;x;y;energia;energiaPorTurno;"
        "energiaMinimaReproducao;energiaPorSemente;"
        "quantidadeMaximaSementes;raioDispersao;"
        "taxaReproducao";

    bool primeiraLinha = true;

    while (std::getline(arquivo, linha)) {

        // Compatibilidade com arquivos CRLF

        if (!linha.empty() && linha.back() == '\r') {

            linha.pop_back();
        }

        if (linha.empty()) {
            continue;
        }

        // Ignora o cabecalho somente no inicio

        if (primeiraLinha) {

            primeiraLinha = false;

            if (linha == cabecalho) {
                continue;
            }
        }

        auto registro = desserializar(linha);

        // Verifica identificadores duplicados

        if (!ids.insert(registro.first).second) {

            throw std::runtime_error(
                "ID duplicado no arquivo"
            );
        }

        registros.push_back(std::move(registro));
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

bool VegetalDaoTxt::gravarRegistros(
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

    // Cria arquivo temporario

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
        << "id;x;y;energia;energiaPorTurno;"
        << "energiaMinimaReproducao;"
        << "energiaPorSemente;"
        << "quantidadeMaximaSementes;"
        << "raioDispersao;taxaReproducao\n";

    // Escreve os registros

    for (const auto& registro : registros) {

        arquivo << serializar(
            registro.first,
            *registro.second
        ) << '\n';
    }

    arquivo.close();

    // Verifica falhas de escrita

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

int VegetalDaoTxt::gerarId(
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

std::unique_ptr<Simulacao::Vegetal>
VegetalDaoTxt::read(int id) {

    auto registros = carregarRegistros();

    for (auto& registro : registros) {

        if (registro.first == id) {

            return std::move(registro.second);
        }
    }

    return nullptr;
}

// ==================================================
// READLIST - LEITURA DE TODOS OS VEGETAIS
// ==================================================

std::list<std::unique_ptr<Simulacao::Vegetal>>
VegetalDaoTxt::readList() {

    auto registros = carregarRegistros();

    std::list<std::unique_ptr<Simulacao::Vegetal>>
        vegetais;

    for (auto& registro : registros) {

        vegetais.push_back(
            std::move(registro.second)
        );
    }

    return vegetais;
}

// ==================================================
// SAVE - SALVAMENTO DE UM NOVO VEGETAL
// ==================================================

bool VegetalDaoTxt::save(
    const Simulacao::Vegetal& vegetal
) {

    try {

        auto registros = carregarRegistros();

        int id = gerarId(registros);

        registros.push_back(
            desserializar(
                serializar(id, vegetal)
            )
        );

        return gravarRegistros(registros);

    } catch (const std::exception&) {

        return false;
    }
}

// ==================================================
// REMOVE - REMOCAO DE UM VEGETAL
// ==================================================

bool VegetalDaoTxt::remove(int id) {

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
// UPDATE - ATUALIZACAO DE UM VEGETAL
// ==================================================

bool VegetalDaoTxt::update(
    int id,
    const Simulacao::Vegetal& vegetal
) {

    try {

        auto registros = carregarRegistros();

        for (auto& registro : registros) {

            if (registro.first == id) {

                registro = desserializar(
                    serializar(id, vegetal)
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