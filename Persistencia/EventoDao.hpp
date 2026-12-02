#ifndef EVENTO_DAO_HPP
#define EVENTO_DAO_HPP

#include "DAO.hpp"

#include <string>
#include <vector>

namespace Persistencia {

class EventoDao : public DAO<std::string> {

public:

    ~EventoDao() override = default;

    virtual bool saveList(
        const std::vector<std::string>& eventos
    ) = 0;

};

}

#endif