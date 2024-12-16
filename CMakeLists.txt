cmake_minimum_required(VERSION 3.15)
project(bommbaMia)

# Establece el estándar de C++
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# Configuración de compilación: incluir símbolos de depuración
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g")


# Define los directorios fuente
set(SRC_DIR "${CMAKE_SOURCE_DIR}/src")

# Recopila automáticamente todos los archivos .cpp
file(GLOB_RECURSE SOURCES "${SRC_DIR}/*.cpp")

# Incluye los directorios para cabeceras
include_directories(
    "${SRC_DIR}/ENGINES/ECS"
    "${SRC_DIR}/ENGINES/FisEngine"
    "${SRC_DIR}/ENGINES/GraphicEngine"
    "${SRC_DIR}/ENGINES/IAEngine"
    "${SRC_DIR}/ENGINES/triggerManager"
    "${SRC_DIR}/ENGINES/musicEngine"
    "${SRC_DIR}/GAME/gameplay"
    "${SRC_DIR}/GAME/Scenes"
    
)

# Ejecutable principal
add_executable(${PROJECT_NAME} main.cpp ${SOURCES})

# Si usas Raylib, agrega el paquete y sus enlaces
find_package(raylib REQUIRED)
target_link_libraries(${PROJECT_NAME} raylib)
