#include "Persistencia/SQL/AnimalDaoSql.hpp"
#include "Persistencia/SQL/VegetalDaoSql.hpp"
#include "Persistencia/SQL/PresetDaoSql.hpp"
#include "Persistencia/SQL/EventoDaoSql.hpp"
#include "Persistencia/GerenciadorDePersistencia.hpp"
#include <cassert>
#include <iostream>
#include <filesystem>
#include <chrono>
using namespace Persistencia;
using namespace Simulacao;
int main(){
    BancoDeDados db(":memory:");
    AnimalDaoSql a(db); VegetalDaoSql v(db); PresetDaoSql p(db); EventoDaoSql e(db);
    assert(a.readList().empty() && v.readList().empty() && p.readList().empty() && e.readList().empty());
    Animal animal(Vetor(2,3),Especie::RAPOSA,85); animal.setRaioVisao(9);
    assert(a.save(animal)); auto aa=a.read(1); assert(aa && aa->getEnergia()==85 && aa->getPosicao()==Vetor(2,3) && aa->getRaioVisao()==9 && aa->getEspecie()==Especie::RAPOSA);
    animal.setEnergia(40); assert(a.update(1,animal)); assert(a.read(1)->getEnergia()==40); assert(a.readList().size()==1); assert(a.remove(1)); assert(!a.read(1) && !a.remove(1) && !a.update(1,animal)); animal.setEnergia(0); assert(!a.save(animal));
    std::cout<<"[OK] Animal CRUD e validacao\n";
    Vegetal planta(Vetor(4,5),80); planta.setEnergiaPorTurno(12); planta.setRaioDispersao(2);
    assert(v.save(planta)); auto vv=v.read(1); assert(vv && vv->getPosicao()==Vetor(4,5) && vv->getEnergiaPorTurno()==12 && vv->getRaioDispersao()==2); planta.setEnergia(50); assert(v.update(1,planta)); assert(v.read(1)->getEnergia()==50 && v.readList().size()==1); assert(v.remove(1) && !v.read(1) && !v.remove(1) && !v.update(1,planta));
    std::cout<<"[OK] Vegetal CRUD\n";
    Preset pre; pre.setNome("Floresta d'agua"); assert(p.save(pre)); assert(p.read(1)->getNome()==pre.getNome()); pre.setModoAutomatico(true); assert(p.update(1,pre)); assert(p.read(1)->getModoAutomatico() && p.readList().size()==1); assert(p.remove(1) && !p.read(1) && !p.remove(1) && !p.update(1,pre)); pre.setLargura(0); assert(!p.save(pre));
    std::cout<<"[OK] Preset CRUD e validacao\n";
    assert(e.save("Nascimento: 🐇; d'agua")); assert(*e.read(1)=="Nascimento: 🐇; d'agua"); assert(e.saveList({"A","B"})); assert(e.readList().size()==3); assert(!e.saveList({"C",""})); assert(e.readList().size()==3); assert(e.saveList({})); assert(e.update(1,"Alterado")); assert(*e.read(1)=="Alterado"); assert(e.remove(1) && !e.read(1) && !e.remove(1) && !e.update(1,"X"));
    db.executar("CREATE TRIGGER falha BEFORE INSERT ON eventos WHEN NEW.evento='FALHA' BEGIN SELECT RAISE(ABORT,'falha'); END"); assert(!e.saveList({"Antes","FALHA"})); assert(e.readList().size()==2);
    std::cout<<"[OK] Evento CRUD, UTF-8 e rollback\n";
    auto dir=std::filesystem::temp_directory_path()/("simulacao_sql_"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    assert(std::filesystem::create_directory(dir));
    std::list<std::unique_ptr<SerVivo>> lista; lista.push_back(std::make_unique<Animal>(Vetor(1,1),Especie::COELHO)); lista.push_back(std::make_unique<Vegetal>(Vetor(2,2))); Preset padrao;
    { GerenciadorDePersistencia g(&lista,&padrao,dir.string(),FormatoPersistencia::SQL); assert(g.save()); assert(g.salvarEventos({"Inicio","Fim"})); }
    { GerenciadorDePersistencia g(&lista,&padrao,dir.string(),FormatoPersistencia::SQL); assert(g.carregarAnimais().size()==1 && g.carregarVegetais().size()==1 && g.carregarPresets().size()==1 && g.carregarEventos().size()==2); }
    std::filesystem::remove_all(dir);
    std::cout<<"[OK] Gerenciador e persistencia apos reabertura\nTODOS OS TESTES PASSARAM\n";
}
