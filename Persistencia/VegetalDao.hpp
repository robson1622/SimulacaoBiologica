#ifndef VEGETAL_DAO_HPP
#define VEGETAL_DAO_HPP

#include "DAO.hpp"
#include "../Simulacao/Vegetal.hpp"

namespace Persistencia {

class VegetalDao : public DAO<Simulacao::Vegetal> {

public:

    ~VegetalDao() override = default;

};

}

#endif