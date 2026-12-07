#include "PresetDaoSqlite.hpp"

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

const char* COLUNAS =
    "id,nome,largura,altura,limite_turnos,raposas,aguias,cobras,galinhas,coelhos,plantas,"
    "encerrar_extincao,encerrar_cadeia,modo_automatico,intervalo_ms";

void vincularPreset(sqlite3_stmt* stmt, const Preset& p, int deslocamento = 1) {
    sqlite3_bind_text(stmt, deslocamento++, p.getNome().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, deslocamento++, p.getLargura());
    sqlite3_bind_int(stmt, deslocamento++, p.getAltura());
    sqlite3_bind_int(stmt, deslocamento++, p.getLimiteTurnos());
    sqlite3_bind_int(stmt, deslocamento++, p.getQuantidadeRaposas());
    sqlite3_bind_int(stmt, deslocamento++, p.getQuantidadeAguias());
    sqlite3_bind_int(stmt, deslocamento++, p.getQuantidadeCobras());
    sqlite3_bind_int(stmt, deslocamento++, p.getQuantidadeGalinhas());
    sqlite3_bind_int(stmt, deslocamento++, p.getQuantidadeCoelhos());
    sqlite3_bind_int(stmt, deslocamento++, p.getQuantidadePlantas());
    sqlite3_bind_int(stmt, deslocamento++, p.getEncerrarPorExtincao() ? 1 : 0);
    sqlite3_bind_int(stmt, deslocamento++, p.getEncerrarPorCadeiaQuebrada() ? 1 : 0);
    sqlite3_bind_int(stmt, deslocamento++, p.getModoAutomatico() ? 1 : 0);
    sqlite3_bind_int(stmt, deslocamento, p.getIntervaloTurnosMs());
}

} // namespace

PresetDaoSqlite::PresetDaoSqlite(const std::string& caminhoBanco)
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
    criarTabela();
}

PresetDaoSqlite::~PresetDaoSqlite() {
    if (banco) sqlite3_close(banco);
}

void PresetDaoSqlite::criarTabela() {
    const char* sql = R"SQL(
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
    )SQL";
    verificar(sqlite3_exec(banco, sql, nullptr, nullptr, nullptr), banco, "Criar tabela presets");
}

std::unique_ptr<Preset> PresetDaoSqlite::lerLinha(sqlite3_stmt* stmt) const {
    auto p = std::make_unique<Preset>();
    const auto* nome = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
    p->setNome(nome ? nome : "");
    p->setLargura(sqlite3_column_int(stmt, 2));
    p->setAltura(sqlite3_column_int(stmt, 3));
    p->setLimiteTurnos(sqlite3_column_int(stmt, 4));
    p->setQuantidadeRaposas(sqlite3_column_int(stmt, 5));
    p->setQuantidadeAguias(sqlite3_column_int(stmt, 6));
    p->setQuantidadeCobras(sqlite3_column_int(stmt, 7));
    p->setQuantidadeGalinhas(sqlite3_column_int(stmt, 8));
    p->setQuantidadeCoelhos(sqlite3_column_int(stmt, 9));
    p->setQuantidadePlantas(sqlite3_column_int(stmt, 10));
    p->setEncerrarPorExtincao(sqlite3_column_int(stmt, 11) != 0);
    p->setEncerrarPorCadeiaQuebrada(sqlite3_column_int(stmt, 12) != 0);
    p->setModoAutomatico(sqlite3_column_int(stmt, 13) != 0);
    p->setIntervaloTurnosMs(sqlite3_column_int(stmt, 14));
    if (!p->validar()) throw std::runtime_error("Preset invalido no banco SQLite");
    return p;
}

std::unique_ptr<Preset> PresetDaoSqlite::read(int id) {
    Statement st(banco, (std::string("SELECT ") + COLUNAS + " FROM presets WHERE id=?").c_str());
    sqlite3_bind_int(st.get(), 1, id);
    const int rc = sqlite3_step(st.get());
    if (rc == SQLITE_DONE) return nullptr;
    verificar(rc, banco, "Ler preset");
    return lerLinha(st.get());
}

std::list<std::unique_ptr<Preset>> PresetDaoSqlite::readList() {
    std::list<std::unique_ptr<Preset>> resultado;
    Statement st(banco, (std::string("SELECT ") + COLUNAS + " FROM presets ORDER BY id").c_str());
    int rc;
    while ((rc = sqlite3_step(st.get())) == SQLITE_ROW)
        resultado.push_back(lerLinha(st.get()));
    verificar(rc, banco, "Listar presets");
    return resultado;
}

int PresetDaoSqlite::saveAndGetId(const Preset& p) {
    if (!p.validar()) return -1;
    const char* sql = "INSERT INTO presets (nome,largura,altura,limite_turnos,raposas,aguias,cobras,galinhas,coelhos,plantas,encerrar_extincao,encerrar_cadeia,modo_automatico,intervalo_ms) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
    Statement st(banco, sql);
    vincularPreset(st.get(), p);
    verificar(sqlite3_step(st.get()), banco, "Salvar preset");
    return static_cast<int>(sqlite3_last_insert_rowid(banco));
}

bool PresetDaoSqlite::save(const Preset& p) {
    try { return saveAndGetId(p) > 0; }
    catch (...) { return false; }
}

bool PresetDaoSqlite::remove(int id) {
    try {
        Statement st(banco, "DELETE FROM presets WHERE id=?");
        sqlite3_bind_int(st.get(), 1, id);
        verificar(sqlite3_step(st.get()), banco, "Remover preset");
        return sqlite3_changes(banco) == 1;
    } catch (...) { return false; }
}

bool PresetDaoSqlite::update(int id, const Preset& p) {
    if (!p.validar()) return false;
    try {
        Statement st(banco, "UPDATE presets SET nome=?,largura=?,altura=?,limite_turnos=?,raposas=?,aguias=?,cobras=?,galinhas=?,coelhos=?,plantas=?,encerrar_extincao=?,encerrar_cadeia=?,modo_automatico=?,intervalo_ms=? WHERE id=?");
        vincularPreset(st.get(), p);
        sqlite3_bind_int(st.get(), 15, id);
        verificar(sqlite3_step(st.get()), banco, "Atualizar preset");
        return sqlite3_changes(banco) == 1;
    } catch (...) { return false; }
}

} // namespace Persistencia
