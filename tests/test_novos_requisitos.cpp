#include "../Preset.hpp"
#include "../Simulacao/GerenciadorSimulacao.hpp"
#include "../Persistencia/GerenciadorDePersistencia.hpp"
#include "../Persistencia/SQLite/PresetDaoSqlite.hpp"
#include "../Persistencia/SQLite/SimulacaoDaoSqlite.hpp"

#include <cassert>
#include <cmath>
#include <filesystem>
#include <iostream>

using namespace Simulacao;

int main() {
    namespace fs = std::filesystem;
    const fs::path temp = fs::temp_directory_path() / "simulacao_biologica_novos_requisitos";
    std::error_code ec;
    fs::remove_all(temp, ec);
    fs::create_directories(temp);

    // O DAO de simulacoes deve conseguir abrir e listar um banco inteiramente novo.
    const std::string bancoVazio = (temp / "banco_vazio.db").string();
    {
        Persistencia::SimulacaoDaoSqlite daoVazio(bancoVazio);
        assert(daoVazio.listarExecucoes().empty());
    }

    // A taxa vegetal e 10% da taxa anterior (0,30 -> 0,03), inclusive nas sementes.
    Vegetal plantaTeste(Vetor(0, 0));
    assert(std::abs(plantaTeste.getTaxaReproducao() - 0.03) < 1e-12);
    plantaTeste.setEnergia(100);
    auto semente = plantaTeste.gerarSemente(Vetor(0, 1));
    assert(semente != nullptr);
    assert(std::abs(semente->getTaxaReproducao() - 0.03) < 1e-12);

    // Uma celula pode conter um animal e uma planta simultaneamente.
    GerenciadorSimulacao simulacao(6, 6);
    assert(simulacao.adicionarVegetal(Vetor(2, 2)));
    assert(simulacao.adicionarAnimal(Especie::COELHO, Vetor(1, 2), 60));
    auto* coelho = simulacao.buscarAnimal(Vetor(1, 2));
    assert(coelho != nullptr);
    assert(simulacao.moverAnimal(*coelho, Vetor(1, 0)));
    assert(simulacao.buscarAnimal(Vetor(2, 2)) == coelho);
    assert(simulacao.buscarVegetal(Vetor(2, 2)) != nullptr);
    assert(simulacao.buscarSerVivo(Vetor(2, 2)) == coelho); // animal e camada visivel
    assert(simulacao.getQuantidadeEspecie(Especie::COELHO) == 1);
    assert(simulacao.getQuantidadeEspecie(Especie::PLANTA) == 1);

    // Persistencia dupla: preset, logs e snapshot final em TXT + SQLite.
    Preset preset;
    preset.setNome("Teste SQLite");
    preset.setLargura(6);
    preset.setAltura(6);
    preset.setQuantidadeRaposas(0);
    preset.setQuantidadeAguias(0);
    preset.setQuantidadeCobras(0);
    preset.setQuantidadeGalinhas(0);
    preset.setQuantidadeCoelhos(1);
    preset.setQuantidadePlantas(1);
    assert(preset.validar());

    const std::string dirTxt = (temp / "execucao").string();
    const std::string dbPath = (temp / "simulacoes.db").string();
    Persistencia::GerenciadorDePersistencia persistencia(
        &simulacao.getSeresVivos(), &preset, dirTxt, dbPath);

    assert(persistencia.iniciarExecucao());
    assert(persistencia.salvarEvento("Inicio de teste", 0));
    assert(persistencia.salvarEventos({"Evento A", "Evento B"}, 3));
    assert(persistencia.save());
    assert(persistencia.finalizarExecucao(3, "Teste concluido"));

    Persistencia::PresetDaoSqlite presetDao(dbPath);
    const auto presetsSql = presetDao.readList();
    assert(presetsSql.size() == 1);
    assert(presetsSql.front()->getNome() == "Teste SQLite");

    Persistencia::SimulacaoDaoSqlite simulacaoDao(dbPath);
    const auto execucoes = simulacaoDao.listarExecucoes();
    assert(execucoes.size() == 1);
    Persistencia::DetalhesExecucao detalhes;
    assert(simulacaoDao.carregarDetalhes(execucoes.front().id, detalhes));
    assert(detalhes.preset.getNome() == "Teste SQLite");
    assert(detalhes.animais.size() == 1);
    assert(detalhes.vegetais.size() == 1);
    assert(detalhes.animais.front().x == detalhes.vegetais.front().x);
    assert(detalhes.animais.front().y == detalhes.vegetais.front().y);
    assert(detalhes.eventos.size() == 3);
    assert(detalhes.resumo.motivoEncerramento == "Teste concluido");

    // O mesmo historico de eventos pode ser recuperado do TXT.
    const auto eventosTxt = persistencia.carregarEventos();
    assert(eventosTxt.size() == 3);

    assert(fs::exists(fs::path(dirTxt) / "animais.txt"));
    assert(fs::exists(fs::path(dirTxt) / "vegetais.txt"));
    assert(fs::exists(fs::path(dirTxt) / "presets.txt"));
    assert(fs::exists(fs::path(dirTxt) / "eventos.txt"));
    assert(fs::exists(dbPath));

    // A planta sobreposta continua disponivel para alimentacao e pode ser removida.
    assert(simulacao.tentarCaptura(*coelho, *simulacao.buscarVegetal(Vetor(2, 2))));
    assert(simulacao.buscarVegetal(Vetor(2, 2)) == nullptr);
    assert(simulacao.buscarAnimal(Vetor(2, 2)) == coelho);

    // Tambem e permitido inserir uma planta nova sob um animal ja presente.
    assert(simulacao.adicionarVegetal(Vetor(2, 2)));
    assert(simulacao.buscarAnimal(Vetor(2, 2)) == coelho);
    auto* plantaSobreposta = simulacao.buscarVegetal(Vetor(2, 2));
    assert(plantaSobreposta != nullptr);
    assert(simulacao.buscarSerVivo(Vetor(2, 2)) == coelho);

    // Remover o animal deve limpar somente a camada animal e revelar a planta.
    assert(simulacao.removerSerVivo(*coelho));
    assert(simulacao.buscarAnimal(Vetor(2, 2)) == nullptr);
    assert(simulacao.buscarVegetal(Vetor(2, 2)) == plantaSobreposta);
    assert(simulacao.buscarSerVivo(Vetor(2, 2)) == plantaSobreposta);

    // Reocupar a camada animal e remover o vegetal nao pode invalidar o animal.
    assert(simulacao.adicionarAnimal(Especie::COELHO, Vetor(2, 2), 60));
    auto* novoCoelho = simulacao.buscarAnimal(Vetor(2, 2));
    assert(novoCoelho != nullptr);
    assert(simulacao.buscarSerVivo(Vetor(2, 2)) == novoCoelho);
    assert(!simulacao.adicionarAnimal(Especie::COELHO, Vetor(2, 2), 60));
    assert(!simulacao.adicionarVegetal(Vetor(2, 2)));
    assert(simulacao.removerSerVivo(*plantaSobreposta));
    assert(simulacao.buscarVegetal(Vetor(2, 2)) == nullptr);
    assert(simulacao.buscarAnimal(Vetor(2, 2)) == novoCoelho);
    assert(simulacao.buscarSerVivo(Vetor(2, 2)) == novoCoelho);

    fs::remove_all(temp, ec);
    std::cout << "Novos requisitos: OK\n";
    return 0;
}
