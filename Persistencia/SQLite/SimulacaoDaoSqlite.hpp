#ifndef SIMULACAO_DAO_SQLITE_HPP
#define SIMULACAO_DAO_SQLITE_HPP

#include "../PresetDao.hpp"
#include "../ModelosPersistencia.hpp"
#include "../../Simulacao/SerVivo.hpp"

#include <sqlite3.h>
#include <list>
#include <string>
#include <vector>

namespace Persistencia {

class SimulacaoDaoSqlite {
private:
    sqlite3* banco = nullptr;
    std::string caminhoBanco;
    void criarTabelas();

public:
    explicit SimulacaoDaoSqlite(const std::string& caminhoBanco = "data/simulacoes.db");
    ~SimulacaoDaoSqlite();

    SimulacaoDaoSqlite(const SimulacaoDaoSqlite&) = delete;
    SimulacaoDaoSqlite& operator=(const SimulacaoDaoSqlite&) = delete;

    int iniciarExecucao(int idPreset, const std::string& diretorioTxt);
    bool salvarEventos(int idExecucao, int turno, const std::vector<std::string>& eventos);
    bool finalizarExecucao(
        int idExecucao,
        int turnoFinal,
        const std::string& motivo,
        const std::list<std::unique_ptr<Simulacao::SerVivo>>& seresVivos
    );

    std::vector<ResumoExecucao> listarExecucoes() const;
    bool carregarDetalhes(int idExecucao, DetalhesExecucao& detalhes) const;
};

} // namespace Persistencia

#endif
