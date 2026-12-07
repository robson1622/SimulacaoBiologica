cmake_minimum_required(VERSION 3.16)

project(SimuladorEcossistema LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SQLite3 REQUIRED)

file(GLOB_RECURSE FONTES_SIMULACAO CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Simulacao/*.cpp"
)
file(GLOB_RECURSE FONTES_RENDERIZACAO CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Renderizacao/*.cpp"
)
file(GLOB_RECURSE FONTES_PERSISTENCIA CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Persistencia/*.cpp"
)
file(GLOB_RECURSE FONTES_PAINEIS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Paineis/*.cpp"
)

# Este arquivo possui um main independente, usado apenas para testar paineis.
list(FILTER FONTES_PAINEIS EXCLUDE REGEX ".*/Paineis/main_teste_paineis\\.cpp$")

add_library(ecossistema_core
    Preset.cpp
    ${FONTES_SIMULACAO}
    ${FONTES_RENDERIZACAO}
    ${FONTES_PERSISTENCIA}
)

target_include_directories(ecossistema_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_options(ecossistema_core PRIVATE
    -Wall -Wextra -Wpedantic
)

add_executable(simulador
    main.cpp
    GerenciadorPrincipal.cpp
    ${FONTES_PAINEIS}
)

target_link_libraries(ecossistema_core PUBLIC SQLite::SQLite3)
target_link_libraries(simulador PRIVATE ecossistema_core)
target_compile_options(simulador PRIVATE -Wall -Wextra -Wpedantic)

include(CTest)
if(BUILD_TESTING)
    set(TESTES
        test_movimentacao
        test_imobilizacao
        test_simulacao_completa
        test_integracao
        test_gerenciador_persistencia
        test_persistencia_txt
        test_novos_requisitos
    )

    foreach(TESTE IN LISTS TESTES)
        add_executable(${TESTE} "${CMAKE_CURRENT_SOURCE_DIR}/tests/${TESTE}.cpp")
        target_link_libraries(${TESTE} PRIVATE ecossistema_core)
        # Os testes legados usam assert() também para executar algumas chamadas.
        # Mantem as assercoes ativas mesmo em builds Release.
        target_compile_options(${TESTE} PRIVATE -UNDEBUG)
        add_test(NAME ${TESTE} COMMAND ${TESTE})
    endforeach()
endif()
