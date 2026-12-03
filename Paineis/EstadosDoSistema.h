#ifndef ESTADOS_DO_SISTEMA_H
#define ESTADOS_DO_SISTEMA_H

enum class EstadoDoSistema{
    EXIBINDO_PAINEL_DE_MENU,
    EXIBINDO_CONFIGURADOR_DE_SIMULACAO,                   // (reservado: a configuracao esta dentro do Menu)
    EXIBINDO_PAINEL_DE_VISUALIZACAO_DE_SIMULCOES_PASSADAS, // (reservado: logs estao dentro do Menu)
    EXIBINDO_SIMULACAO_ANTERIOR,
    CARREGANDO_PRESET,
    SIMULANDO,
    PAUSADO,
    SIMULACAO_FINALIZADA,
    FECHANDO_SISTEMA,
    AGUARDANDO_COMANDO
};

#endif
