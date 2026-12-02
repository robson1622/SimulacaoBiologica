#ifndef ANIMAL_DAO_HPP
#define ANIMAL_DAO_HPP

#include "DAO.hpp"
#include "../Simulacao/Animal.hpp"

namespace Persistencia {

class AnimalDao : public DAO<Simulacao::Animal> {

public:

    virtual ~AnimalDao() = default;

};

}

#endif