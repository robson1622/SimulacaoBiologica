#pragma once
#include "../VegetalDao.hpp"
#include "BancoDeDados.hpp"
namespace Persistencia {
class VegetalDaoSql : public VegetalDao {
    BancoDeDados& banco;
public:
    explicit VegetalDaoSql(BancoDeDados& banco);
    std::unique_ptr<Simulacao::Vegetal> read(int id) override;
    std::list<std::unique_ptr<Simulacao::Vegetal>> readList() override;
    bool save(const Simulacao::Vegetal& o) override;
    bool remove(int id) override;
    bool update(int id,const Simulacao::Vegetal& o) override;
    
};
}
