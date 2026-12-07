#include "AnimalDaoSql.hpp"
#include <cmath>
namespace Persistencia {
namespace {
bool valido(const Simulacao::Animal& o) { return o.getEnergia()>0 && o.getPosicao().getX()>=0 && o.getPosicao().getY()>=0; }
void preencher(Statement& q,const Simulacao::Animal& o) {
    q.bind(1, static_cast<int>(o.getEspecie()));
    q.bind(2, o.getPosicao().getX());
    q.bind(3, o.getPosicao().getY());
    q.bind(4, o.getEnergia());
    q.bind(5, o.getVelocidadeMaxima());
    q.bind(6, o.getRaioVisao());
    q.bind(7, o.getAlcanceAtaque());
    q.bind(8, o.getTaxaReproducao());
}
std::unique_ptr<Simulacao::Animal> ler(Statement& q) {
    auto o=std::make_unique<Simulacao::Animal>(Vetor(q.inteiro(1),q.inteiro(2)),static_cast<Simulacao::Especie>(q.inteiro(0)),q.inteiro(3));
    o->setVelocidadeMaxima(q.inteiro(4)); o->setRaioVisao(q.inteiro(5)); o->setAlcanceAtaque(q.inteiro(6)); o->setTaxaReproducao(q.real(7)); return o;
}
}
AnimalDaoSql::AnimalDaoSql(BancoDeDados& banco): banco(banco) {
    banco.executar("CREATE TABLE IF NOT EXISTS animais(id INTEGER PRIMARY KEY AUTOINCREMENT CHECK(id<=2147483647),especie INTEGER NOT NULL,x INTEGER NOT NULL,y INTEGER NOT NULL,energia INTEGER NOT NULL,velocidade INTEGER NOT NULL,visao INTEGER NOT NULL,ataque INTEGER NOT NULL,taxa REAL NOT NULL)");
}
std::unique_ptr<Simulacao::Animal> AnimalDaoSql::read(int id) {
    Statement q(banco,"SELECT especie,x,y,energia,velocidade,visao,ataque,taxa FROM animais WHERE id=?"); q.bind(1,id); return q.next()?ler(q):nullptr;
}
std::list<std::unique_ptr<Simulacao::Animal>> AnimalDaoSql::readList() {
    Statement q(banco,"SELECT especie,x,y,energia,velocidade,visao,ataque,taxa FROM animais ORDER BY id"); std::list<std::unique_ptr<Simulacao::Animal>> r; while(q.next()) r.push_back(ler(q)); return r;
}
bool AnimalDaoSql::save(const Simulacao::Animal& o) {
    try { if(!valido(o))return false; Statement q(banco,"INSERT INTO animais(especie,x,y,energia,velocidade,visao,ataque,taxa) VALUES(?,?,?,?,?,?,?,?)"); preencher(q,o); q.next(); return true; } catch(const std::exception&) {return false;}
}
bool AnimalDaoSql::remove(int id) {
    try { Statement q(banco,"DELETE FROM animais WHERE id=?"); q.bind(1,id); q.next(); return sqlite3_changes(banco.get())>0; } catch(const std::exception&) {return false;}
}
bool AnimalDaoSql::update(int id,const Simulacao::Animal& o) {
    try { if(!valido(o))return false; Statement q(banco,"UPDATE animais SET especie=?,x=?,y=?,energia=?,velocidade=?,visao=?,ataque=?,taxa=? WHERE id=?"); preencher(q,o); q.bind(9,id); q.next(); return sqlite3_changes(banco.get())>0; } catch(const std::exception&) {return false;}
}
}
