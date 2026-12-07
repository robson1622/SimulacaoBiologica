#pragma once
#include "../PresetDao.hpp"
#include "BancoDeDados.hpp"
namespace Persistencia {
class PresetDaoSql : public PresetDao {
    BancoDeDados& banco;
public:
    explicit PresetDaoSql(BancoDeDados& banco);
    std::unique_ptr<Preset> read(int id) override;
    std::list<std::unique_ptr<Preset>> readList() override;
    bool save(const Preset& o) override;
    bool remove(int id) override;
    bool update(int id,const Preset& o) override;
    
};
}
