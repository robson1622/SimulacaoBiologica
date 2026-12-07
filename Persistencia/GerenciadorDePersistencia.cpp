#include "GerenciadorDePersistencia.hpp"
#include "SQL/AnimalDaoSql.hpp"
#include "SQL/VegetalDaoSql.hpp"
#include "SQL/PresetDaoSql.hpp"
#include "SQL/EventoDaoSql.hpp"

#include "TXT/AnimalDaoTxt.hpp"
#include "TXT/VegetalDaoTxt.hpp"
#include "TXT/PresetDaoTxt.hpp"
#include "TXT/EventoDaoTxt.hpp"

#include <filesystem>

namespace Persistencia {


GerenciadorDePersistencia::GerenciadorDePersistencia(
    const std::list<std::unique_ptr<Simulacao::SerVivo>>* listaSeresVivos,
    const Preset* preset,
    const std::string& diretorio, FormatoPersistencia formato
)
    : listaSeresVivos(listaSeresVivos),
      preset(preset)
{
    std::filesystem::path caminho(diretorio);
    if (formato == FormatoPersistencia::SQL) {
        banco = std::make_unique<BancoDeDados>((caminho / "simulacao.db").string());
        aDao = std::make_unique<AnimalDaoSql>(*banco);
        vDao = std::make_unique<VegetalDaoSql>(*banco);
        pDao = std::make_unique<PresetDaoSql>(*banco);
        eDao = std::make_unique<EventoDaoSql>(*banco);
        return;
    }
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
}


GerenciadorDePersistencia::~GerenciadorDePersistencia()
    = default;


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

bool GerenciadorDePersistencia::salvarEvento(const std::string& evento) {
    return eDao->save(evento);
}

bool GerenciadorDePersistencia::salvarEventos(const std::vector<std::string>& eventos) {
    return eDao->saveList(eventos);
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

}