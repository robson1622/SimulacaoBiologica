#pragma once
#include <sqlite3.h>
#include <string>
#include <memory>
#include <stdexcept>
namespace Persistencia {
class BancoDeDados {
    struct Fechar { void operator()(sqlite3* p) const { sqlite3_close_v2(p); } };
    std::unique_ptr<sqlite3, Fechar> db;
public:
    explicit BancoDeDados(const std::string& caminho = "data/simulacao.db");
    sqlite3* get() const { return db.get(); }
    void executar(const std::string& sql);
};
class Statement {
    sqlite3* db;
    struct Finalizar { void operator()(sqlite3_stmt* p) const { sqlite3_finalize(p); } };
    std::unique_ptr<sqlite3_stmt, Finalizar> stmt;
    void check(int rc) const;
public:
    Statement(BancoDeDados& banco, const std::string& sql);
    void bind(int i, int v);
    void bind(int i, double v);
    void bind(int i, const std::string& v);
    bool next();
    int inteiro(int i) const;
    double real(int i) const;
    std::string texto(int i) const;
};
}
