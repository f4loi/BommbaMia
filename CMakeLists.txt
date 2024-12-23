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
    "${SRC_DIR}/Sys/"
    "${SRC_DIR}/AlmondGE"
    "${SRC_DIR}/ENGINES/FisEngine"
    "${SRC_DIR}/ENGINES/GraphicEngine"
    "${SRC_DIR}/ENGINES/IAEngine"
    "${SRC_DIR}/ENGINES/triggerManager"
    "${SRC_DIR}/ENGINES/musicEngine"
    "${SRC_DIR}/GAME/gameplay"
    "${SRC_DIR}/GAME/Scenes"
    "${SRC_DIR}/CMP"
    
    "${CMAKE_SOURCE_DIR}/fmod/api/core/inc"    # Cabeceras de FMOD core
    "${CMAKE_SOURCE_DIR}/fmod/api/studio/inc"  # Cabeceras de FMOD studio
)

# Ejecutable principal
add_executable(${PROJECT_NAME} main.cpp ${SOURCES})

# Configuración de FMOD
set(FMOD_CORE_LIB "${CMAKE_SOURCE_DIR}/fmod/api/core/lib/x86_64")    # Ruta a las bibliotecas core
set(FMOD_STUDIO_LIB "${CMAKE_SOURCE_DIR}/fmod/api/studio/lib/x86_64") # Ruta a las bibliotecas studio

# Agregar bibliotecas de FMOD
target_link_directories(${PROJECT_NAME} PRIVATE ${FMOD_CORE_LIB} ${FMOD_STUDIO_LIB})
target_link_libraries(${PROJECT_NAME} fmod fmodstudio)

# Si usas Raylib, agrega el paquete y sus enlaces
find_package(raylib REQUIRED)
target_link_libraries(${PROJECT_NAME} raylib)

# Copiar bibliotecas compartidas (.so) a la carpeta de salida tras compilar
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${FMOD_CORE_LIB}/libfmod.so"
    "${FMOD_STUDIO_LIB}/libfmodstudio.so"
    $<TARGET_FILE_DIR:${PROJECT_NAME}>
)
