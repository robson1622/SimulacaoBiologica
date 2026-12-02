#ifndef PRESET_DAO_TXT_HPP
#define PRESET_DAO_TXT_HPP

#include "../PresetDao.hpp"

#include <string>
#include <vector>
#include <utility>

namespace Persistencia {

class PresetDaoTxt : public PresetDao {

private:

    std::string caminhoArquivo;

    using Registro = std::pair<
        int,
        std::unique_ptr<Preset>
    >;

    std::string serializar(
        int id,
        const Preset& preset
    ) const;

    Registro desserializar(
        const std::string& linha
    ) const;

    std::vector<Registro> carregarRegistros() const;

    bool gravarRegistros(
        const std::vector<Registro>& registros
    ) const;

    int gerarId(
        const std::vector<Registro>& registros
    ) const;

public:

    explicit PresetDaoTxt(
        const std::string& caminhoArquivo =
            "data/presets.txt"
    );

    ~PresetDaoTxt() override = default;

    std::unique_ptr<Preset> read(int id) override;

    std::list<std::unique_ptr<Preset>>
        readList() override;

    bool save(const Preset& preset) override;

    bool remove(int id) override;

    bool update(
        int id,
        const Preset& preset
    ) override;

};

}

#endif