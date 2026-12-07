#ifndef GERENCIADOR_DE_PERSISTENCIA_HPP
#define GERENCIADOR_DE_PERSISTENCIA_HPP

#include "AnimalDao.hpp"
#include "VegetalDao.hpp"
#include "PresetDao.hpp"
#include "EventoDao.hpp"
#include "ModelosPersistencia.hpp"

#include "../Simulacao/SerVivo.hpp"
#include "../Preset.hpp"

#include <memory>
#include <list>
#include <vector>
#include <string>

namespace Persistencia {

class PresetDaoSqlite;
class SimulacaoDaoSqlite;

class GerenciadorDePersistencia {

private:

    const std::list<
        std::unique_ptr<Simulacao::SerVivo>
    >* listaSeresVivos;

    const Preset* preset;

    std::unique_ptr<AnimalDao> aDao;
    std::unique_ptr<VegetalDao> vDao;
    std::unique_ptr<PresetDao> pDao;
    std::unique_ptr<EventoDao> eDao;
    std::unique_ptr<PresetDaoSqlite> pDaoSqlite;
    std::unique_ptr<SimulacaoDaoSqlite> sDaoSqlite;
    std::string diretorio;
    int idExecucao = 0;

public:

    GerenciadorDePersistencia(
        const std::list<
            std::unique_ptr<Simulacao::SerVivo>
        >* listaSeresVivos,

        const Preset* preset,

        const std::string& diretorio = "data",
        const std::string& caminhoBanco = ""
    );

    ~GerenciadorDePersistencia();

    // Salvamento geral

    bool save();
    bool iniciarExecucao();
    bool finalizarExecucao(int turnoFinal, const std::string& motivo);
    int getIdExecucao() const;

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
        const std::string& evento,
        int turno = 0
    );

    bool salvarEventos(
        const std::vector<std::string>& eventos,
        int turno = 0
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

    std::list<std::unique_ptr<Preset>> carregarPresetsSqlite();
    std::vector<ResumoExecucao> listarExecucoes() const;
    bool carregarDetalhesExecucao(int id, DetalhesExecucao& detalhes) const;

};

}

#endif