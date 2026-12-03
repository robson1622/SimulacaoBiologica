cmake_minimum_required(VERSION 3.16)

project(SimuladorEcossistema LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE FONTES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Simulacao/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Renderizacao/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Paineis/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Persistencia/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Paineis/*.cpp"
)

file(GLOB FONTES_RAIZ CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

add_executable(simulador
    ${FONTES_RAIZ}
    ${FONTES}
)

target_include_directories(simulador PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_options(simulador PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)