#include <cassert>
#include <iostream>
#include <set>
#include <utility>
#include "Simulacao/GerenciadorSimulacao.hpp"
using namespace Simulacao;
int main() {
    {
        GerenciadorSimulacao s(8,8);
        s.adicionarAnimal(Especie::RAPOSA,Vetor(1,1),50);
        s.adicionarAnimal(Especie::COELHO,Vetor(3,1));
        auto* a=dynamic_cast<Animal*>(s.buscarSerVivo(Vetor(1,1)));
        auto* b=dynamic_cast<Animal*>(s.buscarSerVivo(Vetor(3,1)));
        assert(a && b); b->setVelocidadeMaxima(0);
        assert(s.cacar(*a)); assert(a->getPosicao()==Vetor(3,1));
        // A presa e removida e destruida pelo gerenciador; nao se deve
        // consultar o ponteiro b depois da captura.
        assert(s.buscarSerVivo(Vetor(3,1))==a); assert(a->getEnergia()==98);
        assert(a->getMovimentosRestantes()==1);
        std::cout<<"[OK] Captura e ocupacao\n";
    }
    {
        GerenciadorSimulacao s(4,4); s.definirSemente(42);
        int fugas=0;
        for(int i=0;i<10000;++i) {
            s.limpar(); s.adicionarAnimal(Especie::RAPOSA,Vetor(1,1),50);
            s.adicionarAnimal(Especie::COELHO,Vetor(2,1));
            auto* a=dynamic_cast<Animal*>(s.buscarSerVivo(Vetor(1,1)));
            auto* b=dynamic_cast<Animal*>(s.buscarSerVivo(Vetor(2,1)));
            assert(a&&b);
            if(!s.tentarCaptura(*a,*b)) {
                ++fugas; assert(a->getPosicao()==Vetor(1,1));
                assert(b->getPosicao()==Vetor(2,1)); assert(b->estaVivo());
                assert(a->estaImobilizado() && a->getTurnosImobilizado()==2);
                a->atualizar(); assert(!a->podeMovimentar());
                a->atualizar(); assert(!a->podeMovimentar());
                a->atualizar(); assert(a->podeMovimentar());
            } else {
                assert(a->getPosicao()==Vetor(2,1));
                assert(s.buscarSerVivo(Vetor(2,1))==a);
            }
        }
        assert(fugas>=4700 && fugas<=5300);
        std::cout<<"[OK] Fuga e penalidade: "<<fugas<<"/10000\n";
    }
    {
        GerenciadorSimulacao s(5,5);
        s.adicionarAnimal(Especie::GALINHA,Vetor(1,1),50);
        s.adicionarVegetal(Vetor(2,1));
        auto* a=dynamic_cast<Animal*>(s.buscarSerVivo(Vetor(1,1)));
        assert(a && s.cacar(*a)); assert(a->getEnergia()==74);
        assert(a->getPosicao()==Vetor(2,1));
        std::cout<<"[OK] Consumo vegetal\n";
    }
    {
        GerenciadorSimulacao s(6,6);
        s.adicionarAnimal(Especie::COELHO,Vetor(2,2));
        s.adicionarAnimal(Especie::COELHO,Vetor(3,2));
        auto* a=dynamic_cast<Animal*>(s.buscarSerVivo(Vetor(2,2)));
        auto* b=dynamic_cast<Animal*>(s.buscarSerVivo(Vetor(3,2)));
        assert(a&&b); a->setTaxaReproducao(1); b->setTaxaReproducao(1);
        s.executarTurno(); assert(s.getQuantidadeEspecie(Especie::COELHO)==3);
        assert(a->getEnergia()==58 && b->getEnergia()==58);
        for(auto& ser:s.getSeresVivos()) if(ser.get()!=a && ser.get()!=b) assert(ser->getEnergia()==80);
        std::cout<<"[OK] Reproducao animal e recem-nascido\n";
    }
    {
        GerenciadorSimulacao s(5,5); s.adicionarVegetal(Vetor(2,2),80);
        auto* v=dynamic_cast<Vegetal*>(s.buscarSerVivo(Vetor(2,2)));
        assert(v); v->setTaxaReproducao(1); s.executarTurno();
        // A classe Vegetal define uma semente maxima por turno e custo de 40.
        assert(s.getQuantidadeEspecie(Especie::PLANTA)==2); assert(v->getEnergia()==45);
        for(auto& ser:s.getSeresVivos()) if(ser.get()!=v) assert(ser->getEnergia()==40);
        std::cout<<"[OK] Reproducao vegetal\n";
    }
    {
        GerenciadorSimulacao s(20,20); s.definirSemente(123);
        for(auto e:{Especie::RAPOSA,Especie::AGUIA,Especie::COBRA,Especie::GALINHA,Especie::COELHO})
            assert(s.gerarPopulacaoAleatoria(e,8)==8);
        assert(s.gerarPopulacaoAleatoria(Especie::PLANTA,100)==100);
        assert(!s.cadeiaAlimentarQuebrada());
        for(int t=0;t<100;++t) {
            s.executarTurno();
            std::set<std::pair<int,int>> posicoesAnimais, posicoesPlantas;
            for(auto& ser:s.getSeresVivos()) {
                auto p=ser->getPosicao(); assert(ser->estaVivo() && s.posicaoValida(p));
                auto& camada = ser->getEspecie()==Especie::PLANTA ? posicoesPlantas : posicoesAnimais;
                assert(camada.emplace(p.getX(),p.getY()).second);
                assert(ser->getEnergia()<=ser->getEnergiaMaxima());
            }
        }
        assert(s.getTurno()==100); assert(!s.motivoEncerramento(100,false,false).empty());
        assert(!s.getEventos().empty()); s.limpar(); assert(s.todosAnimaisMortos());
        std::cout<<"[OK] 100 turnos, invariantes e encerramento\n";
    }
    std::cout<<"Todos os testes passaram!\n";
}
