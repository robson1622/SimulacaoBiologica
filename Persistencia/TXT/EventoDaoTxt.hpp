#ifndef EVENTO_DAO_TXT_HPP
#define EVENTO_DAO_TXT_HPP

#include "../EventoDao.hpp"

#include <string>
#include <vector>
#include <utility>

namespace Persistencia {

class EventoDaoTxt : public EventoDao {

private:

    std::string caminhoArquivo;

    using Registro = std::pair<int, std::string>;

    bool eventoValido(
        const std::string& evento
    ) const;

    std::string serializar(
        const Registro& registro
    ) const;

    Registro desserializar(
        const std::string& linha
    ) const;

    std::vector<Registro>
        carregarRegistros() const;

    bool gravarRegistros(
        const std::vector<Registro>& registros
    ) const;

    bool acrescentarRegistros(
        const std::vector<Registro>& registros
    ) const;

    int obterMaiorId(
        const std::vector<Registro>& registros
    ) const;

public:

    explicit EventoDaoTxt(
        const std::string& caminhoArquivo =
            "data/eventos.txt"
    );

    ~EventoDaoTxt() override = default;

    std::unique_ptr<std::string>
        read(int id) override;

    std::list<std::unique_ptr<std::string>>
        readList() override;

    bool save(
        const std::string& evento
    ) override;

    bool saveList(
        const std::vector<std::string>& eventos
    ) override;

    bool remove(int id) override;

    bool update(
        int id,
        const std::string& evento
    ) override;

};

}

#endif