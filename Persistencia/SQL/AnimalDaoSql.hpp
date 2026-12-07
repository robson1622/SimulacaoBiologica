#pragma once
#include "../AnimalDao.hpp"
#include "BancoDeDados.hpp"
namespace Persistencia {
class AnimalDaoSql : public AnimalDao {
    BancoDeDados& banco;
public:
    explicit AnimalDaoSql(BancoDeDados& banco);
    std::unique_ptr<Simulacao::Animal> read(int id) override;
    std::list<std::unique_ptr<Simulacao::Animal>> readList() override;
    bool save(const Simulacao::Animal& o) override;
    bool remove(int id) override;
    bool update(int id,const Simulacao::Animal& o) override;
    
};
}
