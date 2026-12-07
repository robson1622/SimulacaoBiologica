#include "SimulacaoDaoSqlite.hpp"

#include "../../Simulacao/Animal.hpp"
#include "../../Simulacao/Vegetal.hpp"
#include "../../Simulacao/Especie.hpp"

#include <filesystem>
#include <stdexcept>
#include <utility>

namespace Persistencia {
namespace {

void verificar(int codigo, sqlite3* banco, const char* operacao) {
    if (codigo != SQLITE_OK && codigo != SQLITE_DONE && codigo != SQLITE_ROW) {
        throw std::runtime_error(std::string(operacao) + ": " + sqlite3_errmsg(banco));
    }
}

class Statement {
    sqlite3_stmt* stmt = nullptr;
public:
    Statement(sqlite3* banco, const char* sql) {
        verificar(sqlite3_prepare_v2(banco, sql, -1, &stmt, nullptr), banco, "Preparar SQL");
    }
    ~Statement() { if (stmt) sqlite3_finalize(stmt); }
    sqlite3_stmt* get() const { return stmt; }
};

void texto(sqlite3_stmt* st, int coluna, std::string& destino) {
    const auto* valor = reinterpret_cast<const char*>(sqlite3_column_text(st, coluna));
    destino = valor ? valor : "";
}

const char* nomeEspecie(Simulacao::Especie especie) {
    using Simulacao::Especie;
    switch (especie) {
        case Especie::RAPOSA: return "Raposa";
        case Especie::AGUIA: return "Aguia";
        case Especie::COBRA: return "Cobra";
        case Especie::GALINHA: return "Galinha";
        case Especie::COELHO: return "Coelho";
        case Especie::PLANTA: return "Planta";
    }
    return "Desconhecida";
}

void carregarPresetDaLinha(sqlite3_stmt* st, Preset& p, int base = 0) {
    std::string nome;
    texto(st, base, nome);
    p.setNome(nome);
    p.setLargura(sqlite3_column_int(st, base + 1));
    p.setAltura(sqlite3_column_int(st, base + 2));
    p.setLimiteTurnos(sqlite3_column_int(st, base + 3));
    p.setQuantidadeRaposas(sqlite3_column_int(st, base + 4));
    p.setQuantidadeAguias(sqlite3_column_int(st, base + 5));
    p.setQuantidadeCobras(sqlite3_column_int(st, base + 6));
    p.setQuantidadeGalinhas(sqlite3_column_int(st, base + 7));
    p.setQuantidadeCoelhos(sqlite3_column_int(st, base + 8));
    p.setQuantidadePlantas(sqlite3_column_int(st, base + 9));
    p.setEncerrarPorExtincao(sqlite3_column_int(st, base + 10) != 0);
    p.setEncerrarPorCadeiaQuebrada(sqlite3_column_int(st, base + 11) != 0);
    p.setModoAutomatico(sqlite3_column_int(st, base + 12) != 0);
    p.setIntervaloTurnosMs(sqlite3_column_int(st, base + 13));
}

} // namespace

SimulacaoDaoSqlite::SimulacaoDaoSqlite(const std::string& caminhoBanco)
    : caminhoBanco(caminhoBanco) {
    const std::filesystem::path caminho(caminhoBanco);
    if (!caminho.parent_path().empty())
        std::filesystem::create_directories(caminho.parent_path());
    verificar(sqlite3_open_v2(caminhoBanco.c_str(), &banco,
        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX, nullptr),
        banco, "Abrir banco SQLite");
    sqlite3_busy_timeout(banco, 5000);
    verificar(sqlite3_exec(banco, "PRAGMA foreign_keys=ON;", nullptr, nullptr, nullptr),
        banco, "Ativar chaves estrangeiras");
    criarTabelas();
}

SimulacaoDaoSqlite::~SimulacaoDaoSqlite() {
    if (banco) sqlite3_close(banco);
}

void SimulacaoDaoSqlite::criarTabelas() {
    const char* sql = R"SQL(
        -- A tabela de presets tambem e garantida aqui para permitir consultar
        -- um banco novo diretamente pelo DAO de simulacoes.
        CREATE TABLE IF NOT EXISTS presets (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            nome TEXT NOT NULL,
            largura INTEGER NOT NULL CHECK(largura > 0),
            altura INTEGER NOT NULL CHECK(altura > 0),
            limite_turnos INTEGER NOT NULL CHECK(limite_turnos >= 0),
            raposas INTEGER NOT NULL CHECK(raposas >= 0),
            aguias INTEGER NOT NULL CHECK(aguias >= 0),
            cobras INTEGER NOT NULL CHECK(cobras >= 0),
            galinhas INTEGER NOT NULL CHECK(galinhas >= 0),
            coelhos INTEGER NOT NULL CHECK(coelhos >= 0),
            plantas INTEGER NOT NULL CHECK(plantas >= 0),
            encerrar_extincao INTEGER NOT NULL CHECK(encerrar_extincao IN (0,1)),
            encerrar_cadeia INTEGER NOT NULL CHECK(encerrar_cadeia IN (0,1)),
            modo_automatico INTEGER NOT NULL CHECK(modo_automatico IN (0,1)),
            intervalo_ms INTEGER NOT NULL CHECK(intervalo_ms > 0)
        );
        CREATE TABLE IF NOT EXISTS simulacoes (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            preset_id INTEGER NOT NULL REFERENCES presets(id),
            data_inicio TEXT NOT NULL DEFAULT (datetime('now','localtime')),
            data_fim TEXT,
            diretorio_txt TEXT NOT NULL,
            turno_final INTEGER NOT NULL DEFAULT 0,
            motivo_encerramento TEXT
        );
        CREATE INDEX IF NOT EXISTS idx_simulacoes_preset ON simulacoes(preset_id);
        CREATE TABLE IF NOT EXISTS animais (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            simulacao_id INTEGER NOT NULL REFERENCES simulacoes(id) ON DELETE CASCADE,
            id_local INTEGER NOT NULL,
            especie INTEGER NOT NULL CHECK(especie BETWEEN 0 AND 4),
            x INTEGER NOT NULL,
            y INTEGER NOT NULL,
            energia INTEGER NOT NULL,
            velocidade_maxima INTEGER NOT NULL,
            raio_visao INTEGER NOT NULL,
            alcance_ataque INTEGER NOT NULL,
            taxa_reproducao REAL NOT NULL,
            UNIQUE(simulacao_id,id_local)
        );
        CREATE INDEX IF NOT EXISTS idx_animais_simulacao ON animais(simulacao_id);
        CREATE TABLE IF NOT EXISTS vegetais (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            simulacao_id INTEGER NOT NULL REFERENCES simulacoes(id) ON DELETE CASCADE,
            id_local INTEGER NOT NULL,
            x INTEGER NOT NULL,
            y INTEGER NOT NULL,
            energia INTEGER NOT NULL,
            energia_por_turno INTEGER NOT NULL,
            energia_minima_reproducao INTEGER NOT NULL,
            energia_por_semente INTEGER NOT NULL,
            quantidade_maxima_sementes INTEGER NOT NULL,
            raio_dispersao INTEGER NOT NULL,
            taxa_reproducao REAL NOT NULL,
            UNIQUE(simulacao_id,id_local)
        );
        CREATE INDEX IF NOT EXISTS idx_vegetais_simulacao ON vegetais(simulacao_id);
        CREATE TABLE IF NOT EXISTS eventos (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            simulacao_id INTEGER NOT NULL REFERENCES simulacoes(id) ON DELETE CASCADE,
            turno INTEGER NOT NULL,
            mensagem TEXT NOT NULL
        );
        CREATE INDEX IF NOT EXISTS idx_eventos_simulacao ON eventos(simulacao_id,id);
    )SQL";
    verificar(sqlite3_exec(banco, sql, nullptr, nullptr, nullptr), banco, "Criar tabelas da simulacao");
}

int SimulacaoDaoSqlite::iniciarExecucao(int idPreset, const std::string& diretorioTxt) {
    Statement st(banco, "INSERT INTO simulacoes (preset_id,diretorio_txt) VALUES (?,?)");
    sqlite3_bind_int(st.get(), 1, idPreset);
    sqlite3_bind_text(st.get(), 2, diretorioTxt.c_str(), -1, SQLITE_TRANSIENT);
    verificar(sqlite3_step(st.get()), banco, "Registrar execucao");
    return static_cast<int>(sqlite3_last_insert_rowid(banco));
}

bool SimulacaoDaoSqlite::salvarEventos(
    int idExecucao, int turno, const std::vector<std::string>& eventos
) {
    if (idExecucao <= 0) return false;
    if (eventos.empty()) return true;
    try {
        verificar(sqlite3_exec(banco, "BEGIN IMMEDIATE", nullptr, nullptr, nullptr), banco, "Iniciar transacao de eventos");
        Statement st(banco, "INSERT INTO eventos (simulacao_id,turno,mensagem) VALUES (?,?,?)");
        for (const auto& evento : eventos) {
            if (evento.empty() || evento.find_first_of("\r\n\0") != std::string::npos) {
                throw std::runtime_error("Evento vazio ou invalido");
            }
            sqlite3_reset(st.get());
            sqlite3_clear_bindings(st.get());
            sqlite3_bind_int(st.get(), 1, idExecucao);
            sqlite3_bind_int(st.get(), 2, turno);
            sqlite3_bind_text(st.get(), 3, evento.c_str(), -1, SQLITE_TRANSIENT);
            verificar(sqlite3_step(st.get()), banco, "Salvar evento");
        }
        verificar(sqlite3_exec(banco, "COMMIT", nullptr, nullptr, nullptr), banco, "Confirmar eventos");
        return true;
    } catch (...) {
        sqlite3_exec(banco, "ROLLBACK", nullptr, nullptr, nullptr);
        return false;
    }
}

bool SimulacaoDaoSqlite::finalizarExecucao(
    int idExecucao,
    int turnoFinal,
    const std::string& motivo,
    const std::list<std::unique_ptr<Simulacao::SerVivo>>& seresVivos
) {
    if (idExecucao <= 0) return false;
    try {
        verificar(sqlite3_exec(banco, "BEGIN IMMEDIATE", nullptr, nullptr, nullptr), banco, "Iniciar transacao final");
        {
            Statement apagarAnimais(banco, "DELETE FROM animais WHERE simulacao_id=?");
            sqlite3_bind_int(apagarAnimais.get(), 1, idExecucao);
            verificar(sqlite3_step(apagarAnimais.get()), banco, "Limpar snapshot de animais");
            Statement apagarVegetais(banco, "DELETE FROM vegetais WHERE simulacao_id=?");
            sqlite3_bind_int(apagarVegetais.get(), 1, idExecucao);
            verificar(sqlite3_step(apagarVegetais.get()), banco, "Limpar snapshot de vegetais");
        }

        Statement animalSt(banco, "INSERT INTO animais (simulacao_id,id_local,especie,x,y,energia,velocidade_maxima,raio_visao,alcance_ataque,taxa_reproducao) VALUES (?,?,?,?,?,?,?,?,?,?)");
        Statement vegetalSt(banco, "INSERT INTO vegetais (simulacao_id,id_local,x,y,energia,energia_por_turno,energia_minima_reproducao,energia_por_semente,quantidade_maxima_sementes,raio_dispersao,taxa_reproducao) VALUES (?,?,?,?,?,?,?,?,?,?,?)");
        int idAnimal = 0;
        int idVegetal = 0;
        for (const auto& ser : seresVivos) {
            if (!ser) throw std::runtime_error("Ser vivo nulo no snapshot final");
            if (const auto* animal = dynamic_cast<const Simulacao::Animal*>(ser.get())) {
                sqlite3_reset(animalSt.get());
                sqlite3_clear_bindings(animalSt.get());
                sqlite3_bind_int(animalSt.get(), 1, idExecucao);
                sqlite3_bind_int(animalSt.get(), 2, ++idAnimal);
                sqlite3_bind_int(animalSt.get(), 3, static_cast<int>(animal->getEspecie()));
                sqlite3_bind_int(animalSt.get(), 4, animal->getPosicao().getX());
                sqlite3_bind_int(animalSt.get(), 5, animal->getPosicao().getY());
                sqlite3_bind_int(animalSt.get(), 6, animal->getEnergia());
                sqlite3_bind_int(animalSt.get(), 7, animal->getVelocidadeMaxima());
                sqlite3_bind_int(animalSt.get(), 8, animal->getRaioVisao());
                sqlite3_bind_int(animalSt.get(), 9, animal->getAlcanceAtaque());
                sqlite3_bind_double(animalSt.get(), 10, animal->getTaxaReproducao());
                verificar(sqlite3_step(animalSt.get()), banco, "Salvar animal final");
            } else if (const auto* vegetal = dynamic_cast<const Simulacao::Vegetal*>(ser.get())) {
                sqlite3_reset(vegetalSt.get());
                sqlite3_clear_bindings(vegetalSt.get());
                sqlite3_bind_int(vegetalSt.get(), 1, idExecucao);
                sqlite3_bind_int(vegetalSt.get(), 2, ++idVegetal);
                sqlite3_bind_int(vegetalSt.get(), 3, vegetal->getPosicao().getX());
                sqlite3_bind_int(vegetalSt.get(), 4, vegetal->getPosicao().getY());
                sqlite3_bind_int(vegetalSt.get(), 5, vegetal->getEnergia());
                sqlite3_bind_int(vegetalSt.get(), 6, vegetal->getEnergiaPorTurno());
                sqlite3_bind_int(vegetalSt.get(), 7, vegetal->getEnergiaMinimaReproducao());
                sqlite3_bind_int(vegetalSt.get(), 8, vegetal->getEnergiaPorSemente());
                sqlite3_bind_int(vegetalSt.get(), 9, vegetal->getQuantidadeMaximaSementes());
                sqlite3_bind_int(vegetalSt.get(), 10, vegetal->getRaioDispersao());
                sqlite3_bind_double(vegetalSt.get(), 11, vegetal->getTaxaReproducao());
                verificar(sqlite3_step(vegetalSt.get()), banco, "Salvar vegetal final");
            } else {
                throw std::runtime_error("Tipo de ser vivo desconhecido no snapshot final");
            }
        }

        Statement atualizar(banco, "UPDATE simulacoes SET data_fim=datetime('now','localtime'),turno_final=?,motivo_encerramento=? WHERE id=?");
        sqlite3_bind_int(atualizar.get(), 1, turnoFinal);
        sqlite3_bind_text(atualizar.get(), 2, motivo.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(atualizar.get(), 3, idExecucao);
        verificar(sqlite3_step(atualizar.get()), banco, "Finalizar execucao");
        if (sqlite3_changes(banco) != 1) throw std::runtime_error("Execucao nao encontrada");

        verificar(sqlite3_exec(banco, "COMMIT", nullptr, nullptr, nullptr), banco, "Confirmar snapshot final");
        return true;
    } catch (...) {
        sqlite3_exec(banco, "ROLLBACK", nullptr, nullptr, nullptr);
        return false;
    }
}

std::vector<ResumoExecucao> SimulacaoDaoSqlite::listarExecucoes() const {
    std::vector<ResumoExecucao> resultado;
    const char* sql = R"SQL(
        SELECT s.id,p.nome,s.data_inicio,COALESCE(s.data_fim,''),s.diretorio_txt,
               COALESCE(s.motivo_encerramento,''),s.turno_final,p.largura,p.altura
        FROM simulacoes s INNER JOIN presets p ON p.id=s.preset_id
        ORDER BY s.id DESC
    )SQL";
    Statement st(banco, sql);
    int rc;
    while ((rc = sqlite3_step(st.get())) == SQLITE_ROW) {
        ResumoExecucao r;
        r.id = sqlite3_column_int(st.get(), 0);
        texto(st.get(), 1, r.nomePreset);
        texto(st.get(), 2, r.dataInicio);
        texto(st.get(), 3, r.dataFim);
        texto(st.get(), 4, r.diretorioTxt);
        texto(st.get(), 5, r.motivoEncerramento);
        r.turnoFinal = sqlite3_column_int(st.get(), 6);
        r.largura = sqlite3_column_int(st.get(), 7);
        r.altura = sqlite3_column_int(st.get(), 8);
        resultado.push_back(std::move(r));
    }
    verificar(rc, banco, "Listar execucoes");
    return resultado;
}

bool SimulacaoDaoSqlite::carregarDetalhes(int idExecucao, DetalhesExecucao& d) const {
    try {
        const char* sqlResumo = R"SQL(
            SELECT s.id,p.nome,s.data_inicio,COALESCE(s.data_fim,''),s.diretorio_txt,
                   COALESCE(s.motivo_encerramento,''),s.turno_final,p.largura,p.altura,
                   p.nome,p.largura,p.altura,p.limite_turnos,p.raposas,p.aguias,p.cobras,
                   p.galinhas,p.coelhos,p.plantas,p.encerrar_extincao,p.encerrar_cadeia,
                   p.modo_automatico,p.intervalo_ms
            FROM simulacoes s INNER JOIN presets p ON p.id=s.preset_id WHERE s.id=?
        )SQL";
        Statement resumo(banco, sqlResumo);
        sqlite3_bind_int(resumo.get(), 1, idExecucao);
        const int rc = sqlite3_step(resumo.get());
        if (rc == SQLITE_DONE) return false;
        verificar(rc, banco, "Carregar resumo");
        d = DetalhesExecucao{};
        d.resumo.id = sqlite3_column_int(resumo.get(), 0);
        texto(resumo.get(), 1, d.resumo.nomePreset);
        texto(resumo.get(), 2, d.resumo.dataInicio);
        texto(resumo.get(), 3, d.resumo.dataFim);
        texto(resumo.get(), 4, d.resumo.diretorioTxt);
        texto(resumo.get(), 5, d.resumo.motivoEncerramento);
        d.resumo.turnoFinal = sqlite3_column_int(resumo.get(), 6);
        d.resumo.largura = sqlite3_column_int(resumo.get(), 7);
        d.resumo.altura = sqlite3_column_int(resumo.get(), 8);
        carregarPresetDaLinha(resumo.get(), d.preset, 9);

        Statement animais(banco, "SELECT id_local,especie,x,y,energia,velocidade_maxima,raio_visao,alcance_ataque,taxa_reproducao FROM animais WHERE simulacao_id=? ORDER BY id_local");
        sqlite3_bind_int(animais.get(), 1, idExecucao);
        int passo;
        while ((passo = sqlite3_step(animais.get())) == SQLITE_ROW) {
            AnimalPersistido a;
            a.id = sqlite3_column_int(animais.get(), 0);
            a.especie = nomeEspecie(static_cast<Simulacao::Especie>(sqlite3_column_int(animais.get(), 1)));
            a.x = sqlite3_column_int(animais.get(), 2);
            a.y = sqlite3_column_int(animais.get(), 3);
            a.energia = sqlite3_column_int(animais.get(), 4);
            a.velocidadeMaxima = sqlite3_column_int(animais.get(), 5);
            a.raioVisao = sqlite3_column_int(animais.get(), 6);
            a.alcanceAtaque = sqlite3_column_int(animais.get(), 7);
            a.taxaReproducao = sqlite3_column_double(animais.get(), 8);
            d.animais.push_back(std::move(a));
        }
        verificar(passo, banco, "Carregar animais");

        Statement vegetais(banco, "SELECT id_local,x,y,energia,energia_por_turno,energia_minima_reproducao,energia_por_semente,quantidade_maxima_sementes,raio_dispersao,taxa_reproducao FROM vegetais WHERE simulacao_id=? ORDER BY id_local");
        sqlite3_bind_int(vegetais.get(), 1, idExecucao);
        while ((passo = sqlite3_step(vegetais.get())) == SQLITE_ROW) {
            VegetalPersistido v;
            v.id = sqlite3_column_int(vegetais.get(), 0);
            v.x = sqlite3_column_int(vegetais.get(), 1);
            v.y = sqlite3_column_int(vegetais.get(), 2);
            v.energia = sqlite3_column_int(vegetais.get(), 3);
            v.energiaPorTurno = sqlite3_column_int(vegetais.get(), 4);
            v.energiaMinimaReproducao = sqlite3_column_int(vegetais.get(), 5);
            v.energiaPorSemente = sqlite3_column_int(vegetais.get(), 6);
            v.quantidadeMaximaSementes = sqlite3_column_int(vegetais.get(), 7);
            v.raioDispersao = sqlite3_column_int(vegetais.get(), 8);
            v.taxaReproducao = sqlite3_column_double(vegetais.get(), 9);
            d.vegetais.push_back(std::move(v));
        }
        verificar(passo, banco, "Carregar vegetais");

        Statement eventos(banco, "SELECT id,turno,mensagem FROM eventos WHERE simulacao_id=? ORDER BY id");
        sqlite3_bind_int(eventos.get(), 1, idExecucao);
        while ((passo = sqlite3_step(eventos.get())) == SQLITE_ROW) {
            EventoPersistido e;
            e.id = sqlite3_column_int(eventos.get(), 0);
            e.turno = sqlite3_column_int(eventos.get(), 1);
            texto(eventos.get(), 2, e.mensagem);
            d.eventos.push_back(std::move(e));
        }
        verificar(passo, banco, "Carregar eventos");
        return true;
    } catch (...) {
        return false;
    }
}

} // namespace Persistencia
