#include "Preset.hpp"
#include <iostream>
Preset::Preset()
    : nome("Padrao"),
      largura(20),
      altura(20),
      limiteTurnos(100),
      quantidadeRaposas(5),
      quantidadeAguias(5),
      quantidadeCobras(5),
      quantidadeGalinhas(15),
      quantidadeCoelhos(20),
      quantidadePlantas(50),
      encerrarPorExtincao(true),
      encerrarPorCadeiaQuebrada(true),
      modoAutomatico(false),
      intervaloTurnosMs(500)
{
}

// ==================================================
// GETTERS
// ==================================================

const std::string& Preset::getNome() const {
    return nome;
}

int Preset::getLargura() const {
    return largura;
}

int Preset::getAltura() const {
    return altura;
}

int Preset::getLimiteTurnos() const {
    return limiteTurnos;
}

int Preset::getQuantidadeRaposas() const {
    return quantidadeRaposas;
}

int Preset::getQuantidadeAguias() const {
    return quantidadeAguias;
}

int Preset::getQuantidadeCobras() const {
    return quantidadeCobras;
}

int Preset::getQuantidadeGalinhas() const {
    return quantidadeGalinhas;
}

int Preset::getQuantidadeCoelhos() const {
    return quantidadeCoelhos;
}

int Preset::getQuantidadePlantas() const {
    return quantidadePlantas;
}

bool Preset::getEncerrarPorExtincao() const {
    return encerrarPorExtincao;
}

bool Preset::getEncerrarPorCadeiaQuebrada() const {
    return encerrarPorCadeiaQuebrada;
}

bool Preset::getModoAutomatico() const {
    return modoAutomatico;
}

int Preset::getIntervaloTurnosMs() const {
    return intervaloTurnosMs;
}

// ==================================================
// SETTERS
// ==================================================

void Preset::setNome(const std::string& nome) {
    this->nome = nome;
}

void Preset::setLargura(int largura) {
    this->largura = largura;
}

void Preset::setAltura(int altura) {
    this->altura = altura;
}

void Preset::setLimiteTurnos(int limite) {
    this->limiteTurnos = limite;
}

void Preset::setQuantidadeRaposas(int quantidade) {
    this->quantidadeRaposas = quantidade;
}

void Preset::setQuantidadeAguias(int quantidade) {
    this->quantidadeAguias = quantidade;
}

void Preset::setQuantidadeCobras(int quantidade) {
    this->quantidadeCobras = quantidade;
}

void Preset::setQuantidadeGalinhas(int quantidade) {
    this->quantidadeGalinhas = quantidade;
}

void Preset::setQuantidadeCoelhos(int quantidade) {
    this->quantidadeCoelhos = quantidade;
}

void Preset::setQuantidadePlantas(int quantidade) {
    this->quantidadePlantas = quantidade;
}

void Preset::setEncerrarPorExtincao(bool valor) {
    this->encerrarPorExtincao = valor;
}

void Preset::setEncerrarPorCadeiaQuebrada(bool valor) {
    this->encerrarPorCadeiaQuebrada = valor;
}

void Preset::setModoAutomatico(bool valor) {
    this->modoAutomatico = valor;
}

void Preset::setIntervaloTurnosMs(int intervalo) {
    this->intervaloTurnosMs = intervalo;
}

// ==================================================
// METODOS AUXILIARES
// ==================================================

long long Preset::getQuantidadeTotalAnimais() const {

    return static_cast<long long>(quantidadeRaposas)
         + quantidadeAguias
         + quantidadeCobras
         + quantidadeGalinhas
         + quantidadeCoelhos;
}

long long Preset::getQuantidadeTotalSeresVivos() const {

    return getQuantidadeTotalAnimais()
         + quantidadePlantas;
}

long long Preset::getCapacidadeMapa() const {

    return static_cast<long long>(largura) * altura;
}

// ==================================================
// VALIDACAO
// ==================================================

bool Preset::validar() const {

    // Valida o nome

    if (nome.empty()) {
        return false;
    }

    // Impede caracteres que quebram o formato TXT

    if (nome.find_first_of(";\r\n") !=
        std::string::npos) {

        return false;
    }

    // Valida as dimensoes do mapa

    if (largura <= 0 || altura <= 0) {
        return false;
    }

    // Valida o limite de turnos
    // Zero representa ausencia de limite

    if (limiteTurnos < 0) {
        return false;
    }

    // Valida as populacoes

    if (quantidadeRaposas < 0 ||
        quantidadeAguias < 0 ||
        quantidadeCobras < 0 ||
        quantidadeGalinhas < 0 ||
        quantidadeCoelhos < 0 ||
        quantidadePlantas < 0) {

        return false;
    }

    // O mapa admite um animal e uma planta na mesma celula.
    // Cada camada, entretanto, continua limitada a uma entidade por celula.
    if (getQuantidadeTotalAnimais() > getCapacidadeMapa() ||
        quantidadePlantas > getCapacidadeMapa()) {
        return false;
    }

    // Valida o intervalo entre turnos

    if (intervaloTurnosMs <= 0) {
        return false;
    }

    return true;
}

void Preset::print() const {

    std::cout << "nome : " << nome <<  std::endl;
    std::cout << "largura : " << largura <<    std::endl;
    std::cout << "altura : " << altura <<  std::endl;
    std::cout << "limiteTurnos : " << limiteTurnos <<  std::endl;
    std::cout << "quantidadeRaposas : " << quantidadeRaposas <<    std::endl;
    std::cout << "quantidadeAguias : " << quantidadeAguias <<  std::endl;
    std::cout << "quantidadeCobras : " << quantidadeCobras <<  std::endl;
    std::cout << "quantidadeGalinhas : " << quantidadeGalinhas <<  std::endl;
    std::cout << "quantidadeCoelhos : " << quantidadeCoelhos <<    std::endl;
    std::cout << "quantidadePlantas : " << quantidadePlantas <<    std::endl;
    std::cout << "encerrarPorExtincao : " << encerrarPorExtincao <<    std::endl;
    std::cout << "encerrarPorCadeiaQuebrada : " << encerrarPorCadeiaQuebrada <<    std::endl;
    std::cout << "modoAutomatico : " << modoAutomatico <<  std::endl;
    std::cout << "intervaloTurnosMs : " << intervaloTurnosMs <<    std::endl;
}