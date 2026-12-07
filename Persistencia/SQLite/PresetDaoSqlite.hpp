#ifndef PRESET_DAO_SQLITE_HPP
#define PRESET_DAO_SQLITE_HPP

#include "../PresetDao.hpp"

#include <sqlite3.h>
#include <string>

namespace Persistencia {

class PresetDaoSqlite final : public PresetDao {
private:
    sqlite3* banco = nullptr;
    std::string caminhoBanco;
    void criarTabela();
    std::unique_ptr<Preset> lerLinha(sqlite3_stmt* stmt) const;

public:
    explicit PresetDaoSqlite(const std::string& caminhoBanco = "data/simulacoes.db");
    ~PresetDaoSqlite() override;

    PresetDaoSqlite(const PresetDaoSqlite&) = delete;
    PresetDaoSqlite& operator=(const PresetDaoSqlite&) = delete;

    std::unique_ptr<Preset> read(int id) override;
    std::list<std::unique_ptr<Preset>> readList() override;
    bool save(const Preset& preset) override;
    int saveAndGetId(const Preset& preset);
    bool remove(int id) override;
    bool update(int id, const Preset& preset) override;
};

} // namespace Persistencia

#endif
