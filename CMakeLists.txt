cmake_minimum_required(VERSION 3.15)
project(bommbaMia)

# Establece el estándar de C++
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define el tipo de compilación (Debug por defecto si no se especifica)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Tipo de compilación (Debug, Release)" FORCE)
endif()

# Configuración para Debug: añadir símbolos de depuración
set(CMAKE_CXX_FLAGS_DEBUG "-g") # Forzar la inclusión de -g para depuración

# Define los directorios fuente
set(SRC_DIR "${CMAKE_SOURCE_DIR}/src")

# Recopila automáticamente todos los archivos .cpp
file(GLOB_RECURSE SOURCES "${SRC_DIR}/*.cpp")

# Incluye los directorios para cabeceras
include_directories(
    "${SRC_DIR}/Sys"
    "${SRC_DIR}/Sys/FisicaControllers"
    "${SRC_DIR}/AlmondGE"
    "${SRC_DIR}/ENGINES/GraphicEngine"
    "${SRC_DIR}/ENGINES/musicEngine"
    "${SRC_DIR}/GAME/Scenes"
    "${SRC_DIR}/CMP"
    "${SRC_DIR}/utils"
    "${SRC_DIR}/utils/niveles"
    "${SRC_DIR}/utils/Scheduler"
    "${CMAKE_SOURCE_DIR}/imgui/src"
    "${CMAKE_SOURCE_DIR}/fmod/api/core/inc"    # Cabeceras de FMOD core
    "${CMAKE_SOURCE_DIR}/fmod/api/studio/inc"  # Cabeceras de FMOD studio
    "${SRC_DIR}/ENGINES/GraphicEngine/BellotaEngine"
)

# Añade el archivo main.cpp explícitamente al ejecutable
add_executable(${PROJECT_NAME} ${CMAKE_SOURCE_DIR}/main.cpp ${SOURCES})

# Configuración de FMOD
set(FMOD_CORE_LIB "${CMAKE_SOURCE_DIR}/fmod/api/core/lib/x86_64")    # Ruta a las bibliotecas core
set(FMOD_STUDIO_LIB "${CMAKE_SOURCE_DIR}/fmod/api/studio/lib/x86_64") # Ruta a las bibliotecas studio

# Agregar bibliotecas de FMOD
target_link_directories(${PROJECT_NAME} PRIVATE ${FMOD_CORE_LIB} ${FMOD_STUDIO_LIB})
target_link_libraries(${PROJECT_NAME} fmod fmodstudio)

# Si usas Raylib, agrega el paquete y sus enlaces
find_package(raylib REQUIRED)
target_link_libraries(${PROJECT_NAME} raylib)

# Imgui: aseguramos que está correctamente agregado
add_library(imgui STATIC
    "${CMAKE_SOURCE_DIR}/imgui/src/imgui.cpp"
    "${CMAKE_SOURCE_DIR}/imgui/src/imgui_draw.cpp"
    "${CMAKE_SOURCE_DIR}/imgui/src/imgui_tables.cpp"
    "${CMAKE_SOURCE_DIR}/imgui/src/imgui_widgets.cpp"
    "${CMAKE_SOURCE_DIR}/imgui/src/imgui_impl_glfw.cpp"
    "${CMAKE_SOURCE_DIR}/imgui/src/rlImGui.cpp"
    "${CMAKE_SOURCE_DIR}/imgui/src/imgui_impl_opengl3.cpp"  # Asegúrate de incluir este archivo
)

# Añade las bibliotecas adicionales -lglfw, -lGL, -lGLEW y -lassimp
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)

target_link_libraries(${PROJECT_NAME} 
    assimp
)

target_link_libraries(${PROJECT_NAME} glfw OpenGL::GL imgui GLEW::GLEW assimp)

# Copiar bibliotecas compartidas (.so) a la carpeta de salida tras compilar
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${FMOD_CORE_LIB}/libfmod.so"
    "${FMOD_STUDIO_LIB}/libfmodstudio.so"
    $<TARGET_FILE_DIR:${PROJECT_NAME}>
)
