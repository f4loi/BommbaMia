#include "motorGrafico.h"
#include "../ECS/entity.h"
#include "../AlmondGE/EntityManager.h"
#include <vector>
#include <string>
#include <iostream>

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
    ClearBackground(RAYWHITE);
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
void ElMotorRaylib::dibujaEntidad(EntityManager &em, Entity const &e)
{
    auto &fisica = em.fisicas.get(e.fisica_key);
    auto &bomb = em.bombs.get(e.bomb_key);
    auto &render = em.renders.get(e.render_key);

    if (e.type == EntityType::PLAYER)
    {
        DibujarCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, render.color);
        DibujarAlambresCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, DARKBLUE);
    }
    else if (e.type == EntityType::BOMBA)
    {
        if (!bomb.isExploding)
        {
            DibujarEsfera({fisica.x, fisica.y, fisica.z}, render.size, render.color);
        }
        else
        {
            Vector3 centro = {fisica.x, fisica.y, fisica.z};
            DibujarCubo(centro, 2.0f, 2.0f, 2.0f, RED);
            DibujarAlambresCubo(centro, 2.0f, 2.0f, 2.0f, YELLOW);
            // Dibujar cruz de explosión
            for (int i = 1; i <= bomb.expRange; ++i)
            {
                Vector3 posDerecha = {fisica.x + i * 2.0f, fisica.y, fisica.z};
                DibujarCubo(posDerecha, 2.0f, 2.0f, 2.0f, RED);
                DibujarAlambresCubo(posDerecha, 2.0f, 2.0f, 2.0f, YELLOW);

                // Izquierda
                Vector3 posIzquierda = {fisica.x - i * 2.0f, fisica.y, fisica.z};
                DibujarCubo(posIzquierda, 2.0f, 2.0f, 2.0f, RED);
                DibujarAlambresCubo(posIzquierda, 2.0f, 2.0f, 2.0f, YELLOW);

                // Arriba
                Vector3 posArriba = {fisica.x, fisica.y, fisica.z - i * 2.0f};
                DibujarCubo(posArriba, 2.0f, 2.0f, 2.0f, RED);
                DibujarAlambresCubo(posArriba, 2.0f, 2.0f, 2.0f, YELLOW);

                // Abajo
                Vector3 posAbajo = {fisica.x, fisica.y, fisica.z + i * 2.0f};
                DibujarCubo(posAbajo, 2.0f, 2.0f, 2.0f, RED);
                DibujarAlambresCubo(posAbajo, 2.0f, 2.0f, 2.0f, YELLOW);
            }
        }
    }
    else if (e.type == EntityType::DESTRUIBLE)
    {
        DibujarCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, render.color);
        DibujarAlambresCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, BLACK);
    }
    else if (e.type == EntityType::NPC)
    {
        auto &npc = em.fisicas.get(e.fisica_key);
        if(npc.vida!=0){
            DibujarCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, render.color);
            DibujarAlambresCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, RED);
        }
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

constexpr Vector3 SUELO_CENTER{12.0f, -0.05f, 10.0f};
constexpr Vector2 SUELO_SIZE{35.0f, 35.0f};

void ElMotorRaylib::dibujaMapa()
{
    DibujarPlanos(SUELO_CENTER, SUELO_SIZE, DARKGRAY); // Suelo

    // Parámetros de la cuadrícula
    float tileSize = 2.0f; // Tamaño de cada tile
    int gridWidth = 13;    // Número de tiles en la anchura
    int gridHeight = 11;   // Número de tiles en la altura
    // Dibuja la cuadrícula sobre el mapa
    dibujarCuadricula(tileSize, gridWidth, gridHeight);

    Vector3 aux{2.0f, 2.0f, 2.0f};

    Vector3 pos_derecha{26.0f, 0.0f, -4.0f};
    Vector3 pos_izquierda{-2.0f, 0.0f, -4.0f};
    Vector3 pos_arriba{0.0f, 0.0f, -2.0f};
    Vector3 pos_abajo{0.0f, 0.0f, 22.0f};

    std::vector<Vector3> position = {pos_derecha, pos_arriba, pos_izquierda, pos_abajo};

    int TOTAL_SIZE = 7;
    int queFila = 0;
    int altura_size = 15;  // 18
    int anchura_size = 13; // 16

    for (int i = 0; queFila < 4; i++)
    {
        for (int j = 0; j < altura_size; j++)
        {
            DibujarCubo(position[queFila], 2.0f, 2.0f, 2.0f, BLACK);
            DibujarAlambresCubo(position[queFila], 2.0f, 2.0f, 2.0f, YELLOW);

            position[queFila].z += aux.z;
        }
        queFila++;
        for (int j = 0; j < anchura_size; j++)
        {
            DibujarCubo(position[queFila], 2.0f, 2.0f, 2.0f, BLACK);
            DibujarAlambresCubo(position[queFila], 2.0f, 2.0f, 2.0f, YELLOW);

            position[queFila].x += aux.x;
        }
        queFila++;
    }
    dibujaBloquesNoDestruibles();
}

/*
    Dibuja LOS BLOQUES NO DESTRUIBLES DEL MAPA, los de los bordes no
    INPUTS  -> NO
    OUTPUTS -> NO
    */
void ElMotorRaylib::dibujaBloquesNoDestruibles()
{
    int ancho = 6;
    int alto = 5;
    Vector3 InicioBloquesNo{2.0f, 0.0f, 2.0f};
    for (int i = 0; i < alto; i++)
    {
        for (int j = 0; j < ancho; j++)
        {
            DibujarCubo({InicioBloquesNo.x + (4.0f * j), InicioBloquesNo.y, InicioBloquesNo.z}, 2.0f, 2.0f, 2.0f, GRAY);
            DibujarAlambresCubo({InicioBloquesNo.x + (4.0f * j), InicioBloquesNo.y, InicioBloquesNo.z}, 2.0f, 2.0f, 2.0f, BLACK);
        }
        InicioBloquesNo.z = InicioBloquesNo.z + 4.0f;
    }
}

/*
    Algoritmo que dibuja todos los bloques destruibles
    INPUTS  -> el EntityManager para poder crear las entidades
    OUTPUTS -> NO
    */
void ElMotorRaylib::dibujaBloquesDestruibles(EntityManager &em)
{
    Vector3 InicioBloques{4.0f, 0.0f, 0.0f};
    int alto = 11;
    int ancho = 9;
    for (int i = 0; i < alto; i++)
    {
        for (int j = 0; j < ancho; j++)
        {
            Entity &bloque = em.createEntity(EntityType::DESTRUIBLE);

            // Dibuja de seguido o saltandose uno si el bloque es par
            float bloqueX;
            if (i % 2 == 0)
            {
                bloqueX = InicioBloques.x + (2.0f * j);
            }
            else
            {
                bloqueX = InicioBloques.x + (2.0f * j);
                j++;
            }
            float bloqueY = InicioBloques.y;
            float bloqueZ = InicioBloques.z;

            fisicaComponent fisicaBloque{bloqueX, bloqueY, bloqueZ}; // Ajustar posición Y si necesario
            renderComponent renderBloque{2.0f, BROWN};
            powerUpComponent powerBloque{};
            soundComponent soundBloque{};


            em.createEntityComponents(bloque, fisicaBloque, renderBloque, powerBloque, soundBloque);
        }
        InicioBloques.z = InicioBloques.z + 2.0f;
    }

    /*CODIGO PARA PINTAR LOS BLOQUES QUE FALTAN PERO FALTA AUMENTAR LAS ENTIDADES

        //bloques faltantes lado izquierdo
         Vector3 InicioBloques2{-12.0f, 0.0f, -6.0f};
         alto = 7;
         ancho = 2;
        for(int i = 0; i < alto; i ++){
            for(int j = 0; j < ancho; j ++){
            Entity &bloque = em.createEntity(EntityType::DESTRUIBLE);

            // Dibuja de seguido o saltandose uno si el bloque es par
            float bloqueX;
            if(i % 2 == 0){
            bloqueX = InicioBloques2.x + (2.0f * j);
            }else{
            bloqueX = InicioBloques2.x + (2.0f * j);
            j++;
            }
            float bloqueY = InicioBloques2.y;
            float bloqueZ = InicioBloques2.z;

            fisicaComponent fisicaBloque{bloqueX, bloqueY, bloqueZ}; // Ajustar posición Y si necesario
            renderComponent renderBloque{2.0f, BROWN};

            em.createEntityComponents(bloque, fisicaBloque, renderBloque);
        }
        InicioBloques2.z = InicioBloques2.z + 2.0f;
        }
        //bloques faltantes lado derecho
        Vector3 InicioBloques3{12.0f, 0.0f, -6.0f};
         alto = 7;
         ancho = 2;
        for(int i = 0; i < alto; i ++){
            for(int j = 0; j < ancho; j ++){
            Entity &bloque = em.createEntity(EntityType::DESTRUIBLE);

            // Dibuja de seguido o saltandose uno si el bloque es par
            float bloqueX;
            if(i % 2 == 0){
            bloqueX = InicioBloques3.x + (-2.0f * j);
            }else{
            bloqueX = InicioBloques3.x + (-2.0f * j);
            j++;
            }
            float bloqueY = InicioBloques3.y;
            float bloqueZ = InicioBloques3.z;

            fisicaComponent fisicaBloque{bloqueX, bloqueY, bloqueZ}; // Ajustar posición Y si necesario
            renderComponent renderBloque{2.0f, BROWN};

            em.createEntityComponents(bloque, fisicaBloque, renderBloque);
        }
        InicioBloques3.z = InicioBloques3.z + 2.0f;
        }

        */
}

/*
    Dibuja el hud. Un trapezoide abajo a la izquierda y un contador de 10 a 0 en la parte superior
    INPUTS  -> PARAMETROS -> Contador de tiempo, Powerups a mostrar en el hud (FUEGOS, BOMBAS, BOTAS)...
    OUTPUTS -> NO
    */

void ElMotorRaylib::dibujaHud(float r)
{

    Vector2 arriba_izquierda = {20, 320};
    Vector2 arriba_derecha = {110, 320};
    Vector2 abajo_izquierda = {70, 420};
    Vector2 abajo_derecha = {160, 420};

    DibujarTriangulos(arriba_derecha, abajo_izquierda, abajo_derecha, BLUE);
    DibujarTriangulos(arriba_derecha, arriba_izquierda, abajo_izquierda, BLUE);

    DibujarTextos("H", 60, 325, 35, YELLOW);
    DibujarTextos("U", 80, 355, 35, YELLOW);
    DibujarTextos("D", 100, 385, 35, YELLOW);

    PintaTiempoJuego(r);
}

/*
    Render del juego [GAME]. Los apartados de arriba solo sirven para dibujar cosas concretas. Una vez actualizados los parametros se pinta
    todo a la vez. Los render son las unicas llamadas al motorGrafico que pueden hacer el resto de archivos. Actualiza el dibujado de TODO.
    INPUTS  -> Seguro que necesita alguno, por ahora no sabes
    OUPUTS  -> NO
    */
void ElMotorRaylib::gameRender(EntityManager &em, int seleccionActual, float r)
{
    EmpezarModo3D();
    dibujaMapa();
    em.forEach(EntityType::PLAYER, [this, &em](const Entity &e)
               {
                   auto &fisica = em.fisicas.get(e.fisica_key);
                   this->dibujaEntidad(em, e); });

    // Renderizar bombas
    em.forEach(EntityType::BOMBA, [this, &em](const Entity &e)
               { this->dibujaEntidad(em, e); });

    // Renderizar bloques destruibles
    em.forEach(EntityType::DESTRUIBLE, [this, &em](const Entity &e)
               { this->dibujaEntidad(em, e); });

    em.forEach(EntityType::NPC, [this, &em](const Entity &e)
               { this->dibujaEntidad(em, e); });

    AcabarModo3D();

    //manejarTiempoJuego();

    dibujaHud(r);
    dibujaDebugInfo(em);
    dibujaMenuPowerUps(seleccionActual);

    DrawFPS(10, 10);
}

/*
    Configura la variable camera_ del motor. Se utiliza en el init.
    */
void ElMotorRaylib::configurarCamara()
{
    camera_.position = (Vector3){10.0f, 50.0f, 23.0f}; // Posición de la cámara
    camera_.target = (Vector3){10.0f, 0.0f, 9.0f};     // El objetivo de la cámara
    camera_.up = (Vector3){0.0f, 1.0f, 0.0f};         // Dirección hacia arriba
    camera_.fovy = 45.0f;                             // Campo de visión
    camera_.projection = CAMERA_PERSPECTIVE;          // Proyección en perspectiva
}

/*
    Init del motorGrafico. Establece la tasa de FPS y configura la camara.
    */
void ElMotorRaylib::iniciarMotor()
{
    SetTargetFPS(60); // seria crear otra en nuestro motor
    configurarCamara();
}

/*
    Render del menu [MENU]. Los apartados de arriba solo sirven para dibujar cosas concretas. Una vez actualizados los parametros se pinta
    todo a la vez. Los render son las unicas llamadas al motorGrafico que pueden hacer el resto de archivos. Actualiza el dibujado de TODO.
    INPUTS  -> El numero de la opcion seleccionada en el menu
    OUPUTS  -> NO
    */
void ElMotorRaylib::menuRender(int OpcionSeleccionada)
{
     // Fondo del menú
    ClearBackground(DARKBLUE); // Fondo azul oscuro

    // Título del menú
    const char* titulo = "BOMMBAMIA!";
    int tituloSize = 40;
    int tituloX = (width_ / 2) - (MeasureText(titulo, tituloSize) / 2);
    int tituloY = 100;
    DibujarTextos(titulo, tituloX, tituloY, tituloSize, WHITE);

    // Opciones del menú
    const char* opcionJugar = "1. JUGAR";
    const char* opcionSalir = "2. SALIR";
    int opcionSize = 30;
    int espacioOpciones = 50;

    // Coordenadas para las opciones
    int opcionJugarX = (width_ / 2) - (MeasureText(opcionJugar, opcionSize) / 2);
    int opcionSalirX = (width_ / 2) - (MeasureText(opcionSalir, opcionSize) / 2);

    int opcionJugarY = tituloY + 100;
    int opcionSalirY = opcionJugarY + espacioOpciones;

    // Dibujar las opciones
    if(OpcionSeleccionada == 0){
        DibujarTextos("1. JUGAR", opcionJugarX, opcionJugarY, opcionSize + 10, WHITE);
    }else{
        DibujarTextos("1. JUGAR", opcionJugarX, opcionJugarY, opcionSize, LIGHTGRAY);
    }

     if(OpcionSeleccionada == 1){
        DibujarTextos("2. SALIR", opcionSalirX, opcionSalirY, opcionSize + 10, WHITE);
    }else{
        DibujarTextos("2. SALIR", opcionSalirX, opcionSalirY, opcionSize, LIGHTGRAY);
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
    //int segundosTotalesJuego = minutosDeJuego * 60;
    //float tiempoRestante = segundosTotalesJuego - (float)contadorCuadrosJuego / 60.0f;
    //
    //if (tiempoRestante < 0.0f)
    //    tiempoRestante = 0.0f;

    // Convierte el tiempo restante en minutos y segundos
    int minutosRestantes = (int)r / 60;
    int segundosRestantes = (int)r % 60;

    // Formatea el texto del tiempo
    char textoTiempo[64];
    snprintf(textoTiempo, sizeof(textoTiempo), "Tiempo de JUEGO: %02d:%02d", minutosRestantes, segundosRestantes);

    // Dibuja el texto en pantalla
    DrawText(textoTiempo, 100, 10, 20, RED);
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
void ElMotorRaylib::DibujarCubo(Vector3 position, double width, double height, double length, Color color)
{
    DrawCube({position.x, position.y, position.z}, width, height, length, color);
}

/*
    Pinta el "alambre" del cubo con la funcion de raylib
    INPUTS  -> Vector3(posicion donde se pintara), double, double, double, Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarAlambresCubo(Vector3 position, double width, double height, double length, Color color)
{
    DrawCubeWires({position.x, position.y, position.z}, width, height, length, color);
}

/*
    Pinta una esfera con la funcion de raylib
    INPUTS  -> Vector3(posicion donde se pintara), double(radio), Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarEsfera(Vector3 position, double width, Color color)
{
    DrawSphere({position.x, position.y, position.z}, width, color);
}

/*
    Pinta un plano con la funcion de raylib
    INPUTS  -> Vector3(posicion donde se pintara), vector2(tamaño), Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarPlanos(Vector3 SUELO_CENTRO, Vector2 SUELO_TAMANYO, Color color)
{
    DrawPlane(SUELO_CENTRO, SUELO_TAMANYO, DARKGRAY);
}

/*
    Pinta un triangulo con la funcion de raylib
    INPUTS  -> Vector2, vector2, vector2, Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarTriangulos(Vector2 ard, Vector2 abi, Vector2 abd, Color color)
{
    DrawTriangle(ard, abi, abd, BLUE);
}

/*
    Pinta los textos con la funcion de raylib
    INPUTS  -> Vector2, vector2, vector2, Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarTextos(std::string texto, int x, int y, int TamanyoFuente, Color color)
{
    DrawText(texto.c_str(), x, y, TamanyoFuente, color);
}

/*
    Pinta una linea3D con la funcion de raylib
    INPUTS  -> Vector2, vector2, vector2, Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarLinea3D(Vector3 startPos, Vector3 endPos, Color color)
{
    DrawLine3D(startPos, endPos, color);
}

/*
    Pinta un rectangulo con la funcion de raylib
    INPUTS  -> Vector2, vector2, vector2, Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarRectangulo(int posX, int posY, int width, int height, Color color)
{
    DrawRectangle(posX, posY, width, height, color);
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
    // Ajustar el origen de la cuadrícula al sistema donde (0,0) está en la esquina superior izquierda
    float startX = -1.0f;  // Origen en X (sin desplazamiento en este caso)
    float startZ = -1.0f;  // Origen en Z (sin desplazamiento en este caso)

    // Líneas verticales
    for (int i = 0; i <= gridWidth; i++)
    {
        float x = startX + i * tileSize;
        DibujarLinea3D({x, 0, startZ}, {x, 0, startZ + gridHeight * tileSize}, RED);
    }

    // Líneas horizontales
    for (int i = 0; i <= gridHeight; i++)
    {
        float z = startZ + i * tileSize;
        DibujarLinea3D({startX, 0, z}, {startX + gridWidth * tileSize, 0, z}, RED);
    }
}

void ElMotorRaylib::dibujaDebugInfo(EntityManager &em)
{
    int screenWidth = GetAnchuraPantalla(); // Obtener el ancho de la ventana
    int posX = screenWidth - 300;           // Posicionar el debug a la derecha
    int offsetY = 20;                       // Desplazamiento vertical inicial
    int lineHeight = 25;                    // Altura entre líneas
    int fontSize = 20;                      // Tamaño de la fuente

    // Dibujar información general del juego
    DibujarTextos("=== Debug Info ===", posX, offsetY, fontSize, BLACK);
    offsetY += lineHeight;

    // Iterar sobre las entidades de tipo PLAYER y BOMBA
    auto entities = em.getEntities();
    for (const auto &entity : entities)
    {
        // Filtrar solo PLAYER y BOMBA
        if (entity.type != EntityType::PLAYER && entity.type != EntityType::BOMBA)
        {
            continue;
        }

        auto &fisica = em.fisicas.get(entity.fisica_key);
        auto &bomb = em.bombs.get(entity.bomb_key);

        std::string entityType;
        switch (entity.type)
        {
        case EntityType::PLAYER:
            entityType = "Player";
            break;
        case EntityType::BOMBA:
            entityType = "Bomba";
            break;
        default:
            entityType = "Unknown";
            break;
        }

        // Mostrar la información de la entidad
        char info[256];
        snprintf(info, sizeof(info), "ID: %d | Tipo: %s", entity.id, entityType.c_str());
        DibujarTextos(info, posX, offsetY, fontSize, DARKGRAY);
        offsetY += lineHeight;

        snprintf(info, sizeof(info), "Pos: (%.2f, %.2f, %.2f)", fisica.x, fisica.y, fisica.z);
        DibujarTextos(info, posX, offsetY, fontSize, DARKGRAY);
        offsetY += lineHeight;

        snprintf(info, sizeof(info), "Vida: %.1f | Bombas: %d/%d", fisica.vida, bomb.bombsPlaced, bomb.maxBombs);
        DibujarTextos(info, posX, offsetY, fontSize, DARKGRAY);
        offsetY += lineHeight;

        // Mostrar el rango de explosión si es un PLAYER
        if (entity.type == EntityType::PLAYER)
        {
            snprintf(info, sizeof(info), "Rango de explosion: %d", bomb.expRange);
            DibujarTextos(info, posX, offsetY, fontSize, BLUE);
            offsetY += lineHeight;
        }

        // Debug específico de bombas
        if (entity.type == EntityType::BOMBA)
        {
            snprintf(info, sizeof(info), "Exploding: %s | Lifetime: %.2f",
                     bomb.isExploding ? "Yes" : "No",
                     bomb.lifetime);
            DibujarTextos(info, posX, offsetY, fontSize, GRAY);
            offsetY += lineHeight;
        }
    }
}

void ElMotorRaylib::dibujaMenuPowerUps(int seleccionActual)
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
    DibujarRectangulo(posX - 10, posY - 10, ancho + 20, (altoElemento + espaciado) * powerUps.size() + 20, LIGHTGRAY);

    // Dibujar cada opción del menú
    for (int i = 0; i < powerUps.size(); i++)
    {
        Color color = (i == seleccionActual) ? YELLOW : DARKGRAY; // Resaltar la opción seleccionada
        DibujarRectangulo(posX, posY + i * (altoElemento + espaciado), ancho, altoElemento, color);
        DibujarTextos(powerUps[i].c_str(), posX + 10, posY + i * (altoElemento + espaciado) + 10, fontSize, BLACK);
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