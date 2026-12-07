#include "PainelDeMenu.h"

//#include "../Persistencia/TXT/PresetDAOTxt.hpp"
#include <string>
#include <iostream>

using namespace std;
namespace Paineis{
void limparTela(){
        std::cout << "\033[2J\033[1;1H" << endl;
        std::cout << "\033[3J" << endl;
}
void dimenssionarTela(int largura, int altura){
    std::cout << "\e[8;"<<altura<<";"<<largura<<"t"<<endl;
}
void Paineis::PainelDeMenu::mostrarMenuInicial(){
    cout <<"  ========================== Simulador de Ecossistema =========================="<<endl;
    cout <<" 1. Configure um novo preset"<<endl;
    cout <<" 2. Carregar preset salvo"<<endl;
    cout <<" 3. Visualizar logs"<<endl;
    cout <<" 4. Sair"<<endl;
    int opcao = 0 ;
    cin >> opcao;
    switch (opcao){
        case 1:
            statusAtual = MENU_CONFIGURACAO_PRESET;
            return;
            break;
        case 2:
            statusAtual = MENU_CARREGAR_PRESET;
            return;
            break;
        case 3:
            statusAtual = MENU_VISUALIZAR_LOGS;
            return;
            break;
        case 4:
            statusAtual = SAIR;
            return;
            break;
        default:
            cout << "Opcao invalida!" << endl;
            break;
    }
}
uint8_t opcoesComPresetConfigurado(){
    cout << "Configuração concluida." << endl;
    cout << "1. Salvar e iniciar a simulação." << endl;
    cout << "2. Cancelar e voltar ao início." << endl;
    int op = 0;
    cin >> op;
    if (op != 1){
        return MENU_INICIAL;
        
    }
    return INICIAR_SIMULACAO;
}
void Paineis::PainelDeMenu::mostrarMenuConfiguracaoPreset(){
    string nome = "padrao";
    int largura = 100;
    int altura = 100;
    int limiteTurnos = 100;
    int quantidadeRaposas = 5;
    int quantidadeAguias = 5;
    int quantidadeCobras = 5;
    int quantidadeGalinhas = 15;
    int quantidadeCoelhos = 20;
    int quantidadePlantas = 50;
    bool encerrarPorExtincao = true;
    bool encerrarPorCadeiaQuebrada = true;
    bool modoAutomatico = false;
    int intervaloTurnosMs = 500;
    
    cout << " Configure o setup da simulação, -1 para o setup padrão : " << endl;

    cout << " Digite o nome do setup : ";
    cin >> nome;

    if (nome == "padrao" || nome == "-1"){
        presetAtual.setNome(nome);
        presetAtual.setLargura(largura);
        presetAtual.setAltura(altura);
        presetAtual.setLimiteTurnos(limiteTurnos);
        presetAtual.setQuantidadeRaposas(quantidadeRaposas);
        presetAtual.setQuantidadeAguias(quantidadeAguias);
        presetAtual.setQuantidadeCobras(quantidadeCobras);
        presetAtual.setQuantidadeGalinhas(quantidadeGalinhas);
        presetAtual.setQuantidadeCoelhos(quantidadeCoelhos);
        presetAtual.setQuantidadePlantas(quantidadePlantas);
        presetAtual.setEncerrarPorExtincao(encerrarPorExtincao);
        presetAtual.setEncerrarPorCadeiaQuebrada(encerrarPorCadeiaQuebrada);
        presetAtual.setModoAutomatico(modoAutomatico);
        presetAtual.setIntervaloTurnosMs(intervaloTurnosMs);
        presetAtual.print();
        statusAtual = opcoesComPresetConfigurado();
        return;
    }

    cout << " Largura da tela : ";
    cin >> largura;
    cout << " Altura da tela : ";
    cin >> altura;
    cout << " Limite de turnos : ";
    cin >> limiteTurnos;
    cout << " Quantidade máxima de seres : " << largura * altura << endl;
    cout << " Quantidade de raposas : ";
    cin >> quantidadeRaposas;
    cout << " Quantidade de águias : ";
    cin >> quantidadeAguias;
    cout << " Quantidade de cobras : ";
    cin >> quantidadeCobras;
    cout << " Quantidade de galinhas : ";
    cin >> quantidadeGalinhas;
    cout << " Quantidade de coelhos : ";
    cin >> quantidadeCoelhos;
    cout << " Quantidade de plantas : ";
    cin >> quantidadePlantas;
    cout << " Encerrar por extinção (1=sim, 0=não) : ";
    cin >> encerrarPorExtincao;
    cout << " Encerrar por cadeia quebrada (1=sim, 0=não) : ";
    cin >> encerrarPorCadeiaQuebrada;
    cout << " Modo automático (1=sim, 0=não) : ";
    cin >> modoAutomatico;
    cout << " Intervalo entre turnos (ms) : ";
    cin >> intervaloTurnosMs;

    presetAtual.setNome(nome);
    presetAtual.setLargura(largura);
    presetAtual.setAltura(altura);
    presetAtual.setLimiteTurnos(limiteTurnos);
    presetAtual.setQuantidadeRaposas(quantidadeRaposas);
    presetAtual.setQuantidadeAguias(quantidadeAguias);
    presetAtual.setQuantidadeCobras(quantidadeCobras);
    presetAtual.setQuantidadeGalinhas(quantidadeGalinhas);
    presetAtual.setQuantidadeCoelhos(quantidadeCoelhos);
    presetAtual.setQuantidadePlantas(quantidadePlantas);
    presetAtual.setEncerrarPorExtincao(encerrarPorExtincao);
    presetAtual.setEncerrarPorCadeiaQuebrada(encerrarPorCadeiaQuebrada);
    presetAtual.setModoAutomatico(modoAutomatico);
    presetAtual.setIntervaloTurnosMs(intervaloTurnosMs);
    statusAtual = opcoesComPresetConfigurado();
}

void Paineis::PainelDeMenu::mostrarMenuCarregarPreset(){
    cout << " Digite uma das opções : "<<endl;
    // aqui chamamos o PresetDao para carregar e exibir todos
}

void Paineis::PainelDeMenu::mostrarMenuVisualizarLogs(){
    cout << " Selecione o que quer visualizar " << endl;
    cout << " 1. Logs de simulação" << endl;
    cout << " 2. Presets salvos" << endl;
    cout << " 3. Voltar ao menu principal" << endl;
    int op;
    cin >> op;
    if (op == 1){
        // implementar daqui a pouco
        cout << " Comando ainda não implementado..." << endl;
    }
    else if ( op == 2){
        // 
        cout << " Comando ainda não implementado..." << endl;
        // std::list<std::unique_ptr<Preset>> presets =  std::list<std::unique_ptr<Preset>>(PresetDaoTxt::readList());
        // for ( auto p : presets){
        //     p.print();
        // }
    }
    statusAtual = MENU_INICIAL;
}

void Paineis::PainelDeMenu::mostrarMenuSair(){cout << "Encerrado simulador..." <<endl; exit(0);}

Paineis::PainelDeMenu::PainelDeMenu(): statusAtual(MENU_INICIAL){

}

Paineis::PainelDeMenu::~PainelDeMenu(){

}

Preset Paineis::PainelDeMenu::atualizar(){
    while (true){
        limparTela();
        switch (statusAtual){
            case MENU_INICIAL:
                mostrarMenuInicial();
                break;
            case MENU_CONFIGURACAO_PRESET:
                mostrarMenuConfiguracaoPreset();
                break;
            case MENU_CARREGAR_PRESET:
                mostrarMenuCarregarPreset();
                break;
            case MENU_VISUALIZAR_LOGS:
                mostrarMenuVisualizarLogs();
                break;
            case INICIAR_SIMULACAO:
                return presetAtual;
                break;
            case SAIR:
                mostrarMenuSair();
                break;
        }
    }
}
}