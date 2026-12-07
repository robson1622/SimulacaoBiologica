#pragma once

#include "Preset.hpp"
#include "Simulacao/GerenciadorSimulacao.hpp"
#include "Paineis/GerenciadorDePaineis.h"
#include "Persistencia/GerenciadorDePersistencia.hpp"

class GerenciadorPrincipal {
private:
    Paineis::GerenciadorDePaineis gPaineis;
    Simulacao::GerenciadorSimulacao gSimulacao;
    Persistencia::GerenciadorDePersistencia gPersistencia;
    Preset preset;

    bool executando = false;

public:
    GerenciadorPrincipal();
    ~GerenciadorPrincipal() = default;

    void renderizar();
    void run();
};