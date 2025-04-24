#include <sstream> // Para std::ostringstream
#include <vector>
#include <string>
#include <iostream>
#include <iomanip> // Para std::setw
#include "motorGrafico.h"
#include "../../CMP/Entity.h"
#include "../../AlmondGE/EntityManager.h"
#include "../../utils/miColor.h"
#include "../../utils/miVector2.h"
#include "../../utils/Const.h"
#include "../../utils/iaManager.h"

#include "../../../imgui/src/imgui.h"
#include "../../../imgui/src/imgui_impl_glfw.h"
#include "../../../imgui/src/imgui_impl_opengl3.h"
#include "../../../imgui/src/imgui_demo.cpp"
#include "../../../imgui/src/rlImGui.h"

bool enableMoveOrDie = true;
bool PausarJuego = false;
// Colores predeterminados o mas usados
#define MY_LIGHTGRAY \
    (MiColor){200, 200, 200, 255} // Light Gray
#define MY_GRAY \
    (MiColor){130, 130, 130, 255} // Gray
#define MY_DARKGRAY \
    (MiColor){80, 80, 80, 255} // Dark Gray
#define MY_YELLOW \
    (MiColor){253, 249, 0, 255} // Yellow
#define MY_GOLD \
    (MiColor){255, 203, 0, 255} // Gold
#define MY_ORANGE \
    (MiColor){255, 161, 0, 255} // Orange
#define MY_PINK \
    (MiColor){255, 109, 194, 255} // Pink
#define MY_RED \
    (MiColor){220, 20, 60, 255} // Red
#define MY_MAROON \
    (MiColor){190, 33, 55, 255} // Maroon
#define MY_GREEN \
    (MiColor){0, 228, 48, 255} // Green
#define MY_LIME \
    (MiColor){0, 158, 47, 255} // Lime
#define MY_DARKGREEN \
    (MiColor){0, 117, 44, 255} // Dark Green
#define MY_SKYBLUE \
    (MiColor){102, 191, 255, 50} // Sky Blue
#define MY_BLUE \
    (MiColor){0, 121, 241, 255} // Blue
#define MY_DARKBLUE \
    (MiColor){0, 82, 172, 255} // Dark Blue
#define MY_PURPLE \
    (MiColor){200, 122, 255, 255} // Purple
#define MY_VIOLET \
    (MiColor){135, 60, 190, 255} // Violet
#define MY_DARKPURPLE \
    (MiColor){112, 31, 126, 255} // Dark Purple
#define MY_BEIGE \
    (MiColor){211, 176, 131, 255} // Beige
#define MY_BROWN \
    (MiColor){127, 106, 79, 255} // Brown
#define MY_DARKBROWN \
    (MiColor){76, 63, 47, 255} // Dark Brown
#define MY_WHITE \
    (MiColor){255, 255, 255, 255} // White
#define MY_BLACK \
    (MiColor){0, 0, 0, 255} // Black
#define MY_BLANK \
    (MiColor){0, 0, 0, 0} // Blank (Transparent)
#define MY_MAGENTA \
    (MiColor){255, 0, 255, 255} // Magenta
#define MY_RAYWHITE \
    (MiColor){245, 245, 245, 255} // My own White (raylib logo)
#define MY_TRANSPARENTE \
    (MiColor){0, 121, 241, 130} // My own White (raylib logo)

// Inicialización de miembros estáticos
ElMotorRaylib *ElMotorRaylib::instancia_ = nullptr;

/*
    Constructor del motor. Se le pasa el tamaño de la ventana [int, int] y el nombre (const&) de la ventana
    INPUTS  -> w: anchura
               h: altura
               n: nombre
    OUTPUTS -> Instancia del motor(solo existe uno, si ya existe un error).
    */
ElMotorRaylib &ElMotorRaylib::CrearMotor(int const w, int const h, const std::string &n)
{
    if (!instancia_)
    { // Si no existe una instancia, creamos una
        instancia_ = new ElMotorRaylib(w, h, n);
    }
    return *instancia_;
}

/*
    Constructor del motor. Se le pasa el tamaño de la ventana [int, int] y el nombre (const&) de la ventana
    INPUTS  -> w: anchura
               h: altura
               n: nombre
    OUTPUTS -> Solo lanza un error si algo falla.
    */
ElMotorRaylib::ElMotorRaylib(int const w, int const h, const std::string &n) : width_(w), height_(h), nombre_(n)
{
    // Inicializa la ventana con Raylib
    InitWindow(width_, height_, nombre_.c_str());
    if (!IsWindowReady())
    {
        throw std::runtime_error("No se pudo iniciar el motor Raylib");
    }

    rlImGuiSetup(true);
}

/*
    Destructor.
    INPUTS  -> NO
    OUTPUTS -> TAMPOCO
    */
ElMotorRaylib::~ElMotorRaylib()
{
    rlImGuiShutdown();
    UnloadTexture(tres);
    UnloadTexture(dos);
    UnloadTexture(uno);
    UnloadTexture(logoTexture);

    UnloadTexture(GameOver);
    CloseWindow();
    instancia_ = nullptr;
}

/*
    Devuelve falso si la ventana se cierra.
    INPUTS  -> NO
    OUTPUTS -> boolean false: la ventana esta cerrada
                       true : la ventana esta abierta
    */
bool ElMotorRaylib::run()
{
    return !WindowShouldClose();
}

/*
    Cierra el motor.
    INPUTS  -> NO
    OUTPUTS -> TAMPOCO
    */
void ElMotorRaylib::closeMotor()
{
    rlImGuiShutdown();
    UnloadTexture(tres);
    UnloadTexture(dos);
    UnloadTexture(uno);
    UnloadTexture(logoTexture);
    UnloadTexture(GameOver);
    CloseWindow(); // Liberar los recursos de Raylib
}

/*
    Empieza el dibujado y pone el fondo de la ventana a blanco
    INPUTS  -> NO
    OUTPUTS -> TAMPOCO
    */
void ElMotorRaylib::empezarEscena()
{
    BeginDrawing();
    MiColor colorPersonalizado(MY_RAYWHITE);
    Color customColor = {colorPersonalizado.r, colorPersonalizado.g, colorPersonalizado.b, colorPersonalizado.a}; // Color personalizado con opacidad completa
    ClearBackground(customColor);
}

/*
    Termina el dibujado
    INPUTS  -> NO
    OUTPUTS -> TAMPOCO
    */
void ElMotorRaylib::acabarEscena()
{
    EndDrawing();
}

/*
    Dibuja la entidad que se le pida. Si es un personaje un cuadrado. Si es una bomba tambien pero cambiará
    a esfera
    INPUTS  ->  e: Referencia de solo lectura (const&) a una entidad, la que quiere dibujar
                t: El tipo de la entidad. 0 personaje 1 bomba. Deberá sacarlo de un parametro de
                   la propia entidad
    OUTPUTS -> No devueve nada. Solo dibuja
    */
void ElMotorRaylib::dibujaEntidad(EntityManager &em, Entity const &e, const FisicaSystem &physics)
{
    auto &fisica = em.fisicas.get(e.fisica_key);
    auto &bomb = em.bombs.get(e.bomb_key);
    auto &render = em.renders.get(e.render_key);

    if (e.type == EntityType::PLAYER)
    {
        MiColor colorPersonalizado(0, 82, 172, 255);
        // Actualizar la posición del personaje en el mundo (movimiento interpolado dentro del tile)
        // float auxx = fisica.tileX + static_cast<float>(fisica.porcentajex) / 100.0f;
        // float auxz = fisica.tileZ + static_cast<float>(fisica.porcentajez) / 100.0f;
        DibujarCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, render.color);
        DibujarAlambresCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, colorPersonalizado);
    }
    else if (e.type == EntityType::BOMBA)
    {
        if (!bomb.isExploding)
        {
            DibujarEsfera({fisica.x, fisica.y, fisica.z}, render.size, render.color);
        }
        else
        {
            // Dibujar centro de explosión
            MiVector3 centro = {fisica.x, fisica.y, fisica.z};
            DibujarCubo(centro, size, size, size, MY_RED);
            DibujarAlambresCubo(centro, size, size, size, MY_YELLOW);
            // Dibujar cruz de explosión
            auto &nonConstPhysics = const_cast<FisicaSystem &>(physics);
            const auto &explosionRastros = nonConstPhysics.getExplosionRastros(em);

            for (const auto &rastro : explosionRastros)
            {
                MiVector3 cruz = {static_cast<float>(rastro.tileX) * 2, TileY, static_cast<float>(rastro.tileZ) * 2};
                DibujarCubo(cruz, size, size, size, MY_RED);
                DibujarAlambresCubo(cruz, size, size, size, MY_YELLOW);
            }
        }
    }
    else if (e.type == EntityType::DESTRUIBLE)
    {
        DibujarCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, render.color);
        DibujarAlambresCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, MY_BLACK);
    }
    else if (e.type == EntityType::NPC)
    {
        auto &npc = em.fisicas.get(e.fisica_key);
        if (npc.vida != 0)
        {
            DibujarCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, render.color);
            DibujarAlambresCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, MY_RED);
        }
    }
    else if (e.type == EntityType::POWERUP)
    {
        DibujarCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, render.color);
        DibujarAlambresCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, MY_BLACK);
    }
}
/*
        Pinta el mapa. Crea un vector de posiciones (position) y lo llena con la posicion del primera cubo de cada
        hilera. El primero de arriba, abajo izqueirda y derecha. Luego en un bucle le va sumando la posicion para
        generar el resto de cubos en su misma hilera. Dentro del bucle hay dos porque izq y dcha necesitan sumar
        en Z y arriba y abajo sumar en la x. Por eso es necesario hacer dos bucles.
        INPUTS  -> NO
        OUTPUTS -> TAMPOCO
    */

void ElMotorRaylib::dibujaMapa(const std::vector<std::vector<int>> &mapMatrix)
{
    /*=============================================
      =          Dibuja plano y cuadricula        =
      =============================================
    */
    DibujarPlanos(SUELO_CENTER, SUELO_SIZE2, MY_DARKGRAY); // Suelo
    dibujarCuadricula(tileSize, gridWidth, gridHeight);

    MiVector3 aux{size, size, size};
    MiVector3 aux2{0.0f, 0.0f, 0.0f};

    /*========================================================
      =          Lee la matriz y dibuja segun el tipo        =
      ========================================================
    */

    for (int i = 0; i < mapMatrix.size(); i++) // Filas
    {
        for (int j = 0; j < mapMatrix[i].size(); j++) // Columnas
        {
            if (mapMatrix[i][j] == 1)
            {
                // Bloques sólidos
                DibujarCubo({aux2.x + (2.0f * j), aux2.y, aux2.z + (2.0f * i)}, aux.x, aux.y, aux.z, MY_BLACK);
                DibujarAlambresCubo({aux2.x + (2.0f * j), aux2.y, aux2.z + (2.0f * i)}, aux.x, aux.y, aux.z, MY_YELLOW);
            }
        }
    }
}

/*
    Algoritmo que dibuja todos los bloques destruibles
    INPUTS  -> el EntityManager para poder crear las entidades
    OUTPUTS -> NO
    */
void ElMotorRaylib::dibujaBloquesDestruibles(EntityManager &em, const std::vector<std::vector<int>> &mapMatrix)
{
    MiVector3 aux{size, size, size};
    MiVector3 aux2{0.0f, 0.0f, 0.0f};

    // Obtengo el mapa del sistema
    for (int i = 0; i < mapMatrix.size(); i++) // Filas
    {
        for (int j = 0; j < mapMatrix[i].size(); j++) // Columnas
        {
            if (mapMatrix[i][j] == 2 || mapMatrix[i][j] >= 100)
            {
                // Crea la entidad de bloque destruible
                Entity &bloque = em.createEntity(EntityType::DESTRUIBLE);

                fisicaComponent fisicaBloque{static_cast<float>(j * 2), 0, static_cast<float>(i * 2)};
                MiColor blockColor = (mapMatrix[i][j] >= 100) ? MY_GOLD : MY_BROWN;
                renderComponent renderBloque{size, blockColor};
                powerUpComponent powerBloque{};
                soundComponent soundBloque{};
                bombaComponent bombaBloque{};
                iaComponent bombatieneBT{false};

                em.createEntityComponents(bloque, fisicaBloque, renderBloque, powerBloque, soundBloque, bombaBloque, bombatieneBT);
            }
        }
    }
}

/*
    Dibuja el hud. Un trapezoide abajo a la izquierda y un contador de 10 a 0 en la parte superior
    INPUTS  -> PARAMETROS -> Contador de tiempo, Powerups a mostrar en el hud (FUEGOS, BOMBAS, BOTAS)...
    OUTPUTS -> NO
    */

void ElMotorRaylib::dibujaHud(float r)
{
    DibujarTriangulos(arriba_derecha, abajo_izquierda, abajo_derecha, MY_BLUE);
    DibujarTriangulos(arriba_derecha, arriba_izquierda, abajo_izquierda, MY_BLUE);

    DibujarTextos("H", 60, 325, 35, MY_YELLOW);
    DibujarTextos("U", 80, 355, 35, MY_YELLOW);
    DibujarTextos("D", 100, 385, 35, MY_YELLOW);

    PintaTiempoJuego(r);
}

void ElMotorRaylib::gameRender(EntityManager &em, int seleccionActual, float r,
                               MapSystem &mapMatrix,
                               int contadorCuadrosSegundosIniciales,
                               const FisicaSystem &physics, bool perdido, bool &animacion, bool pintura)
{

    // Renderizar el contenido del juego con Raylib
    ActivaPintadoDebbuger();
    EmpezarModo3D();
    dibujaMapa(mapMatrix.getMap());
    auto player = em.getEntityOfType(EntityType::PLAYER);
    auto &fisicaPLAYER = em.fisicas.get(player.fisica_key);

    if (fisicaPLAYER.estaMuerto == false)
    {

        em.forEach(EntityType::PLAYER, [this, &em, &physics](const Entity &e)
                   {
        auto &fisica = em.fisicas.get(e.fisica_key);
        this->dibujaEntidad(em, e, physics); 
        if(fisica.estuneo == true){
            auto &render = em.renders.get(e.render_key);
            fisica.tiempoCarga += GetFrameTime();  // Acumular tiempo
             // Calcular opacidad basada en el tiempo (0.0 -> 127, 1.0 -> 255)
            float progreso = std::clamp(fisica.tiempoCarga / 1.0f, 0.0f, 1.0f);
            render.color.a = 127 + (progreso * (255 - 127));  // Aumentar opacidad progresivamente

        if (fisica.tiempoCarga >= 1.0f)  // Si ha pasado 1 segundo
        {
            fisica.cargaCompletada = true;
        }

        if (fisica.cargaCompletada)
        {
            // Dibujar un cubo amarillo encima de la entidad
            DibujarCubo({fisica.x, fisica.y, fisica.z}, 2.0f, 4.0f, 2.0f, MY_ORANGE);
            if(fisica.tiempoCarga >= 1.5f){
            fisica.tiempoCarga = 0.0f;
            fisica.cargaCompletada = false;
            fisica.estuneo = false;
            render.color.a = 127;
            }

        }
        } });
    }

    em.forEach(EntityType::BOMBA, [this, &em, &physics](const Entity &e)
               { this->dibujaEntidad(em, e, physics); });

    em.forEach(EntityType::DESTRUIBLE, [this, &em, &physics](const Entity &e)
               { this->dibujaEntidad(em, e, physics); });

    em.forEach(EntityType::NPC, [this, &em, &physics](const Entity &e)
               { this->dibujaEntidad(em, e, physics); });

    em.forEach(EntityType::POWERUP, [this, &em, &physics](const Entity &e)
               { this->dibujaEntidad(em, e, physics); });

    if (pintura)
    {
        pintarCuadrados(mapMatrix);
    }

    AcabarModo3D();

    dibujaHud(r);
    dibujaBarraMoveOrDie(em);
    dibujaTiempoInicial(contadorCuadrosSegundosIniciales, animacion);
    dibujaGameover(perdido);
    animacionInicio(animacion);

    DrawFPS(10, 10);

    ImGuiRendeUI(em, mapMatrix, physics);
}

/*
    pintarCuadros

*/

void ElMotorRaylib::pintarCuadrados(MapSystem &mapMatrix)
{
    auto mapaPintar = mapMatrix.getColorMap();
    MiVector3 aux{size, size, size};
    MiVector3 aux2{0.0f, 0.0f, 0.0f};

    for (int i = 0; i < mapaPintar.size(); i++)
    {
        for (int j = 0; j < mapaPintar[i].size(); j++)
        {
            if (mapaPintar[i][j] == 1)
            {
                DibujarCubo({aux2.x + (2.0f * j), aux2.y, aux2.z + (2.0f * i)}, aux.x, 0.4f, aux.z, MY_RED);
                DibujarAlambresCubo({aux2.x + (2.0f * j), aux2.y, aux2.z + (2.0f * i)}, aux.x, aux.y, aux.z, MY_YELLOW);
            }
            else if (mapaPintar[i][j] == 2)
            {
                DibujarCubo({aux2.x + (2.0f * j), aux2.y, aux2.z + (2.0f * i)}, aux.x, 0.4f, aux.z, MY_GREEN);
                DibujarAlambresCubo({aux2.x + (2.0f * j), aux2.y, aux2.z + (2.0f * i)}, aux.x, aux.y, aux.z, MY_YELLOW);
            }
            else if (mapaPintar[i][j] == 3)
            {
                DibujarCubo({aux2.x + (2.0f * j), aux2.y, aux2.z + (2.0f * i)}, aux.x, 0.4f, aux.z, MY_PINK);
                DibujarAlambresCubo({aux2.x + (2.0f * j), aux2.y, aux2.z + (2.0f * i)}, aux.x, aux.y, aux.z, MY_YELLOW);
            }
            else if (mapaPintar[i][j] == 4)
            {
                DibujarCubo({aux2.x + (2.0f * j), aux2.y, aux2.z + (2.0f * i)}, aux.x, 0.4f, aux.z, MY_YELLOW);
                DibujarAlambresCubo({aux2.x + (2.0f * j), aux2.y, aux2.z + (2.0f * i)}, aux.x, aux.y, aux.z, MY_YELLOW);
            }
        }
    }
}

/*
    Configura la variable camera_ del motor. Se utiliza en el init.
    */
void ElMotorRaylib::configurarCamara()
{
    camera_.position = (Vector3){2.0f, 20.0f, 16.0f}; // Posición de la cámara
    camera_.target = (Vector3){2.0f, 0.0f, 2.0f};     // El objetivo de la cámara
    camera_.up = (Vector3){0.0f, 1.0f, 0.0f};         // Dirección hacia arriba
    camera_.fovy = 45.0f;                             // Campo de visión
    camera_.projection = CAMERA_PERSPECTIVE;          // Proyección en perspectiva
}

/*
    Init del motorGrafico. Establece la tasa de FPS y configura la camara.
    */
void ElMotorRaylib::iniciarMotor()
{
    CargarTextura("logoAlmond", "assets/almondLogo.png");
    CargarTextura("logoJuego", "assets/logoJuego.png");
    CargarTextura("logoMenu", "assets/logoMenu.png");
    CargarTextura("fondoMenu", "assets/fondomenu.png");
    GameOver = LoadTexture("assets/gameOver.png");
    SetTargetFPS(60); // seria crear otra en nuestro motor
    configurarCamara();
    // para pintar debugger
    pintaDebugger = true;
}

/*
    Render del menu [MENU]. Los apartados de arriba solo sirven para dibujar cosas concretas. Una vez actualizados los parametros se pinta
    todo a la vez. Los render son las unicas llamadas al motorGrafico que pueden hacer el resto de archivos. Actualiza el dibujado de TODO.
    INPUTS  -> El numero de la opcion seleccionada en el menu
    OUPUTS  -> NO
    */
void ElMotorRaylib::menuRender(int OpcionSeleccionada)
{
    // MiColor miColorLogo(217, 181, 137, 255);
    // Color colorLogo = {miColorLogo.r, miColorLogo.g, miColorLogo.b, miColorLogo.a}; // Color personalizado con opacidad completa

    // float fondoX = 0;
    // float fondoY = 0; // Posicionar en el primer cuarto de la pantalla
    //     // DibujarTextos("3", GetAnchuraPantalla() / 2, GetAlturaPantalla() / 2, 50, RED);
    //     DrawTexturePro(
    //         fondoJuegoTexture,
    //         {0, 0, (float)fondoJuegoTexture.width, (float)fondoJuegoTexture.height},
    //         {fondoX, fondoY, (float)fondoJuegoTexture.width, (float)fondoJuegoTexture.height},
    //         {0, 0},
    //         0.0f,
    //         colorLogo);

    // float logoX = (float)(GetScreenWidth() - logoJuegoTexture.width) / 2.0f + 20;
    // float logoY = (float)(GetScreenHeight() / 4) - (logoJuegoTexture.height / 2.0f) + 30; // Posicionar en el primer cuarto de la pantalla
    //     // DibujarTextos("3", GetAnchuraPantalla() / 2, GetAlturaPantalla() / 2, 50, RED);
    //     DrawTexturePro(
    //         logoJuegoTexture,
    //         {0, 0, (float)logoJuegoTexture.width, (float)logoJuegoTexture.height},
    //         {logoX, logoY, (float)logoJuegoTexture.width, (float)logoJuegoTexture.height},
    //         {0, 0},
    //         0.0f,
    //         colorLogo);

    // // Fondo del menú
    // MiColor colorPersonalizado(217, 181, 137, 255);
    // Color customColor = {colorPersonalizado.r, colorPersonalizado.g, colorPersonalizado.b, colorPersonalizado.a}; // Color personalizado con opacidad completa
    // ClearBackground(customColor);                                                                                 // Fondo azul oscuro

    // // Título del menú
    // const char *titulo = "BOMMBAMIA!";
    // int tituloSize = 40;
    // int tituloX = (width_ / 2) - (MeasureText(titulo, tituloSize) / 2) + 20;
    // int tituloY = logoY + logoJuegoTexture.height - 60;
    // MiColor colorPersonalizado2(44, 21, 22, 255);
    // DibujarTextos(titulo, tituloX, tituloY, tituloSize, colorPersonalizado2);

    // // Opciones del menú
    // const char *opcionJugar = "1. JUGAR";
    // const char *opcionAjustes = "2. AJUSTES";
    // const char *opcionSalir = "3. SALIR";

    // int opcionSize = 50;
    // int espacioOpciones = 70;

    // // Coordenadas para las opciones
    // int opcionJugarX = (width_ / 2) - (MeasureText(opcionJugar, opcionSize) / 2) - 35;
    // int opcionAjustesX = opcionJugarX;
    // int opcionSalirX = opcionJugarX;

    // int opcionJugarY = tituloY + 60;
    // int opcionAjustesY = opcionJugarY + espacioOpciones;
    // int opcionSalirY = opcionAjustesY + espacioOpciones;

    // // Dibujar las opciones
    // MiColor colorPersonalizado3(166, 121, 81, 255);

    // // Dibujar las opciones
    // if (OpcionSeleccionada == 0)
    // {
    //     DibujarTextos("1. JUGAR", opcionJugarX, opcionJugarY, opcionSize + 10, colorPersonalizado2);
    // }
    // else
    // {
    //     DibujarTextos("1. JUGAR", opcionJugarX, opcionJugarY, opcionSize, colorPersonalizado3);
    // }

    // if (OpcionSeleccionada == 1)
    // {
    //     DibujarTextos("3. SALIR", opcionSalirX, opcionSalirY, opcionSize + 10, colorPersonalizado2);
    // }
    // else
    // {
    //     DibujarTextos("3. SALIR", opcionSalirX, opcionSalirY, opcionSize, colorPersonalizado3);
    // }

    // if (OpcionSeleccionada == 2)
    // {
    //     DibujarTextos("2. AJUSTES", opcionAjustesX, opcionAjustesY, opcionSize + 10, colorPersonalizado2);
    // }
    // else
    // {
    //     DibujarTextos("2. AJUSTES", opcionAjustesX, opcionAjustesY, opcionSize, colorPersonalizado3);
    // }
}

/*
    Controla el tiempo de la partida en curso
    INPUTS  -> NO
    OUPUTS  -> NO

void ElMotorRaylib::manejarTiempoJuego()
{
    if (compruebaJuego)
    {
        contadorCuadrosJuego++;
        if (contadorCuadrosJuego >= cuadrosMaximosJuego)
        {
            compruebaJuego = false;
            // contadorCuadrosJuego = 0;
        }
    }
}*/

/*
    Pinta el tiempo de la partida en curso
    INPUTS  -> NO
    OUPUTS  -> NO
    */

void ElMotorRaylib::PintaTiempoJuego(float r)
{
    // int segundosTotalesJuego = minutosDeJuego * 60;
    // float tiempoRestante = segundosTotalesJuego - (float)contadorCuadrosJuego / 60.0f;
    //
    // if (tiempoRestante < 0.0f)
    //     tiempoRestante = 0.0f;

    // Convierte el tiempo restante en minutos y segundos
    int minutosRestantes = (int)r / 60;
    int segundosRestantes = (int)r % 60;

    // Formatea el texto del tiempo
    char textoTiempo[64];
    snprintf(textoTiempo, sizeof(textoTiempo), "Tiempo de JUEGO: %02d:%02d", minutosRestantes, segundosRestantes);

    // Dibuja el texto en pantalla
    DibujarTextos(textoTiempo, 100, 10, 20, MY_RED);
}

/*
APARTIR DE AQUI FUNCIONES PARA CREAR EL MOTOR ESTILO FACHADA, ES DECIR TODAS LAS FUNCIONES QUE SE USAN DIRECTAMENTE DE RAYLIB SE CAMBIAN POR ESTAS
(Para en el futuro cambiar solo estas funciones y no tocar el codigo de arriba)
Color es una clase del motor raylib, habria que crearlo tambien
*/

/*
    Pinta el cubo con la funcion de raylib
    INPUTS  -> Vector3(posicion donde se pintara), double, double, double, Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarCubo(MiVector3 position, double width, double height, double length, MiColor color)
{
    Vector3 vectorRaylib = {position.x, position.y, position.z};
    Color ColorRaylib = {color.r, color.g, color.b, color.a};
    DrawCube({vectorRaylib.x, vectorRaylib.y, vectorRaylib.z}, width, height, length, ColorRaylib);
}

/*
    Pinta el "alambre" del cubo con la funcion de raylib
    INPUTS  -> Vector3(posicion donde se pintara), double, double, double, Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarAlambresCubo(MiVector3 position, double width, double height, double length, MiColor color)
{
    Vector3 vectorRaylib = {position.x, position.y, position.z};
    Color ColorRaylib = {color.r, color.g, color.b, color.a};
    DrawCubeWires({vectorRaylib.x, vectorRaylib.y, vectorRaylib.z}, width, height, length, ColorRaylib);
}

/*
    Pinta una esfera con la funcion de raylib
    INPUTS  -> Vector3(posicion donde se pintara), double(radio), Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarEsfera(MiVector3 position, double width, MiColor color)
{
    Vector3 vectorRaylib = {position.x, position.y, position.z};
    Color ColorRaylib = {color.r, color.g, color.b, color.a};
    DrawSphere({vectorRaylib.x, vectorRaylib.y, vectorRaylib.z}, width, ColorRaylib);
}

/*
    Pinta un plano con la funcion de raylib
    INPUTS  -> Vector3(posicion donde se pintara), vector2(tamaño), Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarPlanos(MiVector3 SUELO_CENTRO, MiVector2 SUELO_TAMANYO, MiColor color)
{
    Vector3 vectorRaylib = {SUELO_CENTRO.x, SUELO_CENTRO.y, SUELO_CENTRO.z};
    Vector2 SUELO_SIZE{SUELO_TAMANYO.x, SUELO_TAMANYO.y};
    Color ColorRaylib = {color.r, color.g, color.b, color.a};
    DrawPlane(vectorRaylib, SUELO_SIZE, ColorRaylib);
}

/*
    Pinta un triangulo con la funcion de raylib
    INPUTS  -> Vector2, vector2, vector2, Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarTriangulos(MiVector2 ard, MiVector2 abi, MiVector2 abd, MiColor color)
{
    Vector2 arribaDerecha{ard.x, ard.y};
    Vector2 abajoIzquierda{abi.x, abi.y};
    Vector2 abajoDerecha{abd.x, abd.y};
    Color ColorRaylib = {color.r, color.g, color.b, color.a};
    DrawTriangle(arribaDerecha, abajoIzquierda, abajoDerecha, ColorRaylib);
}

/*
    Pinta los textos con la funcion de raylib
    INPUTS  -> Vector2, vector2, vector2, Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarTextos(std::string texto, int x, int y, int TamanyoFuente, MiColor color)
{
    Color ColorRaylib = {color.r, color.g, color.b, color.a};
    DrawText(texto.c_str(), x, y, TamanyoFuente, ColorRaylib);
}

/*
    Pinta una linea3D con la funcion de raylib
    INPUTS  -> Vector2, vector2, vector2, Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarLinea3D(MiVector3 startPos, MiVector3 endPos, MiColor color)
{
    Vector3 vectorRaylib = {startPos.x, startPos.y, startPos.z};
    Vector3 vectorRaylib2 = {endPos.x, endPos.y, endPos.z};
    Color ColorRaylib = {color.r, color.g, color.b, color.a};
    DrawLine3D(vectorRaylib, vectorRaylib2, ColorRaylib);
}

/*
    Pinta un rectangulo con la funcion de raylib
    INPUTS  -> Vector2, vector2, vector2, Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarRectangulo(int posX, int posY, int width, int height, MiColor color)
{
    Color ColorRaylib = {color.r, color.g, color.b, color.a};
    DrawRectangle(posX, posY, width, height, ColorRaylib);
}

void ElMotorRaylib::DibujarCirculo(int posX, int posY, int radio, MiColor color)
{
    Color ColorRaylib = {color.r, color.g, color.b, color.a};
    DrawCircle(posX, posY, radio, ColorRaylib);
}

/*
    Empieza el modo 3d para poder pintar con la funcion de raylib
    INPUTS  -> NO
    OUPUTS  -> NO
    */
void ElMotorRaylib::EmpezarModo3D()
{
    BeginMode3D(camera_);
}

/*
    Acaba el modo 3d para poder pintar con la funcion de raylib
    INPUTS  -> NO
    OUPUTS  -> NO
    */
void ElMotorRaylib::AcabarModo3D()
{
    EndMode3D();
}

void ElMotorRaylib::dibujarCuadricula(float tileSize, int gridWidth, int gridHeight)
{
    // Líneas verticales
    for (int i = 0; i <= gridWidth; i++)
    {
        float x = startX + i * tileSize;
        DibujarLinea3D({x, 0, startZ}, {x, 0, startZ + gridHeight * tileSize}, MY_RED);
    }

    // Líneas horizontales
    for (int i = 0; i <= gridHeight; i++)
    {
        float z = startZ + i * tileSize;
        DibujarLinea3D({startX, 0, z}, {startX + gridWidth * tileSize, 0, z}, MY_RED);
    }
}

/*
    Devuelve la altura de la pantalla
    INPUTS  -> NO
    OUPUTS  -> int
    */
int ElMotorRaylib::GetAlturaPantalla()
{
    return height_;
}
/*
    Devuelve la anchura de la pantalla
    INPUTS  -> NO
    OUPUTS  -> int
    */
int ElMotorRaylib::GetAnchuraPantalla()
{
    return width_;
}

void ElMotorRaylib::introRender(float alpha)
{
    MiColor colorFondo(217, 181, 137, 255);
    ClearBackground({colorFondo.r, colorFondo.g, colorFondo.b, colorFondo.a}); // Fondo personalizado

    // Cargar la textura si no está cargada
    CargarTextura("logoAlmond", "assets/almondLogo.png");

    // Calcular posición centrada
    float x = (float)(GetScreenWidth() - texturasCargadas["logoAlmond"].width) / 2.0f;
    float y = (float)(GetScreenHeight() - texturasCargadas["logoAlmond"].height) / 2.0f;

    // Dibujar la textura con transparencia controlada por alpha
    MiColor colorLogo(255, 255, 255, static_cast<int>(alpha * 255)); // Transparencia basada en alpha
    DibujarTextura("logoAlmond", x, y, 1.0f, 0.0f, colorLogo);
}

void ElMotorRaylib::dibujaTiempoInicial(int tiempo, bool animacion)
{
    if (cargado == false)
    {
        tres = LoadTexture("assets/tres.png");
        dos = LoadTexture("assets/dos.png");
        uno = LoadTexture("assets/uno.png");
        cargado = true;
    }
    MiColor colorPersonalizado(217, 181, 137, 255);
    Color customColor = {colorPersonalizado.r, colorPersonalizado.g, colorPersonalizado.b, colorPersonalizado.a}; // Color personalizado con opacidad completa
    if (animacion == false)
    {
        if (tiempo <= 60)
        {
            float x = (float)(GetScreenWidth() - tres.width) / 2.0f;
            float y = (float)(GetScreenHeight() - tres.height) / 2.0f;
            // DibujarTextos("3", GetAnchuraPantalla() / 2, GetAlturaPantalla() / 2, 50, RED);
            DrawTexturePro(
                tres,
                {0, 0, (float)tres.width, (float)tres.height},
                {x, y, (float)tres.width, (float)tres.height},
                {0, 0},
                0.0f,
                customColor);
        }
        else if (tiempo <= 120 && tiempo >= 61)
        {
            float x = (float)(GetScreenWidth() - dos.width) / 2.0f;
            float y = (float)(GetScreenHeight() - dos.height) / 2.0f;
            DrawTexturePro(
                dos,
                {0, 0, (float)dos.width, (float)dos.height},
                {x, y, (float)dos.width, (float)dos.height},
                {0, 0},
                0.0f,
                customColor);
        }
        else if (tiempo <= 179 && tiempo >= 121)
        {
            float x = (float)(GetScreenWidth() - uno.width) / 2.0f;
            float y = (float)(GetScreenHeight() - uno.height) / 2.0f;
            DrawTexturePro(
                uno,
                {0, 0, (float)uno.width, (float)uno.height},
                {x, y, (float)uno.width, (float)uno.height},
                {0, 0},
                0.0f,
                customColor);
        }
    }
}

void ElMotorRaylib::dibujaBarraMoveOrDie(EntityManager &em)
{
    em.forEach(EntityType::PLAYER, [this, &em](const Entity &e)
               {
                   auto &fisica = em.fisicas.get(e.fisica_key); 
                   DibujarRectangulo(10, 40, 200, 22, MY_LIGHTGRAY);
                   DibujarRectangulo(10, 40, fisica.vida, 22, MY_MAROON); });
}

void ElMotorRaylib::ActivaPintadoDebbuger()
{
    if (IsKeyPressed(KEY_Q))
    {
        if (pintaDebugger == true)
        {
            pintaDebugger = false;
            show_debugger_window = false;
        }
        else
        {
            pintaDebugger = true;
            show_debugger_window = true;
        }
    }
}

float ElMotorRaylib::ajustesRenderMusica(float value)
{
    MiColor colorPersonalizado(217, 181, 137, 255);
    Color customColor = {colorPersonalizado.r, colorPersonalizado.g, colorPersonalizado.b, colorPersonalizado.a}; // Color personalizado con opacidad completa
    ClearBackground(customColor);

    // Título del menú
    const char *titulo = "Ajustes";
    int tituloSize = 50;
    int tituloX = (width_ / 2) - (MeasureText(titulo, tituloSize) / 2);
    int tituloY = 50;
    MiColor colorPersonalizado2(44, 21, 22, 255);
    DibujarTextos(titulo, tituloX, tituloY, tituloSize, colorPersonalizado2);

    // Variables del slider
    int sliderWidth = 400;       // Ancho del slider
    int sliderHeight = 40;       // Altura del slider
    int sliderX = tituloX - 100; // Posición X del slider
    int sliderY = tituloY + 100; // Posición Y del slider
    int handleRadius = 20;       // Radio del círculo (control deslizante)
                                 // float value = 0.5f;           // Valor del slider (0.0 a 1.0)-----------------------valor a pasar

    Vector2 mousePos = GetMousePosition(); // tiene que ser este tipo por que es lo que devuelve esta funcion
    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON))
    {
        if (mousePos.x >= sliderX && mousePos.x <= sliderX + sliderWidth &&
            mousePos.y >= sliderY && mousePos.y <= sliderY + sliderHeight)
        {
            // Calcular el valor basado en la posición del mouse
            value = (mousePos.x - sliderX) / (float)sliderWidth;
            value = std::clamp(value, 0.0f, 1.0f); // Asegurar que esté entre 0.0 y 1.0
        }
    }

    // Dibujar slider
    DibujarRectangulo(sliderX, sliderY, sliderWidth, sliderHeight, MY_GOLD); // Línea del slider

    int fillWidth = value * sliderWidth;                                    // Ancho del rectángulo de relleno
    DibujarRectangulo(sliderX, sliderY, fillWidth, sliderHeight, MY_BROWN); // Línea del slider

    // Dibujar círculo (handle)
    int handleX = sliderX + value * sliderWidth;
    int handleY = sliderY + sliderHeight / 2;
    DibujarCirculo(handleX, handleY, handleRadius, MY_BLACK);

    // Mostrar el porcentaje seleccionado al lado del slider
    DibujarTextos(TextFormat(" %.0f%%", value * 100), sliderX + sliderWidth + 20, sliderY, 50, MY_BLACK);
    DibujarTextos("Sonido", sliderX - 200, sliderY, 50, MY_BLACK);

    const char *salir = "Presiona enter para salir";
    int screenWidth = (width_ / 2) - (MeasureText(salir, 50) / 2);
    int screenHeight = GetAlturaPantalla();

    DibujarTextos(salir, screenWidth, screenHeight - 100, 50, MY_BLACK);

    return value;
}

float ElMotorRaylib::ajustesRenderSFX(float value)
{
    MiColor colorPersonalizado(217, 181, 137, 255);
    Color customColor = {colorPersonalizado.r, colorPersonalizado.g, colorPersonalizado.b, colorPersonalizado.a}; // Color personalizado con opacidad completa
    ClearBackground(customColor);

    // variables del slider
    const char *titulo = "Ajustes";
    int tituloSize = 50;
    int tituloX = (width_ / 2) - (MeasureText(titulo, tituloSize) / 2);
    int tituloY = 50;
    int sliderWidth = 400;       // Ancho del slider
    int sliderHeight = 40;       // Altura del slider
    int sliderX = tituloX - 100; // Posición X del slider
    int sliderY = tituloY + 300; // Posición Y del slider
    int handleRadius = 20;       // Radio del círculo (control deslizante)

    Vector2 mousePos = GetMousePosition(); // tiene que ser este tipo por que es lo que devuelve esta funcion
    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON))
    {
        if (mousePos.x >= sliderX && mousePos.x <= sliderX + sliderWidth &&
            mousePos.y >= sliderY && mousePos.y <= sliderY + sliderHeight)
        {
            // Calcular el valor basado en la posición del mouse
            value = (mousePos.x - sliderX) / (float)sliderWidth;
            value = std::clamp(value, 0.0f, 1.0f); // Asegurar que esté entre 0.0 y 1.0
        }
    }

    // Dibujar slider
    DibujarRectangulo(sliderX, sliderY, sliderWidth, sliderHeight, MY_GOLD); // Línea del slider

    int fillWidth = value * sliderWidth;                                    // Ancho del rectángulo de relleno
    DibujarRectangulo(sliderX, sliderY, fillWidth, sliderHeight, MY_BROWN); // Línea del slider

    // Dibujar círculo (handle)
    int handleX = sliderX + value * sliderWidth;
    int handleY = sliderY + sliderHeight / 2;
    DibujarCirculo(handleX, handleY, handleRadius, MY_BLACK);

    // Mostrar el porcentaje seleccionado al lado del slider
    DibujarTextos(TextFormat(" %.0f%%", value * 100), sliderX + sliderWidth + 20, sliderY, 50, MY_BLACK);
    DibujarTextos("SFX", sliderX - 200, sliderY, 50, MY_BLACK);

    return value;
}

void ElMotorRaylib::dibujaGameover(bool perdido)
{
    if (perdido == true)
    {
        MiColor colorPersonalizado(217, 181, 137, 255);
        Color customColor = {colorPersonalizado.r, colorPersonalizado.g, colorPersonalizado.b, colorPersonalizado.a}; // Color personalizado con opacidad completa
        float x = (float)(GetScreenWidth() - GameOver.width) / 2.0f;
        float y = (float)(GetScreenHeight() - GameOver.height) / 2.0f;
        // DibujarTextos("3", GetAnchuraPantalla() / 2, GetAlturaPantalla() / 2, 50, RED);
        DrawTexturePro(
            GameOver,
            {0, 0, (float)GameOver.width, (float)GameOver.height},
            {x, y, (float)GameOver.width, (float)GameOver.height},
            {0, 0},
            0.0f,
            customColor);

        const char *salir = "Presiona enter para volver al menu";
        int screenWidth = (width_ / 2) - (MeasureText(salir, 50) / 2);
        int screenHeight = GetAlturaPantalla();

        DibujarTextos(salir, screenWidth, screenHeight - 100, 50, MY_BLACK);
    }
}

void ElMotorRaylib::animacionInicio(bool &animacion)
{
    static float tiempoTranscurrido = 0.0f;      // Tiempo acumulado para la animación
    static const float duracionAnimacion = 2.0f; // Duración total de la animación en segundos

    if (animacion)
    {
        // Posiciones iniciales y finales de la cámara
        Vector3 posicionInicial = {2.0f, 20.0f, 16.0f};
        Vector3 posicionFinal = {12.0f, 50.0f, 25.0f};
        Vector3 objetivoInicial = {2.0f, 0.0f, 2.0f};
        Vector3 objetivoFinal = {12.0f, 0.0f, 11.0f};

        // Incrementar el tiempo transcurrido
        tiempoTranscurrido += GetFrameTime();
        if (tiempoTranscurrido > duracionAnimacion)
        {
            tiempoTranscurrido = duracionAnimacion;
        }

        // Calcular el progreso de la animación (de 0.0 a 1.0)
        float progreso = tiempoTranscurrido / duracionAnimacion;

        // Interpolación lineal para la posición de la cámara
        camera_.position.x = posicionInicial.x + progreso * (posicionFinal.x - posicionInicial.x);
        camera_.position.y = posicionInicial.y + progreso * (posicionFinal.y - posicionInicial.y);
        camera_.position.z = posicionInicial.z + progreso * (posicionFinal.z - posicionInicial.z);

        // Interpolación lineal para el objetivo de la cámara
        camera_.target.x = objetivoInicial.x + progreso * (objetivoFinal.x - objetivoInicial.x);
        camera_.target.y = objetivoInicial.y + progreso * (objetivoFinal.y - objetivoInicial.y);
        camera_.target.z = objetivoInicial.z + progreso * (objetivoFinal.z - objetivoInicial.z);

        // Si la animación ha terminado
        if (tiempoTranscurrido >= duracionAnimacion)
        {
            animacion = false;                                 // Detener la animación
            tiempoTranscurrido = 0.0f;                         // Reiniciar el tiempo para futuras animaciones
            camera_.position = (Vector3){12.0f, 50.0f, 25.0f}; // Posición de la cámara
            camera_.target = (Vector3){12.0f, 0.0f, 11.0f};
        }
    }
}

// Devuelve la posición del mouse
MiVector2 ElMotorRaylib::ObtenerPosicionMouse()
{
    Vector2 posicion = GetMousePosition();
    return {posicion.x, posicion.y}; // Convierte a MiVector2
}

// Verifica si un botón del mouse está siendo presionado
bool ElMotorRaylib::BotonMousePresionado(int boton)
{
    return IsMouseButtonPressed(boton);
}

// Verifica si un botón del mouse está siendo soltado
bool ElMotorRaylib::BotonMouseSoltado(int boton)
{
    return IsMouseButtonReleased(boton);
}

int ElMotorRaylib::CalcularAnchoTexto(const std::string &texto, int tamanyoFuente)
{
    return MeasureText(texto.c_str(), tamanyoFuente); // Usa la función de Raylib
}

void ElMotorRaylib::DibujarRombo(int posX, int posY, int width, int height, MiColor color)
{
    // Calcular el centro del rombo
    int centroX = posX + width / 2;
    int centroY = posY + height / 2;

    // Calcular los vértices del rombo
    MiVector2 verticeSuperior = {static_cast<float>(centroX), static_cast<float>(posY)};
    MiVector2 verticeInferior = {static_cast<float>(centroX), static_cast<float>(posY + height)};
    MiVector2 verticeIzquierdo = {static_cast<float>(posX), static_cast<float>(centroY)};
    MiVector2 verticeDerecho = {static_cast<float>(posX + width), static_cast<float>(centroY)};

    // Dibujar el rombo como dos triángulos
    DibujarTriangulos(verticeSuperior, verticeIzquierdo, verticeDerecho, color);
    DibujarTriangulos(verticeInferior, verticeIzquierdo, verticeDerecho, color);
}

void ElMotorRaylib::CargarTextura(const std::string &nombre, const std::string &ruta)
{
    if (texturasCargadas.find(nombre) == texturasCargadas.end())
    {
        Texture2D textura = LoadTexture(ruta.c_str());
        texturasCargadas[nombre] = textura;
    }
    else
    {
        std::cerr << "La textura con el nombre '" << nombre << "' ya está cargada.\n";
    }
}

void ElMotorRaylib::DibujarTextura(const std::string &nombre, float x, float y, float escala, float rotacion, MiColor color)
{
    if (texturasCargadas.find(nombre) != texturasCargadas.end())
    {
        Texture2D &textura = texturasCargadas[nombre];
        Color colorRaylib = {color.r, color.g, color.b, color.a};

        DrawTexturePro(
            textura,
            {0, 0, (float)textura.width, (float)textura.height},                   // Región de la textura
            {x, y, (float)textura.width * escala, (float)textura.height * escala}, // Tamaño y posición
            {0, 0},                                                                // Centro de rotación
            rotacion,                                                              // Rotación
            colorRaylib);
    }
    else
    {
        std::cerr << "La textura con el nombre '" << nombre << "' no está cargada.\n";
    }
}

void ElMotorRaylib::LiberarTexturas()
{
    for (auto &par : texturasCargadas)
    {
        UnloadTexture(par.second);
    }
    texturasCargadas.clear();
}

void ElMotorRaylib::ImGuiRendeUI(EntityManager &em, MapSystem &map, FisicaSystem const &fisicasys)
{
    static int fps_i{60};
    static bool show_fps_window = false;
    static bool show_entities_window = false;
    static bool show_map_window = false;
    static bool show_fisicas = false;
    static bool show_paint_map_window = false;
    static bool show_ia = false;

    const std::vector<std::vector<int>> &mapMatrix = map.getMap();
    const std::vector<std::vector<int>> &paintMatrix = map.getColorMap();

    rlImGuiBegin();

    if (show_debugger_window)
    {
        // Ventana principal
        ImGui::SetNextWindowPos(ImVec2(GetScreenWidth() - 350, 10), ImGuiCond_Once); // Esquina superior derecha
        ImGui::SetNextWindowSize(ImVec2(340, 200), ImGuiCond_Once);                  // Tamaño inicial de la ventana

        // Pasamos el puntero a `show_debugger_window` para habilitar el botón de cerrar
        if (ImGui::Begin("Debugger", &show_debugger_window))
        {
            // Mostrar opciones para activar/desactivar ventanas adicionales
            ImGui::Checkbox("Mostrar FPS", &show_fps_window);
            ImGui::Checkbox("Mostrar Entidades", &show_entities_window);
            ImGui::Checkbox("Mostrar Mapa", &show_map_window);
            ImGui::Checkbox("Mostrar Mapa de Pintura", &show_paint_map_window);
            ImGui::Checkbox("Mostrar Fisicas", &show_fisicas);
            ImGui::Checkbox("Activar MoveOrDie", &enableMoveOrDie);
            ImGui::Checkbox("Pausar juego", &PausarJuego);
            ImGui::Checkbox("Mostrar IA", &show_ia);

        }
        ImGui::End();

        std::ifstream archivo("/home/yuri/Escritorio/almond_studio_abp24/src/utils/ia.json");
        nlohmann::json datos;
        archivo >> datos;
        archivo.close();

        if (show_ia)
        {
            iaManager managerdeia;

            static int current_entity_index = 0;
            auto entities = em.getEntitiesByType(EntityType::NPC); // Obtener las entidades desde el EntityManager.

            // Validar que el índice actual esté dentro del rango de las entidades disponibles.
            if (current_entity_index >= static_cast<int>(entities.size()))
            {
                current_entity_index = static_cast<int>(entities.size()) - 1;
            }

            if (!entities.empty() && current_entity_index >= 0)
            {
                ImGui::SetNextWindowPos(ImVec2(GetScreenWidth() - 350, 330), ImGuiCond_Once); // Posición de la ventana.
                ImGui::SetNextWindowSize(ImVec2(340, 350), ImGuiCond_Once);                   // Tamaño de la ventana.

                if (ImGui::Begin("Ventana de Editor IA", &show_ia))
                {
                    // Navegación entre entidades
                    if (ImGui::Button("Anterior"))
                    {
                        if (current_entity_index > 0)
                        {
                            current_entity_index--; // Ir a la entidad anterior.
                        }
                        else
                        {
                            current_entity_index = static_cast<int>(entities.size()) - 1; // Ir al último.
                        }
                    }

                    ImGui::SameLine();

                    if (ImGui::Button("Siguiente"))
                    {
                        if (current_entity_index < static_cast<int>(entities.size()) - 1)
                        {
                            current_entity_index++; // Ir a la siguiente entidad.
                        }
                        else
                        {
                            current_entity_index = 0; // Ir al primero.
                        }
                    }

                    ImGui::Separator();
                    // Obtener la entidad actual
                    const auto &entity = entities[current_entity_index];
                    ImGui::Text("Mostrando entidad %d de %d", current_entity_index + 1, static_cast<int>(entities.size()));
                    ImGui::Separator();

                    // Mostrar detalles basados en el tipo
                    ImGui::BulletText("ID: %d", entity.id);

                    static bool new_tieneBT = false;          
                    ImGui::Checkbox("Tiene BT", &new_tieneBT);
                    ImGui::Text("Tiene BT vale %d", new_tieneBT);

                    static float new_rasgo1 = 0.0f;         
                    ImGui::InputFloat("Rasgo1", &new_rasgo1, 0.1f, 1000.0f, "%.2f"); 
                    ImGui::Text("Rasgo1 %d", new_rasgo1);

                    static float new_rasgo2 = 0.0f;         
                    ImGui::InputFloat("Rasgo2", &new_rasgo2, 0.1f, 1000.0f, "%.2f"); 
                    ImGui::Text("Rasgo2 %d", new_rasgo2);

                    static float new_rasgo3 = 0.0f;         
                    ImGui::InputFloat("Rasgo3", &new_rasgo3, 0.1f, 1000.0f, "%.2f"); 
                    ImGui::Text("Rasgo3 %d", new_rasgo3);

                    static float new_tozudez = 0.0f;         
                    ImGui::InputFloat("Tozudez", &new_tozudez, 0.1f, 1.0f, "%.2f"); 
                    ImGui::Text("Todzudez %d", new_tozudez);


                    if (ImGui::Button("Guardar json y reiniciar"))
                    {
                        auto &iaComponent = em.ia.get(entities[current_entity_index].ia_key);
                        iaComponent.tieneBT = new_tieneBT;
                        iaComponent.rasgo1 = new_rasgo1;
                        iaComponent.rasgo2 = new_rasgo2;
                        iaComponent.rasgo3 = new_rasgo3;
                        iaComponent.tozudez = new_tozudez;

                        //std::cout << "Estructura antes de modificar:\n" << datos.dump(4) << std::endl;
                        if (datos.contains("npcs") && datos["npcs"].is_array() && !datos["npcs"].empty())
                        {
                            datos["npcs"][current_entity_index]["tieneBT"] = iaComponent.tieneBT;
                            datos["npcs"][current_entity_index]["rasgo1"] = iaComponent.rasgo1;
                            datos["npcs"][current_entity_index]["rasgo2"] = iaComponent.rasgo2;
                            datos["npcs"][current_entity_index]["rasgo3"] = iaComponent.rasgo3;
                            datos["npcs"][current_entity_index]["tozudez"] = iaComponent.tozudez;
                        }
                        //std::cout << "Estructura después de modificar:\n" << datos.dump(4) << std::endl;

                        //std::cout<<"EL ID NUEVO ES "<<datos["npcs"][current_entity_index]["tieneBT"]<<"\n";
                        managerdeia.GuardarJSON(datos, "/home/yuri/Escritorio/almond_studio_abp24/src/utils/ia.json");
                        managerdeia.cargarNPC("/home/yuri/Escritorio/almond_studio_abp24/src/utils/ia.json", em, entities[0] /*, entities[1], entities[2]*/);
                    }

                }
                ImGui::End();
            }
            else
            {
                // Si no hay entidades o el índice es inválido, mostrar un mensaje.
                ImGui::SetNextWindowPos(ImVec2(GetScreenWidth() - 350, 330), ImGuiCond_Once); // Posición de la ventana.
                ImGui::SetNextWindowSize(ImVec2(340, 100), ImGuiCond_Once);                   // Tamaño de la ventana.

                if (ImGui::Begin("Ventana de Entidades", &show_entities_window))
                {
                    ImGui::Text("No hay entidades disponibles.");
                }
                ImGui::End();
            }  
        }
        // Si la ventana del mapa está activada, dibujar la matriz
        if (show_map_window)
        {
            // Crear una ventana más grande para el mapa
            ImGui::SetNextWindowPos(ImVec2(10, GetScreenHeight() - 510), ImGuiCond_Once); // Posición: lado izquierdo abajo
            ImGui::SetNextWindowSize(ImVec2(300, 300), ImGuiCond_Once);                   // Tamaño más grande de la ventana

            ImGui::Begin("Mapa");

            // Dibujar la matriz como una tabla editable
            ImGui::Text("Mapa del juego:");

            static int selectedX = -1, selectedY = -1; // Coordenadas de la celda seleccionada
            static int newValue = 0;                   // Nuevo valor a asignar

            // Usar BeginTable para crear una tabla
            if (ImGui::BeginTable("MapTable", mapMatrix[0].size(), ImGuiTableFlags_Borders | ImGuiTableFlags_ScrollX | ImGuiTableFlags_ScrollY))
            {
                for (size_t i = 0; i < mapMatrix.size(); ++i)
                {
                    ImGui::TableNextRow(); // Mover al siguiente renglón
                    for (size_t j = 0; j < mapMatrix[i].size(); ++j)
                    {
                        ImGui::TableSetColumnIndex(j); // Colocar el índice de la columna

                        // Crear un identificador único para cada celda
                        std::string cellLabel = "Cell[" + std::to_string(i) + "][" + std::to_string(j) + "]";

                        // Mostrar el valor actual como texto clicable
                        if (ImGui::Selectable((std::to_string(mapMatrix[i][j]) + "##" + cellLabel).c_str(), selectedX == j && selectedY == i))
                        {
                            // Al hacer clic, guardar la posición seleccionada y el valor actual
                            selectedX = j;
                            selectedY = i;
                            newValue = mapMatrix[i][j];
                        }
                    }
                }
                ImGui::EndTable(); // Finalizar la tabla
            }

            // Si hay una celda seleccionada, mostrar un popup para cambiar su valor
            if (selectedX != -1 && selectedY != -1)
            {
                ImGui::OpenPopup("Editar Celda"); // Abrir el popup

                if (ImGui::BeginPopup("Editar Celda"))
                {
                    ImGui::Text("Editar posición [%d, %d]:", selectedY, selectedX);
                    ImGui::InputInt("Nuevo Valor", &newValue);

                    if (ImGui::Button("Aplicar"))
                    {
                        // Usar setTile para actualizar la matriz
                        map.setTile(selectedX, selectedY, newValue);
                        selectedX = -1; // Reiniciar selección
                        selectedY = -1;
                        ImGui::CloseCurrentPopup();
                    }

                    ImGui::SameLine();
                    if (ImGui::Button("Cancelar"))
                    {
                        selectedX = -1; // Reiniciar selección
                        selectedY = -1;
                        ImGui::CloseCurrentPopup();
                    }

                    ImGui::EndPopup();
                }
            }

            ImGui::End(); // Finalizar la ventana del mapa
        }
        if (show_paint_map_window)
        {
            // Obtener la matriz del mapa de pintura

            ImGui::SetNextWindowPos(ImVec2(10, GetScreenHeight() - 310), ImGuiCond_Once); // Ubicación a la derecha del mapa normal
            ImGui::SetNextWindowSize(ImVec2(300, 300), ImGuiCond_Once);

            ImGui::Begin("Mapa de Pintura");

            ImGui::Text("Mapa de Pintura:");

            // Coordenadas de selección de celda
            static int selectedX = -1, selectedY = -1;
            static int newValue = 0;

            if (ImGui::BeginTable("PaintTable", paintMatrix[0].size(), ImGuiTableFlags_Borders | ImGuiTableFlags_ScrollX | ImGuiTableFlags_ScrollY))
            {
                for (size_t i = 0; i < paintMatrix.size(); ++i)
                {
                    ImGui::TableNextRow();
                    for (size_t j = 0; j < paintMatrix[i].size(); ++j)
                    {
                        ImGui::TableSetColumnIndex(j);

                        std::string cellLabel = "PaintCell[" + std::to_string(i) + "][" + std::to_string(j) + "]";

                        if (ImGui::Selectable((std::to_string(paintMatrix[i][j]) + "##" + cellLabel).c_str(), selectedX == j && selectedY == i))
                        {
                            selectedX = j;
                            selectedY = i;
                            newValue = paintMatrix[i][j];
                        }
                    }
                }
                ImGui::EndTable();
            }

            // Si hay una celda seleccionada, permitir edición
            if (selectedX != -1 && selectedY != -1)
            {
                ImGui::OpenPopup("Editar Celda Pintura");

                if (ImGui::BeginPopup("Editar Celda Pintura"))
                {
                    ImGui::Text("Editar posición [%d, %d]:", selectedY, selectedX);
                    ImGui::InputInt("Nuevo Valor", &newValue);

                    if (ImGui::Button("Aplicar"))
                    {
                        map.setTileColor(selectedX, selectedY, newValue); // Función que debes implementar en MapSystem
                        selectedX = -1;
                        selectedY = -1;
                        ImGui::CloseCurrentPopup();
                    }

                    ImGui::SameLine();
                    if (ImGui::Button("Cancelar"))
                    {
                        selectedX = -1;
                        selectedY = -1;
                        ImGui::CloseCurrentPopup();
                    }

                    ImGui::EndPopup();
                }
            }

            ImGui::End();
        }

        if (show_fps_window)
        {
            ImGui::SetNextWindowPos(ImVec2(GetScreenWidth() - 350, 220), ImGuiCond_Once); // Debajo de la ventana principal
            ImGui::SetNextWindowSize(ImVec2(340, 100), ImGuiCond_Once);
            ImGui::Begin("Ventana de FPS", &show_fps_window); // Pasamos el puntero para que cierre la ventana con el botón de cerrar
            ImGui::Text("FPS Actual: %d", GetFPS());
            ImGui::Text("Objetivo FPS: %d", fps_i);
            // Control del target FPS
            ImGui::SliderInt("FPS", &fps_i, 1, 100);
            SetTargetFPS(fps_i);
            ImGui::End();
        }

        // Ventana de Entidades
        if (show_entities_window)
        {
            static int current_entity_index = 0;
            auto entities = em.getEntities(); // Obtener las entidades desde el EntityManager.

            // Validar que el índice actual esté dentro del rango de las entidades disponibles.
            if (current_entity_index >= static_cast<int>(entities.size()))
            {
                current_entity_index = static_cast<int>(entities.size()) - 1;
            }

            if (!entities.empty() && current_entity_index >= 0)
            {
                ImGui::SetNextWindowPos(ImVec2(GetScreenWidth() - 350, 330), ImGuiCond_Once); // Posición de la ventana.
                ImGui::SetNextWindowSize(ImVec2(340, 350), ImGuiCond_Once);                   // Tamaño de la ventana.

                if (ImGui::Begin("Ventana de Entidades", &show_entities_window))
                {
                    // Navegación entre entidades
                    if (ImGui::Button("Anterior"))
                    {
                        if (current_entity_index > 0)
                        {
                            current_entity_index--; // Ir a la entidad anterior.
                        }
                        else
                        {
                            current_entity_index = static_cast<int>(entities.size()) - 1; // Ir al último.
                        }
                    }

                    ImGui::SameLine();

                    if (ImGui::Button("Siguiente"))
                    {
                        if (current_entity_index < static_cast<int>(entities.size()) - 1)
                        {
                            current_entity_index++; // Ir a la siguiente entidad.
                        }
                        else
                        {
                            current_entity_index = 0; // Ir al primero.
                        }
                    }

                    ImGui::Separator();
                    // Obtener la entidad actual
                    const auto &entity = entities[current_entity_index];
                    ImGui::Text("Mostrando entidad %d de %d", current_entity_index + 1, static_cast<int>(entities.size()));
                    ImGui::Separator();

                    // Mostrar detalles basados en el tipo
                    ImGui::BulletText("ID: %d", entity.id);
                    if (entity.type == EntityType::PLAYER)
                    {
                        ImGui::BulletText("Tipo: Jugador");
                        auto &fisica = em.fisicas.get(entity.fisica_key);
                        ImGui::BulletText("Vida: %.2f", fisica.vida);
                        auto &bomb = em.bombs.get(entity.bomb_key);
                        ImGui::BulletText("Rango: %d", bomb.expRange);
                        ImGui::BulletText("Bombas: %d", bomb.maxBombs);
                        //ImGui::BulletText("Rondas: %d", fisica.rondasGanadas);
                        // Mostrar las posiciones X y Z
                        ImGui::Separator();
                        ImGui::BulletText("PosX: %.2f, PosZ: %.2f", fisica.x, fisica.z);
                    }
                    else if (entity.type == EntityType::NPC)
                    {
                        ImGui::BulletText("Tipo: NPC");
                        auto &fisica = em.fisicas.get(entity.fisica_key);
                        ImGui::BulletText("Vida: %.2f", fisica.vida);
                        auto &bomb = em.bombs.get(entity.bomb_key);
                        ImGui::BulletText("Rango: %d", bomb.expRange);
                        ImGui::BulletText("Bombas: %d", bomb.maxBombs);
                        //ImGui::BulletText("Rondas: %d", fisica.rondasGanadasNPC);
                        // Mostrar las posiciones X y Z
                        ImGui::Separator();
                        ImGui::BulletText("PosX: %.2f, PosZ: %.2f", fisica.x, fisica.z);
                    }
                    else if (entity.type == EntityType::DESTRUIBLE)
                    {
                        ImGui::BulletText("Tipo: Destruible");
                    }
                    else if (entity.type == EntityType::BOMBA)
                    {
                        ImGui::BulletText("Tipo: Bomba");
                        auto &fisica = em.fisicas.get(entity.fisica_key);
                        auto &bomb = em.bombs.get(entity.bomb_key);
                        ImGui::BulletText("Rango: %d", bomb.expRange);
                        ImGui::BulletText("Propietario: %d", bomb.ownerId);
                        ImGui::Separator();
                        float deltaTime = GetFrameTime();
                        float aux = bomb.lifetime - deltaTime;
                        ImGui::BulletText("Tiempo para que explote: %.2f", aux);
                        // Mostrar las posiciones X y Z
                        ImGui::BulletText("PosX: %.2f, PosZ: %.2f", fisica.x, fisica.z);
                    }
                    else if (entity.type == EntityType::POWERUP)
                    {
                        ImGui::BulletText("Tipo: PowerUp");
                    }
                    else if (entity.type == EntityType::SOUND)
                    {
                        ImGui::BulletText("Tipo: Sonido");
                    }
                    else
                    {
                        ImGui::BulletText("Tipo: Desconocido");
                    }

                    static float new_positionx = 0.0f;                                // Variable para almacenar la nueva posición
                    static float new_positionz = 0.0f;                                // Variable para almacenar la nueva posición
                    ImGui::InputFloat("PosX", &new_positionx, 0.1f, 1000.0f, "%.2f"); // Campo de entrada para la posición
                    ImGui::InputFloat("PosZ", &new_positionz, 0.1f, 1000.0f, "%.2f"); // Campo de entrada para la posición
                    if (ImGui::Button("Actualizar posición"))
                    {
                        auto &fisica = em.fisicas.get(entities[current_entity_index].fisica_key);
                        fisica.x = new_positionx;
                        fisica.z = new_positionz;
                        fisica.tileX = static_cast<int>(fisica.x / 2);
                        fisica.tileZ = static_cast<int>(fisica.z / 2);
                    }

                    ImGui::Separator(); // Línea divisoria para mayor claridad

                    // Desplegable BombComponent
                    if (ImGui::CollapsingHeader("BombComponent"))
                    {
                        // Aquí puedes agregar cualquier funcionalidad que desees para este componente.
                        ImGui::Text("Opciones de BombComponent:");
                        auto &bomb = em.bombs.get(entities[current_entity_index].bomb_key);
                        static int cantidad = 0;
                        ImGui::InputInt("Bombas", &cantidad, 1, 10); // Campo de entrada para la posición X
                        if (ImGui::Button("Actualizar Bomba"))
                        {
                            // Limitamos el rango entre 1 y 9
                            if (cantidad < 1)
                                cantidad = 1;
                            if (cantidad > 9)
                                cantidad = 9;
                            bomb.maxBombs = cantidad;
                        }
                        static int Rango = 1;
                        ImGui::InputInt("Rango", &Rango, 1, 10); // Campo de entrada para la posición X
                        if (ImGui::Button("Actualizar Rango"))
                        {
                            if (Rango < 1)
                                Rango = 1;
                            if (Rango > 9)
                                Rango = 9;
                            bomb.expRange = Rango;
                        }
                    }
                    // Desplegable IAComponent
                    // Desplegable IAComponent
                    if (ImGui::CollapsingHeader("IAComponent"))
                    {
                        auto &iacomponent = em.ia.get(entities[current_entity_index].ia_key);
                        // Mostrar si tiene BT usando ImGui
                        ImGui::Text("Tiene BT: %s", iacomponent.tieneBT ? "true" : "false");
                        if (iacomponent.tieneBT == true)
                        {
                            ImGui::Text("Árbol de Decisión:");

                            // Obtener lista de dibujo para la ventana actual
                            ImDrawList *drawList = ImGui::GetWindowDrawList();
                            ImVec2 windowPos = ImGui::GetWindowPos();
                            ImVec2 cursorPos = ImGui::GetCursorScreenPos();

                            // Coordenadas base (ajusta según el espacio que desees)
                            ImVec2 root = ImVec2(cursorPos.x + 170, cursorPos.y + 50); // Nodo raíz
                            ImVec2 leftChild = ImVec2(root.x - 100, root.y + 100);     // Hijo izquierdo
                            ImVec2 rightChild = ImVec2(root.x + 50, root.y + 100);     // Hijo derecho

                            // Subnodos del hijo izquierdo
                            ImVec2 leftSub1 = ImVec2(leftChild.x - 50, leftChild.y + 100);
                            ImVec2 leftSub2 = ImVec2(leftChild.x, leftChild.y + 100);
                            ImVec2 leftSub3 = ImVec2(leftChild.x + 50, leftChild.y + 100);

                            // Subnodos del hijo derecho
                            ImVec2 rightSub1 = ImVec2(rightChild.x - 50, rightChild.y + 100);
                            ImVec2 rightSub2 = ImVec2(rightChild.x, rightChild.y + 100);
                            ImVec2 rightSub3 = ImVec2(rightChild.x + 50, rightChild.y + 100);

                            // Función para dibujar nodos
                            auto DrawNode = [&](ImVec2 position, const char *label, const char *tooltipText, bool isActive, float additionalInfo)
                            {
                                float radius = 20.0f;

                                // Cambiar el color del nodo según si está activo
                                ImU32 color = isActive ? IM_COL32(0, 255, 0, 255) : IM_COL32(255, 200, 0, 255); // Verde si activo, amarillo si no
                                drawList->AddCircleFilled(position, radius, color);
                                drawList->AddText(ImVec2(position.x - 10, position.y - 10), IM_COL32(0, 0, 0, 255), label);

                                // Detectar si el ratón está encima
                                ImVec2 mousePos = ImGui::GetMousePos();
                                float dist = sqrtf((mousePos.x - position.x) * (mousePos.x - position.x) +
                                                   (mousePos.y - position.y) * (mousePos.y - position.y));

                                if (dist <= radius)
                                {
                                    ImGui::BeginTooltip();
                                    ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "%s", tooltipText); // Texto en amarillo
                                    ImGui::Text("Calculo: %.2f", additionalInfo);
                                    ImGui::EndTooltip();
                                }
                            };

                            // Función para dibujar líneas entre nodos
                            auto DrawConnection = [&](ImVec2 from, ImVec2 to)
                            {
                                drawList->AddLine(from, to, IM_COL32(255, 255, 0, 255), 2.0f); // Línea amarilla
                            };

                            // Dibujar conexiones principales
                            DrawConnection(root, leftChild);  // Conexión al hijo izquierdo
                            DrawConnection(root, rightChild); // Conexión al hijo derecho

                            // Dibujar conexiones de subnodos (hijo izquierdo)
                            DrawConnection(leftChild, leftSub1);
                            DrawConnection(leftChild, leftSub2);
                            DrawConnection(leftChild, leftSub3);

                            // Dibujar conexiones de subnodos (hijo derecho)
                            DrawConnection(rightChild, rightSub1);
                            DrawConnection(rightChild, rightSub2);
                            DrawConnection(rightChild, rightSub3);

                            // Dibujar nodos principales
                            DrawNode(root, "->", "Estoy a salvo", iacomponent.estadoDebugger == 0, iacomponent.waitsUsados);
                            DrawNode(leftChild, "SI", "Respuesta: Sí", false, iacomponent.waitsUsados);
                            DrawNode(rightChild, "NO", "Respuesta: No", false, iacomponent.waitsUsados);

                            // Dibujar subnodos (hijo izquierdo)
                            DrawNode(leftSub1, "H", "Generar un camino de huida", iacomponent.estadoDebugger == 1, iacomponent.dangerLevel * (1 - iacomponent.hasHuidaPath));
                            DrawNode(leftSub2, "I", "Generar un camino de ida", iacomponent.estadoDebugger == 2, (1 - iacomponent.dangerLevel) * (1 - iacomponent.hasPath));
                            DrawNode(leftSub3, "W", "Esperar para decidir", iacomponent.estadoDebugger == 5, iacomponent.waitsUsados);

                            // Dibujar subnodos (hijo derecho)
                            DrawNode(rightSub1, "NPC", "Mover al NPC a una nueva posición", iacomponent.estadoDebugger == 3, iacomponent.hasPath * (1 - iacomponent.inPositionToPlaceBomb));
                            DrawNode(rightSub2, "B", "Poner una bomba en la posición actual", iacomponent.estadoDebugger == 4, iacomponent.inPositionToPlaceBomb * iacomponent.canEscapeAfterBomb);
                            DrawNode(rightSub3, "W", "Esperar y no realizar ninguna acción", iacomponent.estadoDebugger == 6, iacomponent.waitsUsados);

                            // Espaciado para evitar superposición con otros elementos
                            ImGui::Dummy(ImVec2(0, 300)); // Ajusta este valor según el tamaño del árbol

                            ImGui::Separator(); // Línea divisoria para mayor claridad
                            ImGui::Text("Donde me pongo a cubierto");
                            ImGui::BulletText("PosX: %.2f, PosZ: %.2f", iacomponent.dondeVoyX, iacomponent.dondeVoyZ);
                            ImGui::Text("Busco camino hasta");
                            ImGui::BulletText("PosX: %.2f, PosZ: %.2f", iacomponent.buscoCaminoX, iacomponent.buscoCaminoZ);
                            ImGui::Text("Siguiente nodo");
                            ImGui::BulletText("PosX: %.2f, PosZ: %.2f", iacomponent.siguienteCaminoX, iacomponent.siguienteCaminoZ);
                            ImGui::Text("Nivel de peligro actual");
                            ImGui::BulletText("Peligro: %.2f", iacomponent.dangerLevel);
                            ImGui::Text("Distancia hasta la bomba");
                            ImGui::BulletText("Distancia: %.2f", iacomponent.distanceToBomb);
                            ImGui::Text("Distancia al objetivo");
                            ImGui::BulletText("Distancia: %.2f", iacomponent.distanceToTarget);
                            ImGui::Text("Distancia caminada");
                            ImGui::BulletText("Distancia: %.2f", iacomponent.distanceTraveled);

                            EmpezarModo3D();
                            DibujarCubo({iacomponent.dondeVoyZ * 2, 0.0f, iacomponent.dondeVoyX * 2}, size, size / 2, size, MY_VIOLET);
                            DibujarAlambresCubo({iacomponent.dondeVoyZ * 2, 0.0f, iacomponent.dondeVoyX * 2}, size, size / 2, size, MY_BLACK);

                            DibujarCubo({iacomponent.buscoCaminoZ * 2, 0.0f, iacomponent.buscoCaminoX * 2}, size, size * 2, size, MY_LIME);
                            DibujarAlambresCubo({iacomponent.buscoCaminoZ * 2, 0.0f, iacomponent.buscoCaminoX * 2}, size, size * 2, size, MY_BLACK);

                            // DibujarCubo({iacomponent.siguienteCaminoZ *2, 0.0f, iacomponent.siguienteCaminoX *2}, size, size*2, size, MY_SKYBLUE);
                            // DibujarAlambresCubo({iacomponent.siguienteCaminoZ *2, 0.0f, iacomponent.siguienteCaminoX *2}, size, size*2, size, MY_BLACK);

                            // Recorrer los vectores camx y camz
                            for (size_t i = 1; i < iacomponent.camx.size(); ++i)
                            {
                                float posX = iacomponent.camx[i] * 2.0f;
                                float posZ = iacomponent.camz[i] * 2.0f;

                                // Dibujar cubo sólido en la posición calculada
                                DibujarCubo({posZ, 0.0f, posX}, size, size * 2, size, MY_SKYBLUE);

                                // Dibujar contorno del cubo en la misma posición
                                DibujarAlambresCubo({posZ, 0.0f, posX}, size, size * 2, size, MY_BLACK);
                            }
                            AcabarModo3D();
                        }
                    }
                    if (ImGui::CollapsingHeader("Nueva IA"))
                    {
                        auto &iacomponent = em.ia.get(entities[current_entity_index].ia_key);
                        ImGui::Text("CAMINO");
                        ImGui::BulletText("Calculo: %.2f",  iacomponent.caminolargo);
                        ImGui::Separator(); // Línea divisoria para mayor claridad
                        ImGui::Text("HUIR");
                        ImGui::BulletText("Calculo: %.2f", iacomponent.huirlargo);
                        ImGui::Separator(); // Línea divisoria para mayor claridad
                        ImGui::Text("POWER UP");
                        ImGui::BulletText("Calculo: %.2f", iacomponent.powerlargo);
                        ImGui::Separator(); // Línea divisoria para mayor claridad
                        ImGui::Text("ATACAR");
                        ImGui::BulletText("Calculo: %.2f", iacomponent.atacarlargo);
                        ImGui::Separator(); // Línea divisoria para mayor claridad
                        ImGui::Text("POR DEFECTO");
                        ImGui::BulletText("Calculo: %.2f", iacomponent.defaultlargo);
                        ImGui::Separator(); // Línea divisoria para mayor claridad
                        ImGui::Text("MAPA");
                        // Tamaño de cada celda en píxeles
                        const float cellSize = 20.0f; 

                        static int mapaActual = 0;  // Índice del mapa actual (0 a 4)

                        // Botones para cambiar de mapa
                        ImGui::Text("Seleccionar Mapa:");
                        if (ImGui::Button("CAMINO")) mapaActual = 0; ImGui::SameLine();
                        if (ImGui::Button("HUIR")) mapaActual = 1; ImGui::SameLine();
                        if (ImGui::Button("POWER UP")) mapaActual = 2; ImGui::SameLine();
                        if (ImGui::Button("ATACAR")) mapaActual = 3; ImGui::SameLine();
                        if (ImGui::Button("Default")) mapaActual = 4;

                        ImGui::Separator();  // Línea divisoria

                        // Obtener el mapa seleccionado
                        std::vector<std::vector<float>>* mapaSeleccionado = nullptr;
                        switch (mapaActual) {
                            case 0: mapaSeleccionado = &iacomponent.mapaProbabilidades; break;
                            case 1: mapaSeleccionado = &iacomponent.mapaProbabilidades1; break;
                            case 2: mapaSeleccionado = &iacomponent.mapaProbabilidades2; break;
                            case 3: mapaSeleccionado = &iacomponent.mapaProbabilidades3; break;
                            case 4: mapaSeleccionado = &iacomponent.mapaProbabilidades4; break;
                        }

                        // Dibujar el mapa si está seleccionado correctamente
                        if (mapaSeleccionado && !mapaSeleccionado->empty()) {
                            int rows = mapaSeleccionado->size();
                            int cols = rows > 0 ? (*mapaSeleccionado)[0].size() : 0;

                            ImGui::BeginChild("Mapa", ImVec2(cols * cellSize, rows * cellSize), true);
                            for (int i = 0; i < rows; i++) {
                                for (int j = 0; j < cols; j++) {
                                    float score = (*mapaSeleccionado)[i][j];

                                    // Definir el color de la celda
                                    ImVec4 color;
                                    bool useBlackText = false;
                                    if (score == -1.0f) { 
                                        color = ImVec4(0.2f, 0.2f, 0.2f, 1.0f);  // Gris oscuro (inaccesible)
                                    } else if (score < 1.0f) {
                                        color = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);  // Rojo (baja puntuación)
                                        useBlackText = true;
                                    } else if (score < 3.0f) {
                                        color = ImVec4(1.0f, 1.0f, 0.0f, 1.0f);  // Amarillo (puntuación media)
                                        useBlackText = true;
                                    } else {
                                        color = ImVec4(0.0f, 1.0f, 0.0f, 1.0f);  // Verde (alta puntuación)
                                        useBlackText = true;
                                    }

                                    // Formatear el float con 2 decimales y agregar ID único
                                    char label[32];
                                    std::sprintf(label, "%.2f##%d_%d", score, i, j);

                                    // Aplicar colores al botón
                                    ImGui::PushStyleColor(ImGuiCol_Button, color);
                                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, color);
                                    ImGui::PushStyleColor(ImGuiCol_ButtonActive, color);

                                    // Si el color es rojo, amarillo o verde, hacer que el texto sea negro
                                    if (useBlackText) {
                                        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0, 0, 0, 1));
                                    }

                                    ImGui::Button(label, ImVec2(cellSize, cellSize));

                                    // Restaurar el color del texto si se cambió
                                    if (useBlackText) {
                                        ImGui::PopStyleColor();
                                    }

                                    ImGui::PopStyleColor(3);

                                    // Mostrar tooltip con el valor cuando el cursor está encima
                                    if (ImGui::IsItemHovered()) {
                                        ImGui::SetTooltip("Valor: %.2f", score);
                                    }

                                    // Espaciado horizontal
                                    if (j < cols - 1)
                                        ImGui::SameLine();
                                }
                            }
                            ImGui::EndChild();
                        }
                    }
                    // Desplegable Añadir PowerUps
                    if (ImGui::CollapsingHeader("Añadir PowerUps"))
                    {
                        ImGui::Text("Opciones de Añadir PowerUps:");
                        auto &bomb = em.bombs.get(entities[current_entity_index].bomb_key);
                        auto &fisica = em.fisicas.get(entities[current_entity_index].fisica_key);
                        if (ImGui::Button("BOMB_UP"))
                        {
                            // Lógica para BOMB_UP
                            bomb.maxBombs += 1;
                        }
                        ImGui::SameLine(); // Coloca el siguiente botón en la misma línea

                        if (ImGui::Button("BOMB_DOWN"))
                        {
                            // Lógica para BOMB_DOWN
                            if (bomb.maxBombs > 0)
                                bomb.maxBombs -= 1;
                        }

                        if (ImGui::Button("EXP_RANGE_UP"))
                        {
                            // Lógica para EXP_RANGE_UP
                            if (bomb.expRange < 9)
                                bomb.expRange += 1;
                        }
                        ImGui::SameLine();

                        if (ImGui::Button("EXP_RANGE_DOWN"))
                        {
                            // Lógica para EXP_RANGE_DOWN
                            if (bomb.expRange > 0)
                                bomb.expRange -= 1;
                        }

                        if (ImGui::Button("EXP_RANGE_MAX"))
                        {
                            // Lógica para EXP_RANGE_MAX
                            bomb.expRange = 9;
                        }

                        if (ImGui::Button("SPEED_UP"))
                        {
                            // Lógica para SPEED_UP
                            fisica.vx += 0.1f;
                            fisica.vz += 0.1f;
                        }
                        ImGui::SameLine();

                        if (ImGui::Button("SPEED_DOWN"))
                        {
                            // Lógica para SPEED_DOWN
                            if (fisica.vx > 0.15f && fisica.vz > 0.15f)
                            {
                                fisica.vx -= 0.1f;
                                fisica.vz -= 0.1f;
                            }
                        }

                        if (ImGui::Button("PUSH_BOMB"))
                        {
                            // Lógica para PUSH_BOMB
                            fisica.canPushBombs = true;
                        }
                    }
                }
                ImGui::End();
            }
            else
            {
                // Si no hay entidades o el índice es inválido, mostrar un mensaje.
                ImGui::SetNextWindowPos(ImVec2(GetScreenWidth() - 350, 330), ImGuiCond_Once); // Posición de la ventana.
                ImGui::SetNextWindowSize(ImVec2(340, 100), ImGuiCond_Once);                   // Tamaño de la ventana.

                if (ImGui::Begin("Ventana de Entidades", &show_entities_window))
                {
                    ImGui::Text("No hay entidades disponibles.");
                }
                ImGui::End();
            }
        }

        if (show_fisicas)
        {
            for (auto e : em.getEntities())
            {
                if (e.type == EntityType::NPC)
                {
                    auto &fisica = em.fisicas.get(e.fisica_key);
                    auto &render = em.renders.get(e.render_key);
                    // ImGui::SetNextWindowPos(ImVec2(10, GetScreenHeight() - 510), ImGuiCond_Once); // Posición: lado izquierdo abajo
                    // ImGui::SetNextWindowSize(ImVec2(600, 500), ImGuiCond_Once);                   // Tamaño más grande de la ventana
                    // ImGui::Begin("Mapa");
                    //// Dibujar la matriz como una tabla editable
                    // ImGui::Text("Mapa del juego:");
                    // ImGui::End();

                    EmpezarModo3D();
                    DibujarAlambresCubo({fisica.x, fisica.y, fisica.z}, size, size / 2, size, MY_VIOLET);
                    // render.size = 1.5f;
                    render.color = MY_TRANSPARENTE;
                    if (fisica.vx > 0)
                    {
                        if(fisica.chocaZ)
                        {
                            DibujarCubo({fisica.x, fisica.y + 1.5f, fisica.z + 1.0f}, 0.5f, 0.0f, 2.0f, MY_RED);
                        }
                        else{
                            DibujarCubo({fisica.x, fisica.y + 1.5f, fisica.z + 1.0f}, 0.5f, 0.0f, 2.0f, MY_WHITE);
                        }
                    }
                    if (fisica.vx < 0)
                    {
                        if(fisica.chocaZ)
                        {
                            DibujarCubo({fisica.x, fisica.y + 1.5f, fisica.z - 1.0f}, 0.5f, 0.0f, 2.0f, MY_RED);
                        }
                        else{
                            DibujarCubo({fisica.x, fisica.y + 1.5f, fisica.z -
                             1.0f}, 0.5f, 0.0f, 2.0f, MY_WHITE);
                        }
                    }
                    if (fisica.vz > 0)
                    {
                        if(fisica.chocaX)
                        {
                            DibujarCubo({fisica.x + 1.0f, fisica.y + 1.5f, fisica.z}, 2.0f, 0.0f, 0.5f, MY_RED);
                        }
                        else{
                            DibujarCubo({fisica.x + 1.0f, fisica.y + 1.5f, fisica.z}, 2.0f, 0.0f, 0.5f, MY_WHITE);
                        }
                    }
                    if (fisica.vz < 0)
                    {
                        if(fisica.chocaX)
                        {
                            DibujarCubo({fisica.x - 1.0f, fisica.y + 1.5f, fisica.z}, 2.0f, 0.0f, 0.5f, MY_RED);
                        }
                        else{
                            DibujarCubo({fisica.x - 1.0f, fisica.y + 1.5f, fisica.z}, 2.0f, 0.0f, 0.5f, MY_WHITE);
                        }
                    }


                    // DibujarCubo({iacomponent.dondeVoyZ *2, 0.0f, iacomponent.dondeVoyX *2}, size, size/2, size, MY_VIOLET);
                    // DibujarAlambresCubo({iacomponent.dondeVoyZ *2, 0.0f, iacomponent.dondeVoyX *2}, size, size/2, size, MY_BLACK);
                    // DibujarCubo({iacomponent.buscoCaminoZ *2, 0.0f, iacomponent.buscoCaminoX *2}, size, size*2, size, MY_LIME);
                    // DibujarAlambresCubo({iacomponent.buscoCaminoZ *2, 0.0f, iacomponent.buscoCaminoX *2}, size, size*2, size, MY_BLACK);
                    // // DibujarCubo({iacomponent.siguienteCaminoZ *2, 0.0f, iacomponent.siguienteCaminoX *2}, size, size*2, size, MY_SKYBLUE);
                    // // DibujarAlambresCubo({iacomponent.siguienteCaminoZ *2, 0.0f, iacomponent.siguienteCaminoX *2}, size, size*2, size, MY_BLACK);
                    // // Recorrer los vectores camx y camz
                    // for (size_t i = 1; i < iacomponent.camx.size(); ++i) {
                    //     float posX = iacomponent.camx[i] * 2.0f;
                    //     float posZ = iacomponent.camz[i] * 2.0f;
                    //     // Dibujar cubo sólido en la posición calculada
                    //     DibujarCubo({posZ, 0.0f, posX}, size, size * 2, size, MY_SKYBLUE);
                    //     // Dibujar contorno del cubo en la misma posición
                    //     DibujarAlambresCubo({posZ, 0.0f, posX}, size, size * 2, size, MY_BLACK);
                    // }
                    AcabarModo3D();
                } else if(e.type == EntityType::PLAYER){
                    auto &fisica = em.fisicas.get(e.fisica_key);
                    auto &render = em.renders.get(e.render_key);
                    // ImGui::SetNextWindowPos(ImVec2(10, GetScreenHeight() - 510), ImGuiCond_Once); // Posición: lado izquierdo abajo
                    // ImGui::SetNextWindowSize(ImVec2(600, 500), ImGuiCond_Once);                   // Tamaño más grande de la ventana
                    // ImGui::Begin("Mapa");
                    //// Dibujar la matriz como una tabla editable
                    // ImGui::Text("Mapa del juego:");
                    // ImGui::End();

                    EmpezarModo3D();
                    DibujarAlambresCubo({fisica.x, fisica.y, fisica.z}, size, size / 2, size, MY_VIOLET);
                    // render.size = 1.5f;
                    render.color = MY_TRANSPARENTE;

                    if (fisica.vz > 0)
                    {
                        if(fisica.chocaZ){
                            DibujarCubo({fisica.x, fisica.y + 1.5f, fisica.z + 1.0f}, 0.5f, 0.0f, 2.0f, MY_RED);
                        }
                        else{
                            DibujarCubo({fisica.x, fisica.y + 1.5f, fisica.z + 1.0f}, 0.5f, 0.0f, 2.0f, MY_WHITE);
                        } 
                    }
                    if (fisica.vz< 0)
                    {
                        if(fisica.chocaZ){
                            DibujarCubo({fisica.x, fisica.y + 1.5f, fisica.z - 1.0f}, 0.5f, 0.0f, 2.0f, MY_RED);
                        }
                        else{
                            DibujarCubo({fisica.x, fisica.y + 1.5f, fisica.z - 1.0f}, 0.5f, 0.0f, 2.0f, MY_WHITE);
                        } 
                    }
                    if (fisica.vx > 0)
                    {
                        if(fisica.chocaX){
                            DibujarCubo({fisica.x + 1.0f, fisica.y + 1.5f, fisica.z}, 2.0f, 0.0f, 0.5f, MY_RED);
                        }
                        else{
                            DibujarCubo({fisica.x + 1.0f, fisica.y + 1.5f, fisica.z}, 2.0f, 0.0f, 0.5f, MY_WHITE);
                        } 
                    }
                    if (fisica.vx < 0)
                    {
                        if(fisica.chocaX){
                            DibujarCubo({fisica.x - 1.0f, fisica.y + 1.5f, fisica.z}, 2.0f, 0.0f, 0.5f, MY_RED);
                        }
                        else{
                            DibujarCubo({fisica.x - 1.0f, fisica.y + 1.5f, fisica.z}, 2.0f, 0.0f, 0.5f, MY_WHITE);
                        } 
                    }

                    //if(fisicasys.)

                    AcabarModo3D();

                }
            }
        }
        else
        {
            for (auto e : em.getEntities())
            {
                if (e.type == EntityType::PLAYER)
                {
                    auto &fisica = em.fisicas.get(e.fisica_key);
                    auto &render = em.renders.get(e.render_key);
                    EmpezarModo3D();
                    // DibujarAlambresCubo({fisica.x, fisica.y, fisica.z}, size, size/2, size, MY_VIOLET);
                    render.size = 2.0f;
                    render.color = MY_BLUE;
                    AcabarModo3D();
                }
                if (e.type == EntityType::NPC)
                {
                    auto &fisica = em.fisicas.get(e.fisica_key);
                    auto &render = em.renders.get(e.render_key);
                    EmpezarModo3D();
                    // DibujarAlambresCubo({fisica.x, fisica.y, fisica.z}, size, size/2, size, MY_VIOLET);
                    render.size = 2.0f;
                    render.color = MY_RED;
                    AcabarModo3D();
                }
            }
        }
    }

    rlImGuiEnd();
}
