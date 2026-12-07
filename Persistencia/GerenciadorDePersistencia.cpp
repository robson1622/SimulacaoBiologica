#include "GerenciadorDePersistencia.hpp"

#include "TXT/AnimalDaoTxt.hpp"
#include "TXT/VegetalDaoTxt.hpp"
#include "TXT/PresetDaoTxt.hpp"
#include "TXT/EventoDaoTxt.hpp"
#include "SQLite/PresetDaoSqlite.hpp"
#include "SQLite/SimulacaoDaoSqlite.hpp"

#include <filesystem>
#include <fstream>

namespace Persistencia {


GerenciadorDePersistencia::GerenciadorDePersistencia(
    const std::list<std::unique_ptr<Simulacao::SerVivo>>* listaSeresVivos,
    const Preset* preset,
    const std::string& diretorio,
    const std::string& caminhoBanco
)
    : listaSeresVivos(listaSeresVivos),
      preset(preset),
      diretorio(diretorio)
{
    std::filesystem::path caminho(diretorio);
    aDao = std::make_unique<AnimalDaoTxt>(
        (caminho / "animais.txt").string()
    );

    vDao = std::make_unique<VegetalDaoTxt>(
        (caminho / "vegetais.txt").string()
    );

    pDao = std::make_unique<PresetDaoTxt>(
        (caminho / "presets.txt").string()
    );

    eDao = std::make_unique<EventoDaoTxt>(
        (caminho / "eventos.txt").string()
    );

    const std::string banco = caminhoBanco.empty()
        ? (caminho / "simulacoes.db").string()
        : caminhoBanco;
    pDaoSqlite = std::make_unique<PresetDaoSqlite>(banco);
    sDaoSqlite = std::make_unique<SimulacaoDaoSqlite>(banco);
}


GerenciadorDePersistencia::~GerenciadorDePersistencia()
    = default;


bool GerenciadorDePersistencia::iniciarExecucao() {
    if (preset == nullptr || !preset->validar() || idExecucao > 0) return false;
    try {
        const int idPreset = pDaoSqlite->saveAndGetId(*preset);
        if (idPreset <= 0) return false;
        idExecucao = sDaoSqlite->iniciarExecucao(idPreset, diretorio);
        return idExecucao > 0;
    } catch (...) {
        idExecucao = 0;
        return false;
    }
}

int GerenciadorDePersistencia::getIdExecucao() const {
    return idExecucao;
}

bool GerenciadorDePersistencia::finalizarExecucao(
    int turnoFinal, const std::string& motivo
) {
    if (idExecucao <= 0 || listaSeresVivos == nullptr) return false;
    return sDaoSqlite->finalizarExecucao(
        idExecucao, turnoFinal, motivo, *listaSeresVivos);
}

bool GerenciadorDePersistencia::save() {

    if (listaSeresVivos == nullptr ||
        preset == nullptr) {
        return false;
    }

    if (!preset->validar()) {
        return false;
    }

    if (!salvarSeresVivos()) {
        return false;
    }

    bool temAnimal = false;
    bool temVegetal = false;
    for (const auto& ser : *listaSeresVivos) {
        if (dynamic_cast<const Simulacao::Animal*>(ser.get())) temAnimal = true;
        if (dynamic_cast<const Simulacao::Vegetal*>(ser.get())) temVegetal = true;
    }
    if (!temAnimal) {
        std::ofstream vazio(std::filesystem::path(diretorio) / "animais.txt", std::ios::trunc);
        vazio << "id;especie;x;y;energia;velocidadeMaxima;raioVisao;alcanceAtaque;taxaReproducao\n";
        if (!vazio) return false;
    }
    if (!temVegetal) {
        std::ofstream vazio(std::filesystem::path(diretorio) / "vegetais.txt", std::ios::trunc);
        vazio << "id;x;y;energia;energiaPorTurno;energiaMinimaReproducao;energiaPorSemente;quantidadeMaximaSementes;raioDispersao;taxaReproducao\n";
        if (!vazio) return false;
    }

    if (!salvarPreset(*preset)) {
        return false;
    }

    return true;
}


bool GerenciadorDePersistencia::salvarSeresVivos() {
    if (listaSeresVivos == nullptr) {
        return false;
    }

    for (const auto& ser : *listaSeresVivos) {
        if (!ser) {
            return false;
        }

        if (const auto* animal =
            dynamic_cast<const Simulacao::Animal*>(ser.get())) {
            if (!salvarAnimal(*animal)) {
                return false;
            }

        } else if (const auto* vegetal = dynamic_cast<const Simulacao::Vegetal*>(ser.get())) {
            if (!salvarVegetal(*vegetal)) {
                return false;
            }

        } else {
            return false;
        }
    }

    return true;
}


bool GerenciadorDePersistencia::salvarAnimal(const Simulacao::Animal& animal) {
    return aDao->save(animal);
}

bool GerenciadorDePersistencia::salvarVegetal(const Simulacao::Vegetal& vegetal) {
    return vDao->save(vegetal);
}

bool GerenciadorDePersistencia::salvarPreset(const Preset& preset) {
    return pDao->save(preset);
}

bool GerenciadorDePersistencia::salvarEvento(const std::string& evento, int turno) {
    return salvarEventos({evento}, turno);
}

bool GerenciadorDePersistencia::salvarEventos(
    const std::vector<std::string>& eventos, int turno
) {
    if (eventos.empty()) return true;
    if (!eDao->saveList(eventos)) return false;
    return idExecucao <= 0 || sDaoSqlite->salvarEventos(idExecucao, turno, eventos);
}

std::list<std::unique_ptr<Simulacao::Animal>>GerenciadorDePersistencia::carregarAnimais() {
    return aDao->readList();
}

std::list<std::unique_ptr<Simulacao::Vegetal>>GerenciadorDePersistencia::carregarVegetais() {
    return vDao->readList();
}

std::unique_ptr<Preset>GerenciadorDePersistencia::carregarPreset(int id) {
    return pDao->read(id);
}

std::list<std::unique_ptr<Preset>>GerenciadorDePersistencia::carregarPresets() {
    return pDao->readList();
}

std::list<std::unique_ptr<std::string>>GerenciadorDePersistencia::carregarEventos() {
    return eDao->readList();
}

std::list<std::unique_ptr<Preset>>
GerenciadorDePersistencia::carregarPresetsSqlite() {
    return pDaoSqlite->readList();
}

std::vector<ResumoExecucao>
GerenciadorDePersistencia::listarExecucoes() const {
    return sDaoSqlite->listarExecucoes();
}

bool GerenciadorDePersistencia::carregarDetalhesExecucao(
    int id, DetalhesExecucao& detalhes
) const {
    return sDaoSqlite->carregarDetalhes(id, detalhes);
}

} // namespace Persistencia
