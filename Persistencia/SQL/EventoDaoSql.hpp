#pragma once
#include "../EventoDao.hpp"
#include "BancoDeDados.hpp"
namespace Persistencia {
class EventoDaoSql : public EventoDao {
    BancoDeDados& banco;
public:
    explicit EventoDaoSql(BancoDeDados& banco);
    std::unique_ptr<std::string> read(int id) override;
    std::list<std::unique_ptr<std::string>> readList() override;
    bool save(const std::string& o) override;
    bool remove(int id) override;
    bool update(int id,const std::string& o) override;
    bool saveList(const std::vector<std::string>& eventos) override;
};
}
