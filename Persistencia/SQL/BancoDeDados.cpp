#include "BancoDeDados.hpp"
#include <filesystem>
#include <limits>

namespace Persistencia {
BancoDeDados::BancoDeDados(const std::string& caminho) {
    auto pai = std::filesystem::path(caminho).parent_path();
    if (!pai.empty()) std::filesystem::create_directories(pai);
    sqlite3* raw = nullptr;
    int rc = sqlite3_open(caminho.c_str(), &raw);
    db.reset(raw);
    if (rc != SQLITE_OK) throw std::runtime_error(raw ? sqlite3_errmsg(raw) : "Falha SQLite");
    if (sqlite3_busy_timeout(get(), 5000) != SQLITE_OK) throw std::runtime_error(sqlite3_errmsg(get()));
    executar("PRAGMA foreign_keys=ON");
}

void BancoDeDados::executar(const std::string& sql) {
    if (sqlite3_exec(get(), sql.c_str(), nullptr, nullptr, nullptr) != SQLITE_OK)
        throw std::runtime_error(sqlite3_errmsg(get()));
}

Statement::Statement(BancoDeDados& banco, const std::string& sql): db(banco.get()) {
    sqlite3_stmt* raw = nullptr;
    int rc = sqlite3_prepare_v2(db, sql.c_str(), -1, &raw, nullptr);
    stmt.reset(raw); check(rc);
}

void Statement::check(int rc) const {
    if (rc != SQLITE_OK) throw std::runtime_error(sqlite3_errmsg(db));
}

void Statement::bind(int i,int v) {
    check(sqlite3_bind_int(stmt.get(),i,v));
}

void Statement::bind(int i,double v) {
    check(sqlite3_bind_double(stmt.get(),i,v));
}

void Statement::bind(int i,const std::string& v) {
    if(v.size()>static_cast<std::size_t>(std::numeric_limits<int>::max())) throw std::length_error("Texto muito longo");
    check(sqlite3_bind_text(stmt.get(),i,v.data(),static_cast<int>(v.size()),SQLITE_TRANSIENT));
}

bool Statement::next() {
    int rc=sqlite3_step(stmt.get());
    if(rc==SQLITE_ROW)
        return true;
    if(rc==SQLITE_DONE)
        return false;
    throw std::runtime_error(sqlite3_errmsg(db)); }

int Statement::inteiro(int i) const {
    auto v=sqlite3_column_int64(stmt.get(),i);
    if(v<std::numeric_limits<int>::min() || v>std::numeric_limits<int>::max()) throw std::overflow_error("Inteiro fora do limite");
        return static_cast<int>(v);
}

double Statement::real(int i) const {
    return sqlite3_column_double(stmt.get(),i);
}

std::string Statement::texto(int i) const {
    auto v=sqlite3_column_text(stmt.get(),i);
    if(!v) throw std::runtime_error("Texto nulo");
        return std::string(reinterpret_cast<const char*>(v),sqlite3_column_bytes(stmt.get(),i));
}
}
