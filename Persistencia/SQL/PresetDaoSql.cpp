#include "PresetDaoSql.hpp"
#include <cmath>
namespace Persistencia {
namespace {
bool valido(const Preset& o) { return o.validar(); }
void preencher(Statement& q,const Preset& o) {
    q.bind(1, o.getNome());
    q.bind(2, o.getLargura());
    q.bind(3, o.getAltura());
    q.bind(4, o.getLimiteTurnos());
    q.bind(5, o.getQuantidadeRaposas());
    q.bind(6, o.getQuantidadeAguias());
    q.bind(7, o.getQuantidadeCobras());
    q.bind(8, o.getQuantidadeGalinhas());
    q.bind(9, o.getQuantidadeCoelhos());
    q.bind(10, o.getQuantidadePlantas());
    q.bind(11, static_cast<int>(o.getEncerrarPorExtincao()));
    q.bind(12, static_cast<int>(o.getEncerrarPorCadeiaQuebrada()));
    q.bind(13, static_cast<int>(o.getModoAutomatico()));
    q.bind(14, o.getIntervaloTurnosMs());
}
std::unique_ptr<Preset> ler(Statement& q) {
    auto o=std::make_unique<Preset>();
    o->setNome(q.texto(0)); o->setLargura(q.inteiro(1)); o->setAltura(q.inteiro(2)); o->setLimiteTurnos(q.inteiro(3)); o->setQuantidadeRaposas(q.inteiro(4)); o->setQuantidadeAguias(q.inteiro(5)); o->setQuantidadeCobras(q.inteiro(6)); o->setQuantidadeGalinhas(q.inteiro(7)); o->setQuantidadeCoelhos(q.inteiro(8)); o->setQuantidadePlantas(q.inteiro(9)); o->setEncerrarPorExtincao(q.inteiro(10)); o->setEncerrarPorCadeiaQuebrada(q.inteiro(11)); o->setModoAutomatico(q.inteiro(12)); o->setIntervaloTurnosMs(q.inteiro(13)); if(!o->validar()) throw std::runtime_error("Preset invalido"); return o;
}
}
PresetDaoSql::PresetDaoSql(BancoDeDados& banco): banco(banco) {
    banco.executar("CREATE TABLE IF NOT EXISTS presets(id INTEGER PRIMARY KEY AUTOINCREMENT CHECK(id<=2147483647),nome TEXT NOT NULL,largura INTEGER NOT NULL,altura INTEGER NOT NULL,limite INTEGER NOT NULL,raposas INTEGER NOT NULL,aguias INTEGER NOT NULL,cobras INTEGER NOT NULL,galinhas INTEGER NOT NULL,coelhos INTEGER NOT NULL,plantas INTEGER NOT NULL,extincao INTEGER NOT NULL,cadeia INTEGER NOT NULL,automatico INTEGER NOT NULL,intervalo INTEGER NOT NULL)");
}
std::unique_ptr<Preset> PresetDaoSql::read(int id) {
    Statement q(banco,"SELECT nome,largura,altura,limite,raposas,aguias,cobras,galinhas,coelhos,plantas,extincao,cadeia,automatico,intervalo FROM presets WHERE id=?"); q.bind(1,id); return q.next()?ler(q):nullptr;
}
std::list<std::unique_ptr<Preset>> PresetDaoSql::readList() {
    Statement q(banco,"SELECT nome,largura,altura,limite,raposas,aguias,cobras,galinhas,coelhos,plantas,extincao,cadeia,automatico,intervalo FROM presets ORDER BY id"); std::list<std::unique_ptr<Preset>> r; while(q.next()) r.push_back(ler(q)); return r;
}
bool PresetDaoSql::save(const Preset& o) {
    try { if(!valido(o))return false; Statement q(banco,"INSERT INTO presets(nome,largura,altura,limite,raposas,aguias,cobras,galinhas,coelhos,plantas,extincao,cadeia,automatico,intervalo) VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?)"); preencher(q,o); q.next(); return true; } catch(const std::exception&) {return false;}
}
bool PresetDaoSql::remove(int id) {
    try { Statement q(banco,"DELETE FROM presets WHERE id=?"); q.bind(1,id); q.next(); return sqlite3_changes(banco.get())>0; } catch(const std::exception&) {return false;}
}
bool PresetDaoSql::update(int id,const Preset& o) {
    try { if(!valido(o))return false; Statement q(banco,"UPDATE presets SET nome=?,largura=?,altura=?,limite=?,raposas=?,aguias=?,cobras=?,galinhas=?,coelhos=?,plantas=?,extincao=?,cadeia=?,automatico=?,intervalo=? WHERE id=?"); preencher(q,o); q.bind(15,id); q.next(); return sqlite3_changes(banco.get())>0; } catch(const std::exception&) {return false;}
}
}
