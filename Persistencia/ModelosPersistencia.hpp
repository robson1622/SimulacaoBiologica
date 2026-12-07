#ifndef MODELOS_PERSISTENCIA_HPP
#define MODELOS_PERSISTENCIA_HPP

#include "../Preset.hpp"

#include <string>
#include <vector>

namespace Persistencia {

// Objetos de transferencia de dados da camada de persistencia. Sao usados
// pelos paineis e servicos sem expor detalhes da implementacao SQLite.
struct ResumoExecucao {
    int id = 0;
    std::string nomePreset;
    std::string dataInicio;
    std::string dataFim;
    std::string diretorioTxt;
    std::string motivoEncerramento;
    int turnoFinal = 0;
    int largura = 0;
    int altura = 0;
};

struct AnimalPersistido {
    int id = 0;
    std::string especie;
    int x = 0;
    int y = 0;
    int energia = 0;
    int velocidadeMaxima = 0;
    int raioVisao = 0;
    int alcanceAtaque = 0;
    double taxaReproducao = 0.0;
};

struct VegetalPersistido {
    int id = 0;
    int x = 0;
    int y = 0;
    int energia = 0;
    int energiaPorTurno = 0;
    int energiaMinimaReproducao = 0;
    int energiaPorSemente = 0;
    int quantidadeMaximaSementes = 0;
    int raioDispersao = 0;
    double taxaReproducao = 0.0;
};

struct EventoPersistido {
    int id = 0;
    int turno = 0;
    std::string mensagem;
};

struct DetalhesExecucao {
    ResumoExecucao resumo;
    Preset preset;
    std::vector<AnimalPersistido> animais;
    std::vector<VegetalPersistido> vegetais;
    std::vector<EventoPersistido> eventos;
};

} // namespace Persistencia

#endif
