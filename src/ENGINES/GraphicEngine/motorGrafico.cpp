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

// Colores predeterminados o mas usados
#define MY_LIGHTGRAY \
    (MiColor) { 200, 200, 200, 255 } // Light Gray
#define MY_GRAY \
    (MiColor) { 130, 130, 130, 255 } // Gray
#define MY_DARKGRAY \
    (MiColor) { 80, 80, 80, 255 } // Dark Gray
#define MY_YELLOW \
    (MiColor) { 253, 249, 0, 255 } // Yellow
#define MY_GOLD \
    (MiColor) { 255, 203, 0, 255 } // Gold
#define MY_ORANGE \
    (MiColor) { 255, 161, 0, 255 } // Orange
#define MY_PINK \
    (MiColor) { 255, 109, 194, 255 } // Pink
#define MY_RED \
    (MiColor) { 220, 20, 60, 255 } // Red
#define MY_MAROON \
    (MiColor) { 190, 33, 55, 255 } // Maroon
#define MY_GREEN \
    (MiColor) { 0, 228, 48, 255 } // Green
#define MY_LIME \
    (MiColor) { 0, 158, 47, 255 } // Lime
#define MY_DARKGREEN \
    (MiColor) { 0, 117, 44, 255 } // Dark Green
#define MY_SKYBLUE \
    (MiColor) { 102, 191, 255, 255 } // Sky Blue
#define MY_BLUE \
    (MiColor) { 0, 121, 241, 255 } // Blue
#define MY_DARKBLUE \
    (MiColor) { 0, 82, 172, 255 } // Dark Blue
#define MY_PURPLE \
    (MiColor) { 200, 122, 255, 255 } // Purple
#define MY_VIOLET \
    (MiColor) { 135, 60, 190, 255 } // Violet
#define MY_DARKPURPLE \
    (MiColor) { 112, 31, 126, 255 } // Dark Purple
#define MY_BEIGE \
    (MiColor) { 211, 176, 131, 255 } // Beige
#define MY_BROWN \
    (MiColor) { 127, 106, 79, 255 } // Brown
#define MY_DARKBROWN \
    (MiColor) { 76, 63, 47, 255 } // Dark Brown
#define MY_WHITE \
    (MiColor) { 255, 255, 255, 255 } // White
#define MY_BLACK \
    (MiColor) { 0, 0, 0, 255 } // Black
#define MY_BLANK \
    (MiColor) { 0, 0, 0, 0 } // Blank (Transparent)
#define MY_MAGENTA \
    (MiColor) { 255, 0, 255, 255 } // Magenta
#define MY_RAYWHITE \
    (MiColor) { 245, 245, 245, 255 } // My own White (raylib logo)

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
    InitWindow(width_, height_, nombre_.c_str());
    if (!IsWindowReady())
    {
        throw std::runtime_error("No se pudo iniciar el motor Raylib");
    }
}

/*
    Destructor.
    INPUTS  -> NO
    OUTPUTS -> TAMPOCO
    */
ElMotorRaylib::~ElMotorRaylib()
{
    UnloadTexture(tres);
    UnloadTexture(dos);
    UnloadTexture(uno);
    UnloadTexture(logoTexture);
    UnloadTexture(logoJuegoTexture);
    UnloadTexture(fondoJuegoTexture);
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
    UnloadTexture(tres);
    UnloadTexture(dos);
    UnloadTexture(uno);
    UnloadTexture(logoTexture);
    UnloadTexture(logoJuegoTexture);
    UnloadTexture(fondoJuegoTexture);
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
void ElMotorRaylib::dibujaEntidad(EntityManager &em, Entity const &e, const std::vector<std::vector<int>> &mapMatrix)
{
    if (primeraVez == true)
    {
        preExplosionMatrix = mapMatrix;
        primeraVez = false;
    }
    std::vector<int> posiciones;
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
            MiColor colorPersonalizado(0, 82, 172, 255);
            MiVector3 centro = {fisica.x, fisica.y, fisica.z};
            DibujarCubo(centro, size, size, size, MY_RED);
            DibujarAlambresCubo(centro, size, size, size, MY_YELLOW);
            // Dibujar cruz de explosión
            for (int i = 1; i <= bomb.expRange; ++i)
            {
                // Explosión hacia la derecha
                if (fisica.tileX + i < preExplosionMatrix[0].size())
                { // Asegurarse de que no se sale fuera del mapa
                    if (preExplosionMatrix[fisica.tileZ][fisica.tileX + i] == 1 ||
                        preExplosionMatrix[fisica.tileZ][fisica.tileX + i] == 2 ||
                        preExplosionMatrix[fisica.tileZ][fisica.tileX + i] >= 100)
                    {
                        // Obstáculo encontrado
                        if (preExplosionMatrix[fisica.tileZ][fisica.tileX + i] != 1)
                        {
                            posiciones.push_back(fisica.tileZ);
                            posiciones.push_back(fisica.tileX + i);
                            MiVector3 posDerecha = {fisica.x + i * 2.0f, fisica.y, fisica.z};
                            DibujarCubo(posDerecha, 2.0f, 2.0f, 2.0f, MY_GREEN);
                            DibujarAlambresCubo(posDerecha, 2.0f, 2.0f, 2.0f, MY_YELLOW);
                        }
                        break; // Salir del bucle si no se puede continuar
                    }
                    else
                    {
                        // Dibuja la explosión
                        MiVector3 posDerecha = {fisica.x + i * 2.0f, fisica.y, fisica.z};
                        DibujarCubo(posDerecha, 2.0f, 2.0f, 2.0f, MY_RED);
                        DibujarAlambresCubo(posDerecha, 2.0f, 2.0f, 2.0f, MY_YELLOW);
                    }
                }
            }

            for (int i = 1; i <= bomb.expRange; ++i)
            {
                // Explosión hacia la izquierda
                if (fisica.tileX - i >= 0)
                { // Asegurarse de que no se sale fuera del mapa
                    if (preExplosionMatrix[fisica.tileZ][fisica.tileX - i] == 1 ||
                        preExplosionMatrix[fisica.tileZ][fisica.tileX - i] == 2 ||
                        preExplosionMatrix[fisica.tileZ][fisica.tileX - i] >= 100)
                    {
                        // Obstáculo encontrado
                        if (preExplosionMatrix[fisica.tileZ][fisica.tileX - i] != 1)
                        {
                            posiciones.push_back(fisica.tileZ);
                            posiciones.push_back(fisica.tileX - i);
                            MiVector3 posIzquierda = {fisica.x - i * 2.0f, fisica.y, fisica.z};
                            DibujarCubo(posIzquierda, 2.0f, 2.0f, 2.0f, MY_GREEN);
                            DibujarAlambresCubo(posIzquierda, 2.0f, 2.0f, 2.0f, MY_YELLOW);
                        }
                        break; // Salir del bucle si no se puede continuar
                    }
                    else
                    {
                        // Dibuja la explosión
                        MiVector3 posIzquierda = {fisica.x - i * 2.0f, fisica.y, fisica.z};
                        DibujarCubo(posIzquierda, 2.0f, 2.0f, 2.0f, MY_RED);
                        DibujarAlambresCubo(posIzquierda, 2.0f, 2.0f, 2.0f, MY_YELLOW);
                    }
                }
            }

            for (int i = 1; i <= bomb.expRange; ++i)
            {
                // Explosión hacia arriba
                if (fisica.tileZ - i >= 0)
                { // Asegurarse de que no se sale fuera del mapa
                    if (preExplosionMatrix[fisica.tileZ - i][fisica.tileX] == 1 ||
                        preExplosionMatrix[fisica.tileZ - i][fisica.tileX] == 2 ||
                        preExplosionMatrix[fisica.tileZ - i][fisica.tileX] >= 100)
                    {
                        // Obstáculo encontrado
                        if (preExplosionMatrix[fisica.tileZ - i][fisica.tileX] != 1)
                        {
                            posiciones.push_back(fisica.tileZ - i);
                            posiciones.push_back(fisica.tileX);
                            MiVector3 posArriba = {fisica.x, fisica.y, fisica.z - i * 2.0f};
                            DibujarCubo(posArriba, 2.0f, 2.0f, 2.0f, MY_GREEN);
                            DibujarAlambresCubo(posArriba, 2.0f, 2.0f, 2.0f, MY_YELLOW);
                        }
                        break; // Salir del bucle si no se puede continuar
                    }
                    else
                    {
                        // Dibuja la explosión
                        MiVector3 posArriba = {fisica.x, fisica.y, fisica.z - i * 2.0f};
                        DibujarCubo(posArriba, 2.0f, 2.0f, 2.0f, MY_RED);
                        DibujarAlambresCubo(posArriba, 2.0f, 2.0f, 2.0f, MY_YELLOW);
                    }
                }
            }

            for (int i = 1; i <= bomb.expRange; ++i)
            {
                // Explosión hacia abajo
                if (fisica.tileZ + i < mapMatrix.size())
                { // Asegurarse de que no se sale fuera del mapa
                    if (preExplosionMatrix[fisica.tileZ + i][fisica.tileX] == 1 ||
                        preExplosionMatrix[fisica.tileZ + i][fisica.tileX] == 2 ||
                        preExplosionMatrix[fisica.tileZ + i][fisica.tileX] >= 100)
                    {
                        // Obstáculo encontrado
                        if (preExplosionMatrix[fisica.tileZ + i][fisica.tileX] != 1)
                        {
                            posiciones.push_back(fisica.tileZ + i);
                            posiciones.push_back(fisica.tileX);
                            MiVector3 posAbajo = {fisica.x, fisica.y, fisica.z + i * 2.0f};
                            DibujarCubo(posAbajo, 2.0f, 2.0f, 2.0f, MY_GREEN);
                            DibujarAlambresCubo(posAbajo, 2.0f, 2.0f, 2.0f, MY_YELLOW);
                        }
                        break; // Salir del bucle si no se puede continuar
                    }
                    else
                    {
                        // Dibuja la explosión
                        MiVector3 posAbajo = {fisica.x, fisica.y, fisica.z + i * 2.0f};
                        DibujarCubo(posAbajo, 2.0f, 2.0f, 2.0f, MY_RED);
                        DibujarAlambresCubo(posAbajo, 2.0f, 2.0f, 2.0f, MY_YELLOW);
                    }
                }
            }

            // Incrementar el tiempo transcurrido de la bomba
            bomb.elapsedTime += GetFrameTime(); // GetFrameTime() retorna el tiempo entre frames en segundos

            // Verificar si ha pasado el tiempo de explosión
            if (bomb.elapsedTime >= bomb.explosionDuration){
                for (size_t i = 0; i < posiciones.size(); i += 2)
                {
                    int x = posiciones[i];     // Coordenada x
                    int y = posiciones[i + 1]; // Coordenada y

                    // Verificar que las coordenadas estén dentro de los límites de la matriz
                    if (x >= 0 && x <= preExplosionMatrix[0].size() && y >= 0 && y <= preExplosionMatrix.size())
                    {
                        preExplosionMatrix[x][y] = 0; // Asignar el valor 0 en la posición indicada
                    }
                }
            }
            else
            {
                bomb.ContadorSegundos += 1;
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

/*
    Render del juego [GAME]. Los apartados de arriba solo sirven para dibujar cosas concretas. Una vez actualizados los parametros se pinta
    todo a la vez. Los render son las unicas llamadas al motorGrafico que pueden hacer el resto de archivos. Actualiza el dibujado de TODO.
    INPUTS  -> Seguro que necesita alguno, por ahora no sabes
    OUPUTS  -> NO
    */
void ElMotorRaylib::gameRender(EntityManager &em, int seleccionActual, float r, const std::vector<std::vector<int>> &mapMatrix, int contadorCuadrosSegundosIniciales)
{
    ActivaPintadoDebbuger();
    EmpezarModo3D();
    dibujaMapa(mapMatrix);
    em.forEach(EntityType::PLAYER, [this, &em, &mapMatrix](const Entity &e)
               {
                   auto &fisica = em.fisicas.get(e.fisica_key);
                   this->dibujaEntidad(em, e, mapMatrix); });

    // Renderizar bombas
    em.forEach(EntityType::BOMBA, [this, &em, &mapMatrix](const Entity &e)
               { this->dibujaEntidad(em, e, mapMatrix); });

    // Renderizar bloques destruibles
    em.forEach(EntityType::DESTRUIBLE, [this, &em, &mapMatrix](const Entity &e)
               { this->dibujaEntidad(em, e, mapMatrix); });

    em.forEach(EntityType::NPC, [this, &em, &mapMatrix](const Entity &e)
               { this->dibujaEntidad(em, e, mapMatrix); });

    em.forEach(EntityType::POWERUP, [this, &em, &mapMatrix](const Entity &e)
               { this->dibujaEntidad(em, e, mapMatrix); });

    AcabarModo3D();

    // manejarTiempoJuego();

    dibujaHud(r);
    dibujaBarraMoveOrDie(em);
    dibujaDebugInfo(em, mapMatrix);
    // dibujaMenuPowerUps(seleccionActual);
    dibujaTiempoInicial(contadorCuadrosSegundosIniciales);

    DrawFPS(10, 10);
}

/*
    Configura la variable camera_ del motor. Se utiliza en el init.
    */
void ElMotorRaylib::configurarCamara()
{
    camera_.position = (Vector3){12.0f, 50.0f, 25.0f}; // Posición de la cámara
    camera_.target = (Vector3){12.0f, 0.0f, 11.0f};    // El objetivo de la cámara
    camera_.up = (Vector3){0.0f, 1.0f, 0.0f};          // Dirección hacia arriba
    camera_.fovy = 45.0f;                              // Campo de visión
    camera_.projection = CAMERA_PERSPECTIVE;           // Proyección en perspectiva
}

/*
    Init del motorGrafico. Establece la tasa de FPS y configura la camara.
    */
void ElMotorRaylib::iniciarMotor()
{
    logoTexture = LoadTexture("assets/almondLogo.png");
    logoJuegoTexture = LoadTexture("assets/logoJuego.png");
    fondoJuegoTexture = LoadTexture("assets/fondomenu.png");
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
    MiColor miColorLogo(217, 181, 137, 255);
    Color colorLogo = {miColorLogo.r, miColorLogo.g, miColorLogo.b, miColorLogo.a}; // Color personalizado con opacidad completa

    float fondoX = 0;
    float fondoY = 0; // Posicionar en el primer cuarto de la pantalla
        // DibujarTextos("3", GetAnchuraPantalla() / 2, GetAlturaPantalla() / 2, 50, RED);
        DrawTexturePro(
            fondoJuegoTexture,
            {0, 0, (float)fondoJuegoTexture.width, (float)fondoJuegoTexture.height},
            {fondoX, fondoY, (float)fondoJuegoTexture.width, (float)fondoJuegoTexture.height},
            {0, 0},
            0.0f,
            colorLogo);

    float logoX = (float)(GetScreenWidth() - logoJuegoTexture.width) / 2.0f + 20;
    float logoY = (float)(GetScreenHeight() / 4) - (logoJuegoTexture.height / 2.0f) + 30; // Posicionar en el primer cuarto de la pantalla
        // DibujarTextos("3", GetAnchuraPantalla() / 2, GetAlturaPantalla() / 2, 50, RED);
        DrawTexturePro(
            logoJuegoTexture,
            {0, 0, (float)logoJuegoTexture.width, (float)logoJuegoTexture.height},
            {logoX, logoY, (float)logoJuegoTexture.width, (float)logoJuegoTexture.height},
            {0, 0},
            0.0f,
            colorLogo);

    // Fondo del menú
    MiColor colorPersonalizado(217, 181, 137, 255);
    Color customColor = {colorPersonalizado.r, colorPersonalizado.g, colorPersonalizado.b, colorPersonalizado.a}; // Color personalizado con opacidad completa
    ClearBackground(customColor);                                                                                 // Fondo azul oscuro

    // Título del menú
    const char *titulo = "BOMMBAMIA!";
    int tituloSize = 40;
    int tituloX = (width_ / 2) - (MeasureText(titulo, tituloSize) / 2) + 20;
    int tituloY = logoY + logoJuegoTexture.height - 60;
    MiColor colorPersonalizado2(44, 21, 22, 255);
    DibujarTextos(titulo, tituloX, tituloY, tituloSize, colorPersonalizado2);

    // Opciones del menú
    const char *opcionJugar = "1. JUGAR";
    const char *opcionAjustes = "2. AJUSTES";
    const char *opcionSalir = "3. SALIR";

    int opcionSize = 50;
    int espacioOpciones = 70;

    // Coordenadas para las opciones
    int opcionJugarX = (width_ / 2) - (MeasureText(opcionJugar, opcionSize) / 2) - 35;
    int opcionAjustesX = opcionJugarX;
    int opcionSalirX = opcionJugarX;

    int opcionJugarY = tituloY + 60;
    int opcionAjustesY = opcionJugarY + espacioOpciones;
    int opcionSalirY = opcionAjustesY + espacioOpciones;

    // Dibujar las opciones
    MiColor colorPersonalizado3(166, 121, 81, 255);

    // Dibujar las opciones
    if (OpcionSeleccionada == 0)
    {
        DibujarTextos("1. JUGAR", opcionJugarX, opcionJugarY, opcionSize + 10, colorPersonalizado2);
    }
    else
    {
        DibujarTextos("1. JUGAR", opcionJugarX, opcionJugarY, opcionSize, colorPersonalizado3);
    }

    if (OpcionSeleccionada == 1)
    {
        DibujarTextos("3. SALIR", opcionSalirX, opcionSalirY, opcionSize + 10, colorPersonalizado2);
    }
    else
    {
        DibujarTextos("3. SALIR", opcionSalirX, opcionSalirY, opcionSize, colorPersonalizado3);
    }

    if (OpcionSeleccionada == 2)
    {
        DibujarTextos("2. AJUSTES", opcionAjustesX, opcionAjustesY, opcionSize + 10, colorPersonalizado2);
    }
    else
    {
        DibujarTextos("2. AJUSTES", opcionAjustesX, opcionAjustesY, opcionSize, colorPersonalizado3);
    }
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

void ElMotorRaylib::dibujaDebugInfo(EntityManager &em, const std::vector<std::vector<int>> &mapMatrix)
{
    if (!pintaDebugger)
        return;

    // =============================
    // Configuraciones de Diseño
    // =============================
    int screenWidth = GetAnchuraPantalla();
    int screenHeight = GetAlturaPantalla();

    // --------------------------------------------------------
    // Panel principal (para la info general y entidades)
    // --------------------------------------------------------
    int debugPanelWidth = 450;                               // Aumentado para más espacio
    int debugPanelPosX = screenWidth - debugPanelWidth - 20; // Dejar un margen a la derecha
    int debugPanelPosY = 20;
    int debugPanelPadding = 15; // Márgenes internos más grandes

    // Colores semitransparentes para los paneles
    Color panelColor = Fade(WHITE, 0.25f);
    Color subPanelColor = Fade(LIGHTGRAY, 0.25f);

    // Fuentes y espaciados
    int titleFontSize = 26;     // Más grande
    int infoFontSize = 22;      // Más grande
    int lineSpacing = 30;       // Mayor separación vertical
    int subPanelSpacing = 15;   // Separación vertical entre subpaneles
    int entityExtraSpacing = 8; // Espacio entre entidades

    // =============================
    // Calcular altura dinámica
    // =============================
    auto entities = em.getEntities();

    // Contar entidades relevantes
    int entitiesCount = 0;
    for (const auto &entity : entities)
    {
        if (entity.type == EntityType::PLAYER ||
            entity.type == EntityType::BOMBA ||
            entity.type == EntityType::NPC)
        {
            entitiesCount++;
        }
    }

    // Estimar altura necesaria según el número de líneas que imprimimos por entidad
    // Asumimos ~4 líneas por entidad y ~30 píxeles de espacio por línea, más extras.
    int estimatedEntitiesHeight = entitiesCount * (4 * lineSpacing + entityExtraSpacing);
    // Espacio mínimo para título, etc.
    int basePanelHeight = 100;
    // Suma total
    int totalDebugPanelHeight = basePanelHeight + estimatedEntitiesHeight;

    // Dibujar contenedor principal del Debug (panel ancho)
    DrawRectangle(
        debugPanelPosX,
        debugPanelPosY,
        debugPanelWidth,
        totalDebugPanelHeight,
        panelColor);

    // =============================
    // Título Principal
    // =============================
    int offsetY = debugPanelPosY + debugPanelPadding;
    int offsetX = debugPanelPosX + debugPanelPadding;

    DibujarTextos("=== Debug Info ===", offsetX, offsetY, titleFontSize, MY_DARKBLUE);
    offsetY += lineSpacing;

    // =============================
    // Sección: Información de Entidades
    // =============================
    // Subpanel para entidades
    int subPanelStartY = offsetY;
    int subPanelHeight = totalDebugPanelHeight - (offsetY - debugPanelPosY) - debugPanelPadding;
    if (subPanelHeight < 50)
        subPanelHeight = 50; // altura mínima

    DrawRectangle(
        offsetX,
        subPanelStartY,
        debugPanelWidth - debugPanelPadding * 2,
        subPanelHeight,
        subPanelColor);

    // Título de la sección
    DibujarTextos("=== Entidades ===", offsetX + 5, offsetY + 5, infoFontSize, MY_DARKBLUE);
    offsetY += (lineSpacing + 5);

    // Mostrar entidades
    for (const auto &entity : entities)
    {
        if (entity.type != EntityType::PLAYER &&
            entity.type != EntityType::BOMBA &&
            entity.type != EntityType::NPC)
        {
            continue;
        }

        // Obtener componentes
        auto &fisica = em.fisicas.get(entity.fisica_key);
        auto &bomb = em.bombs.get(entity.bomb_key);

        // Determinar color y tipo
        std::string entityType;
        MiColor textColor = MY_GRAY;
        switch (entity.type)
        {
        case EntityType::PLAYER:
            entityType = "Player";
            textColor = MY_BLACK;
            break;
        case EntityType::NPC:
            entityType = "NPC";
            textColor = MY_DARKBLUE;
            break;
        case EntityType::BOMBA:
            entityType = "Bomba";
            textColor = MY_RED;
            break;
        default:
            entityType = "Unknown";
            break;
        }

        // Info básica de la entidad
        char info[256];
        snprintf(info, sizeof(info), "ID: %d | Tipo: %s", entity.id, entityType.c_str());
        DibujarTextos(info, offsetX + 10, offsetY, infoFontSize, textColor);
        offsetY += lineSpacing;

        // Posición en matriz
        snprintf(info, sizeof(info), "Pos: (%d, %d)", fisica.tileZ, fisica.tileX);
        DibujarTextos(info, offsetX + 35, offsetY, infoFontSize, textColor);
        offsetY += lineSpacing;

        // Vida y bombas
        snprintf(info, sizeof(info), "Vida: %.1f | Bombas: %d/%d", fisica.vida, bomb.bombsPlaced, bomb.maxBombs);
        DibujarTextos(info, offsetX + 35, offsetY, infoFontSize, textColor);
        offsetY += lineSpacing;

        // Info específica
        if (entity.type == EntityType::PLAYER)
        {
            snprintf(info, sizeof(info), "Rango expl.: %d", bomb.expRange);
            DibujarTextos(info, offsetX + 35, offsetY, infoFontSize, MY_DARKBROWN);
            offsetY += lineSpacing;
        }
        else if (entity.type == EntityType::BOMBA)
        {
            snprintf(info, sizeof(info), "Exploding: %s | Lifetime: %.2f",
                     bomb.isExploding ? "Yes" : "No",
                     bomb.lifetime);
            DibujarTextos(info, offsetX + 35, offsetY, infoFontSize, MY_YELLOW);
            offsetY += lineSpacing;
        }

        offsetY += entityExtraSpacing; // Espacio adicional entre entidades
    }

    // =============================
    // Configuraciones de Diseño
    // =============================

    // --------------------------------------------------------
    // Panel para la Matriz del Mapa
    // --------------------------------------------------------
    int matrixPanelWidth = 600;                                  // Ancho del panel
    int matrixPanelHeight = 500;                                 // Alto del panel
    int matrixPanelPosX = 20;                                    // Margen izquierdo
    int matrixPanelPosY = screenHeight - matrixPanelHeight - 20; // Margen inferior

    // Dibujar fondo negro para el panel de la matriz
    DrawRectangle(matrixPanelPosX, matrixPanelPosY, matrixPanelWidth, matrixPanelHeight, panelColor);

    // Título de la Matriz
    int matrixTitleFontSize = 24;
    int matrixTitlePosX = matrixPanelPosX + 170;
    int matrixTitlePosY = matrixPanelPosY + 10;
    DibujarTextos("=== Matriz del Mapa ===", matrixTitlePosX, matrixTitlePosY, matrixTitleFontSize, MY_BLACK);

    // Configuración del texto en la matriz
    int cellFontSize = 20;                                          // Tamaño de letra de cada celda
    int cellPadding = 10;                                           // Espacio entre las filas y columnas
    int cellWidth = 30;                                             // Ancho fijo para cada celda (ajustado al formato "[###]")
    int matrixOffsetX = matrixPanelPosX + 10;                       // Comienzo del contenido dentro del panel
    int matrixOffsetY = matrixTitlePosY + matrixTitleFontSize + 20; // Debajo del título

    // Comenzar a dibujar filas de la matriz
    for (int i = 0; i < (int)mapMatrix.size(); ++i)
    {
        for (int j = 0; j < (int)mapMatrix[i].size(); ++j)
        {
            // Formatear el número en el estilo "[numero]"
            char cellContent[10];
            snprintf(cellContent, sizeof(cellContent), "[%d]", mapMatrix[i][j]);

            // Calcular la posición X, Y para cada celda
            int cellPosX = matrixOffsetX + j * (cellWidth + cellPadding);
            int cellPosY = matrixOffsetY + i * (cellFontSize + cellPadding);

            // Dibujar el texto de la celda
            DibujarTextos(cellContent, cellPosX, cellPosY, cellFontSize, MY_GREEN);
        }
    }
}

void ElMotorRaylib::dibujaMenuPowerUps(int seleccionActual)
{
    if (pintaDebugger == true)
    {
        int posX = 20;                        // Posición X del menú
        int posY = GetAlturaPantalla() - 400; // Posición Y del menú (parte inferior)
        int ancho = 200;                      // Ancho del menú
        int altoElemento = 40;                // Altura de cada elemento
        int espaciado = 10;                   // Espaciado entre elementos
        int fontSize = 20;                    // Tamaño de la fuente

        // Lista de nombres de power-ups
        std::vector<std::string> powerUps = {
            "Bomb Up",
            "Bomb Down",
            "Exp Range Up",
            "Exp Range Down",
            "Exp Range Max",
            "Speed Up",
            "Speed Down"};

        // Dibujar el fondo del menú
        DibujarRectangulo(posX - 10, posY - 10, ancho + 20, (altoElemento + espaciado) * powerUps.size() + 20, MY_LIGHTGRAY);

        // Dibujar cada opción del menú
        for (int i = 0; i < powerUps.size(); i++)
        {
            MiColor color = (i == seleccionActual) ? MY_YELLOW : MY_DARKGRAY; // Resaltar la opción seleccionada
            DibujarRectangulo(posX, posY + i * (altoElemento + espaciado), ancho, altoElemento, color);
            DibujarTextos(powerUps[i].c_str(), posX + 10, posY + i * (altoElemento + espaciado) + 10, fontSize, MY_BLACK);
        }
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
    MiColor colorPersonalizado(217, 181, 137, 255);
    Color customColor = {colorPersonalizado.r, colorPersonalizado.g, colorPersonalizado.b, colorPersonalizado.a}; // Color personalizado con opacidad completa
    ClearBackground(customColor);                                                                                 // Fondo blanco
    float x = (float)(GetScreenWidth() - logoTexture.width) / 2.0f;
    float y = (float)(GetScreenHeight() - logoTexture.height) / 2.0f;
    DrawTexturePro(
        logoTexture,
        {0, 0, (float)logoTexture.width, (float)logoTexture.height},
        {x, y, (float)logoTexture.width, (float)logoTexture.height},
        {0, 0},
        0.0f,
        Fade(customColor, alpha));
}

void ElMotorRaylib::dibujaTiempoInicial(int tiempo)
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
        }
        else
        {
            pintaDebugger = true;
        }
    }
}

void ElMotorRaylib::ReiniciaMAtrizDibujado()
{
    primeraVez = true;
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
    int sliderWidth = 400; // Ancho del slider
    int sliderHeight = 40; // Altura del slider
    int sliderX = tituloX - 100; // Posición X del slider
    int sliderY = tituloY + 300; // Posición Y del slider
    int handleRadius = 20; // Radio del círculo (control deslizante)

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