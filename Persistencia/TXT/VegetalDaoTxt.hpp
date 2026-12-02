#ifndef VEGETAL_DAO_TXT_HPP
#define VEGETAL_DAO_TXT_HPP

#include "../VegetalDao.hpp"

#include <string>
#include <vector>
#include <utility>

namespace Persistencia {

class VegetalDaoTxt : public VegetalDao {

private:

    std::string caminhoArquivo;

    using Registro = std::pair<
        int,
        std::unique_ptr<Simulacao::Vegetal>
    >;

    std::string serializar(
        int id,
        const Simulacao::Vegetal& vegetal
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

    explicit VegetalDaoTxt(
        const std::string& caminhoArquivo =
            "data/vegetais.txt"
    );

    ~VegetalDaoTxt() override = default;

    std::unique_ptr<Simulacao::Vegetal>
        read(int id) override;

    std::list<std::unique_ptr<Simulacao::Vegetal>>
        readList() override;

    bool save(
        const Simulacao::Vegetal& vegetal
    ) override;

    bool remove(int id) override;

    bool update(
        int id,
        const Simulacao::Vegetal& vegetal
    ) override;

};

}

#endif