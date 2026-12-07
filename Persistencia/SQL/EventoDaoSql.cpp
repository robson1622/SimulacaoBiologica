#include "EventoDaoSql.hpp"
#include <cmath>
namespace Persistencia {
namespace {

bool valido(const std::string& o) {
    return !o.empty() && o.find_first_not_of(" \t")!=std::string::npos && o.find_first_of("\r\n")==std::string::npos && o.find('\0')==std::string::npos;
}

void preencher(Statement& q,const std::string& o) {
    q.bind(1, o);
}

std::unique_ptr<std::string> ler(Statement& q) {
    return std::make_unique<std::string>(q.texto(0));
    }
}

EventoDaoSql::EventoDaoSql(BancoDeDados& banco): banco(banco) {
    banco.executar("CREATE TABLE IF NOT EXISTS eventos(id INTEGER PRIMARY KEY AUTOINCREMENT CHECK(id<=2147483647),evento TEXT NOT NULL)");
    }

std::unique_ptr<std::string> EventoDaoSql::read(int id) {
    Statement q(banco,"SELECT evento FROM eventos WHERE id=?");
    q.bind(1,id);
    return q.next()?ler(q):nullptr;
}

std::list<std::unique_ptr<std::string>> EventoDaoSql::readList() {
    Statement q(banco,"SELECT evento FROM eventos ORDER BY id");
    std::list<std::unique_ptr<std::string>> r;
    while(q.next()) r.push_back(ler(q));
    return r;
}

bool EventoDaoSql::save(const std::string& o) {
    try { if(!valido(o))return false;
        Statement q(banco,"INSERT INTO eventos(evento) VALUES(?)");
        preencher(q,o);
        q.next();
        return true;
    } catch(const std::exception&) {
        return false;}
    
}

bool EventoDaoSql::remove(int id) {
    try { Statement q(banco,"DELETE FROM eventos WHERE id=?");
        q.bind(1,id);
        q.next();
        return sqlite3_changes(banco.get())>0;
    } 
    catch(const std::exception&) {
        return false;
    }
}

bool EventoDaoSql::update(int id,const std::string& o) {
    try { if(!valido(o))return false;
        Statement q(banco,"UPDATE eventos SET evento=? WHERE id=?");
        preencher(q,o);
        q.bind(2,id);
        q.next();
        return sqlite3_changes(banco.get())>0;
    }
    catch(const std::exception&) {
        return false;}
    
}
bool EventoDaoSql::saveList(const std::vector<std::string>& eventos) {
    for(const auto& e:eventos) if(!valido(e)) return false;
        bool iniciou=false;
        try { banco.executar("BEGIN IMMEDIATE");
        iniciou=true;
        for(const auto& e:eventos) if(!save(e)) throw std::runtime_error("Falha evento");
        banco.executar("COMMIT");
        return true;
    }
    catch(const std::exception&) { if(iniciou) { try { banco.executar("ROLLBACK");
    } catch(...) {} } return false;
}
}
}
