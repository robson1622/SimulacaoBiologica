#ifndef GERENCIADOR_PRINCIPAL_HPP
#define GERENCIADOR_PRINCIPAL_HPP

#include "Preset.hpp"
#include "Paineis/GerenciadorDePaineis.h"
#include "Simulacao/GerenciadorSimulacao.hpp"
#include "Persistencia/GerenciadorDePersistencia.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

// Fachada de alto nivel da aplicacao. Coordena os gerenciadores especializados,
// sem implementar interface, regras biologicas ou acesso direto aos DAOs.
class GerenciadorPrincipal {
public:
    int executar();

private:
    static constexpr const char* DIRETORIO_DADOS = "data";
    static constexpr const char* CAMINHO_BANCO = "data/simulacoes.db";

    std::unique_ptr<Preset> presetAtual;
    std::unique_ptr<Simulacao::GerenciadorSimulacao> simulacao;
    std::unique_ptr<Persistencia::GerenciadorDePersistencia> persistenciaExecucao;
    Paineis::GerenciadorDePaineis gerenciadorDePaineis;

    std::string diretorioExecucao;
    std::size_t eventosPersistidos = 0;

    void executarPreset(Persistencia::GerenciadorDePersistencia& catalogo);
    void gerarPopulacaoInicial();
    void persistirNovosEventos();
    void finalizarExecucao(const std::string& motivo);

    static std::string criarDiretorioExecucao();
};

#endif
