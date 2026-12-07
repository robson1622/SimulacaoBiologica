#ifndef GERENCIADOR_DE_PERSISTENCIA_HPP
#define GERENCIADOR_DE_PERSISTENCIA_HPP

#include "AnimalDao.hpp"
#include "SQL/BancoDeDados.hpp"
#include "VegetalDao.hpp"
#include "PresetDao.hpp"
#include "EventoDao.hpp"

#include "../Simulacao/SerVivo.hpp"
#include "../Preset.hpp"

#include <memory>
#include <list>
#include <vector>
#include <string>

namespace Persistencia {
enum class FormatoPersistencia { TXT, SQL };

class GerenciadorDePersistencia {

private:

    const std::list<
        std::unique_ptr<Simulacao::SerVivo>
    >* listaSeresVivos;

    const Preset* preset;

    std::unique_ptr<BancoDeDados> banco;
    std::unique_ptr<AnimalDao> aDao;
    std::unique_ptr<VegetalDao> vDao;
    std::unique_ptr<PresetDao> pDao;
    std::unique_ptr<EventoDao> eDao;

public:

    GerenciadorDePersistencia(
        const std::list<
            std::unique_ptr<Simulacao::SerVivo>
        >* listaSeresVivos,

        const Preset* preset,

        const std::string& diretorio = "data",
        FormatoPersistencia formato = FormatoPersistencia::TXT
    );

    ~GerenciadorDePersistencia();

    // Salvamento geral

    bool save();

    bool salvarSeresVivos();

    // Salvamento individual

    bool salvarAnimal(
        const Simulacao::Animal& animal
    );

    bool salvarVegetal(
        const Simulacao::Vegetal& vegetal
    );

    bool salvarPreset(
        const Preset& preset
    );

    bool salvarEvento(
        const std::string& evento
    );

    bool salvarEventos(
        const std::vector<std::string>& eventos
    );

    // Carregamento

    std::list<std::unique_ptr<Simulacao::Animal>>
        carregarAnimais();

    std::list<std::unique_ptr<Simulacao::Vegetal>>
        carregarVegetais();

    std::unique_ptr<Preset>
        carregarPreset(int id);

    std::list<std::unique_ptr<Preset>>
        carregarPresets();

    std::list<std::unique_ptr<std::string>>
        carregarEventos();

};

}

#endif