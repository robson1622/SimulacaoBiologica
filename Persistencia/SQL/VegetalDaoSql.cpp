#include "VegetalDaoSql.hpp"
#include <cmath>
namespace Persistencia {
namespace {
bool valido(const Simulacao::Vegetal& o) { return o.getEnergia()>0 && o.getPosicao().getX()>=0 && o.getPosicao().getY()>=0; }
void preencher(Statement& q,const Simulacao::Vegetal& o) {
    q.bind(1, o.getPosicao().getX());
    q.bind(2, o.getPosicao().getY());
    q.bind(3, o.getEnergia());
    q.bind(4, o.getEnergiaPorTurno());
    q.bind(5, o.getEnergiaMinimaReproducao());
    q.bind(6, o.getEnergiaPorSemente());
    q.bind(7, o.getQuantidadeMaximaSementes());
    q.bind(8, o.getRaioDispersao());
    q.bind(9, o.getTaxaReproducao());
}
std::unique_ptr<Simulacao::Vegetal> ler(Statement& q) {
    auto o=std::make_unique<Simulacao::Vegetal>(Vetor(q.inteiro(0),q.inteiro(1)),q.inteiro(2));
    o->setEnergiaPorTurno(q.inteiro(3)); o->setEnergiaMinimaReproducao(q.inteiro(4)); o->setEnergiaPorSemente(q.inteiro(5)); o->setQuantidadeMaximaSementes(q.inteiro(6)); o->setRaioDispersao(q.inteiro(7)); o->setTaxaReproducao(q.real(8)); return o;
}
}
VegetalDaoSql::VegetalDaoSql(BancoDeDados& banco): banco(banco) {
    banco.executar("CREATE TABLE IF NOT EXISTS vegetais(id INTEGER PRIMARY KEY AUTOINCREMENT CHECK(id<=2147483647),x INTEGER NOT NULL,y INTEGER NOT NULL,energia INTEGER NOT NULL,ganho INTEGER NOT NULL,minima INTEGER NOT NULL,semente INTEGER NOT NULL,maxsementes INTEGER NOT NULL,raio INTEGER NOT NULL,taxa REAL NOT NULL)");
}
std::unique_ptr<Simulacao::Vegetal> VegetalDaoSql::read(int id) {
    Statement q(banco,"SELECT x,y,energia,ganho,minima,semente,maxsementes,raio,taxa FROM vegetais WHERE id=?"); q.bind(1,id); return q.next()?ler(q):nullptr;
}
std::list<std::unique_ptr<Simulacao::Vegetal>> VegetalDaoSql::readList() {
    Statement q(banco,"SELECT x,y,energia,ganho,minima,semente,maxsementes,raio,taxa FROM vegetais ORDER BY id"); std::list<std::unique_ptr<Simulacao::Vegetal>> r; while(q.next()) r.push_back(ler(q)); return r;
}
bool VegetalDaoSql::save(const Simulacao::Vegetal& o) {
    try { if(!valido(o))return false; Statement q(banco,"INSERT INTO vegetais(x,y,energia,ganho,minima,semente,maxsementes,raio,taxa) VALUES(?,?,?,?,?,?,?,?,?)"); preencher(q,o); q.next(); return true; } catch(const std::exception&) {return false;}
}
bool VegetalDaoSql::remove(int id) {
    try { Statement q(banco,"DELETE FROM vegetais WHERE id=?"); q.bind(1,id); q.next(); return sqlite3_changes(banco.get())>0; } catch(const std::exception&) {return false;}
}
bool VegetalDaoSql::update(int id,const Simulacao::Vegetal& o) {
    try { if(!valido(o))return false; Statement q(banco,"UPDATE vegetais SET x=?,y=?,energia=?,ganho=?,minima=?,semente=?,maxsementes=?,raio=?,taxa=? WHERE id=?"); preencher(q,o); q.bind(10,id); q.next(); return sqlite3_changes(banco.get())>0; } catch(const std::exception&) {return false;}
}
}
