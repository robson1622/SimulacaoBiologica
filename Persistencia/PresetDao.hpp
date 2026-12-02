#ifndef PRESET_DAO_HPP
#define PRESET_DAO_HPP

#include "DAO.hpp"
#include "../Preset.hpp"

namespace Persistencia {

class PresetDao : public DAO<Preset> {

public:

    ~PresetDao() override = default;

};

}

#endif