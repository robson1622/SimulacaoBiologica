#ifndef ANIMAL_DAO_TXT_HPP
#define ANIMAL_DAO_TXT_HPP

#include "../AnimalDao.hpp"

#include <string>
#include <vector>
#include <utility>

namespace Persistencia {

class AnimalDaoTxt : public AnimalDao {

private:

    std::string caminhoArquivo;

    using Registro = std::pair<
        int,
        std::unique_ptr<Simulacao::Animal>
    >;

    std::string serializar(
        int id,
        const Simulacao::Animal& animal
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

    explicit AnimalDaoTxt(
        const std::string& caminhoArquivo =
            "data/animais.txt"
    );

    ~AnimalDaoTxt() override = default;

    std::unique_ptr<Simulacao::Animal>
        read(int id) override;

    std::list<std::unique_ptr<Simulacao::Animal>>
        readList() override;

    bool save(
        const Simulacao::Animal& animal
    ) override;

    bool remove(int id) override;

    bool update(
        int id,
        const Simulacao::Animal& animal
    ) override;

};

}

#endif