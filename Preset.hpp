#ifndef PRESET_HPP
#define PRESET_HPP

#include <string>

class Preset {

private:

    std::string nome;

    int largura;
    int altura;
    int limiteTurnos;

    int quantidadeRaposas;
    int quantidadeAguias;
    int quantidadeCobras;
    int quantidadeGalinhas;
    int quantidadeCoelhos;
    int quantidadePlantas;

    bool encerrarPorExtincao;
    bool encerrarPorCadeiaQuebrada;

    bool modoAutomatico;
    int intervaloTurnosMs;

public:

    Preset();

    ~Preset() = default;

    // GETTERS

    const std::string& getNome() const;

    int getLargura() const;
    int getAltura() const;
    int getLimiteTurnos() const;

    int getQuantidadeRaposas() const;
    int getQuantidadeAguias() const;
    int getQuantidadeCobras() const;
    int getQuantidadeGalinhas() const;
    int getQuantidadeCoelhos() const;
    int getQuantidadePlantas() const;

    bool getEncerrarPorExtincao() const;
    bool getEncerrarPorCadeiaQuebrada() const;

    bool getModoAutomatico() const;
    int getIntervaloTurnosMs() const;

    // SETTERS

    void setNome(const std::string& nome);

    void setLargura(int largura);
    void setAltura(int altura);
    void setLimiteTurnos(int limite);

    void setQuantidadeRaposas(int quantidade);
    void setQuantidadeAguias(int quantidade);
    void setQuantidadeCobras(int quantidade);
    void setQuantidadeGalinhas(int quantidade);
    void setQuantidadeCoelhos(int quantidade);
    void setQuantidadePlantas(int quantidade);

    void setEncerrarPorExtincao(bool valor);
    void setEncerrarPorCadeiaQuebrada(bool valor);

    void setModoAutomatico(bool valor);
    void setIntervaloTurnosMs(int intervalo);

    // METODOS AUXILIARES

    long long getQuantidadeTotalAnimais() const;

    long long getQuantidadeTotalSeresVivos() const;

    long long getCapacidadeMapa() const;

    bool validar() const;

    void print() const;

};

#endif