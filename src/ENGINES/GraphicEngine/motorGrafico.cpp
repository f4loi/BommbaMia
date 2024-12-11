#include "motorGrafico.h"
#include "../ECS/entity.h"
#include "../ECS/EntityManager.h"
#include <vector>
#include <string>
#include <iostream>

// Inicialización de miembros estáticos
ElMotorRaylib* ElMotorRaylib::instancia_ = nullptr;

/*
    Constructor del motor. Se le pasa el tamaño de la ventana [int, int] y el nombre (const&) de la ventana
    INPUTS  -> w: anchura
               h: altura
               n: nombre
    OUTPUTS -> Instancia del motor(solo existe uno, si ya existe un error).
    */
ElMotorRaylib& ElMotorRaylib::CrearMotor(int const w, int const h, const std::string& n){
    if (!instancia_) { // Si no existe una instancia, creamos una
        instancia_ = new ElMotorRaylib(w, h, n);
    }else{
         throw std::runtime_error("Ya existe un motor Raylib");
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
ElMotorRaylib::ElMotorRaylib(int const w, int const h, const std::string &n) : width_(w), height_(h), nombre_(n) {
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
ElMotorRaylib::~ElMotorRaylib() {
    CloseWindow();
    instancia_ = nullptr;
}

/*
    Devuelve falso si la ventana se cierra.
    INPUTS  -> NO
    OUTPUTS -> boolean false: la ventana esta cerrada
                       true : la ventana esta abierta
    */
bool ElMotorRaylib::run() {
    return !WindowShouldClose();
}

/*
    Cierra el motor.
    INPUTS  -> NO
    OUTPUTS -> TAMPOCO
    */
void ElMotorRaylib::closeMotor() {
    CloseWindow(); // Liberar los recursos de Raylib
}

/*
    Empieza el dibujado y pone el fondo de la ventana a blanco
    INPUTS  -> NO
    OUTPUTS -> TAMPOCO
    */
void ElMotorRaylib::empezarEscena() {
    BeginDrawing();
    ClearBackground(RAYWHITE);
}

/*
    Termina el dibujado
    INPUTS  -> NO
    OUTPUTS -> TAMPOCO
    */
void ElMotorRaylib::acabarEscena() {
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
void ElMotorRaylib::dibujaEntidad(EntityManager &em, Entity const &e) {
    auto &fisica = em.fisicas.get(e.fisica_key); // Componente de física
    auto &render = em.renders.get(e.render_key); // Componente de render

    if (e.type == EntityType::PLAYER)
    {
        DibujarCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, render.color);
        DibujarAlambresCubo({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, DARKBLUE);
    }
    else if (e.type == EntityType::NPC)
    {
        DibujarEsfera({fisica.x, fisica.y, fisica.z}, render.size, render.color);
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

constexpr Vector3 SUELO_CENTER{0.0f, -1.0f, 0.0f};
constexpr Vector2 SUELO_SIZE{35.0f, 35.0f};

void ElMotorRaylib::dibujaMapa() {
    DibujarPlanos(SUELO_CENTER, SUELO_SIZE, DARKGRAY); // Suelo

    Vector3 aux{2.0f, 2.0f, 2.0f};

    Vector3 pos_derecha{17.0f, 0.0f, -17.0f};
    Vector3 pos_izquierda{-17.0f, 0.0f, -17.0f};
    Vector3 pos_arriba{-15.0f, 0.0f, -17.0f};
    Vector3 pos_abajo{-15.0f, 0.0f, 17.0f};

    std::vector<Vector3> position = {pos_derecha, pos_arriba, pos_izquierda, pos_abajo};

    int TOTAL_SIZE = 7;
    int queFila = 0;
    int altura_size = 18;  // 18
    int anchura_size = 16; // 16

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
}

/*
    Dibuja el hud. Un trapezoide abajo a la izquierda y un contador de 10 a 0 en la parte superior
    INPUTS  -> PARAMETROS -> Contador de tiempo, Powerups a mostrar en el hud (FUEGOS, BOMBAS, BOTAS)...
    OUTPUTS -> NO
    */
float tiempoRestante = 10.0f;

void ElMotorRaylib::dibujaHud() {

    Vector2 arriba_izquierda = {20, 320};
    Vector2 arriba_derecha = {110, 320};
    Vector2 abajo_izquierda = {70, 420};
    Vector2 abajo_derecha = {160, 420};

    DibujarTriangulos(arriba_derecha, abajo_izquierda, abajo_derecha, BLUE);
    DibujarTriangulos(arriba_derecha, arriba_izquierda, abajo_izquierda, BLUE);

    DibujarTextos("H", 60, 325, 35, YELLOW);
    DibujarTextos("U", 80, 355, 35, YELLOW);
    DibujarTextos("D", 100, 385, 35, YELLOW);

    tiempoRestante = tiempoRestante - 0.01f;
    if (tiempoRestante < 0.0f)
        tiempoRestante = 0.0f;

    char textoTiempo[64];
    snprintf(textoTiempo, sizeof(textoTiempo), "%.2f s", tiempoRestante);
    DibujarTextos(textoTiempo, 350, 2, 40, BLACK);
}

/*
    Render del juego [GAME]. Los apartados de arriba solo sirven para dibujar cosas concretas. Una vez actualizados los parametros se pinta
    todo a la vez. Los render son las unicas llamadas al motorGrafico que pueden hacer el resto de archivos. Actualiza el dibujado de TODO.
    INPUTS  -> Seguro que necesita alguno, por ahora no sabes
    OUPUTS  -> NO
    */
void ElMotorRaylib::gameRender(EntityManager &em) {
    BeginMode3D(camera_);
    dibujaMapa();
     em.forEach(EntityType::PLAYER, [this, &em](const Entity &e) {
        this->dibujaEntidad(em, e);  // Llama al método para dibujar la entidad
    });
    EndMode3D();
    dibujaHud();
    // Mostrar el FPS
    DibujarTextos("Welcome to the third dimension!", 10, 40, 20, DARKGRAY);
    DrawFPS(10, 10);
}

/*
    Configura la variable camera_ del motor. Se utiliza en el init.
    */
void ElMotorRaylib::configurarCamara() {
    camera_.position = (Vector3){0.0f, 50.0f, 40.0f}; // Posición de la cámara
    camera_.target = (Vector3){0.0f, 0.0f, 0.0f};     // El objetivo de la cámara
    camera_.up = (Vector3){0.0f, 1.0f, 0.0f};         // Dirección hacia arriba
    camera_.fovy = 45.0f;                             // Campo de visión
    camera_.projection = CAMERA_PERSPECTIVE;          // Proyección en perspectiva
}

/*
    Init del motorGrafico. Establece la tasa de FPS y configura la camara.
    */
void ElMotorRaylib::iniciarMotor() {
    SetTargetFPS(60);  //seria crear otra en nuestro motor
    configurarCamara();
}

/*
    Render del menu [MENU]. Los apartados de arriba solo sirven para dibujar cosas concretas. Una vez actualizados los parametros se pinta
    todo a la vez. Los render son las unicas llamadas al motorGrafico que pueden hacer el resto de archivos. Actualiza el dibujado de TODO.
    INPUTS  -> Seguro que necesita alguno, por ahora no sabes
    OUPUTS  -> NO
    */
void ElMotorRaylib::menuRender() {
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
void ElMotorRaylib::DibujarCubo(Vector3 position, double width, double height, double length, Color color){
    DrawCube({position.x, position.y, position.z}, width, height, length, color);
}

/*
    Pinta el "alambre" del cubo con la funcion de raylib
    INPUTS  -> Vector3(posicion donde se pintara), double, double, double, Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarAlambresCubo(Vector3 position, double width, double height, double length, Color color){
    DrawCubeWires({position.x, position.y, position.z}, width, height, length, color);
}

/*
    Pinta una esfera con la funcion de raylib
    INPUTS  -> Vector3(posicion donde se pintara), double(radio), Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarEsfera(Vector3 position, double width, Color color){
    DrawSphere({position.x, position.y, position.z}, width, color);
}

/*
    Pinta un plano con la funcion de raylib
    INPUTS  -> Vector3(posicion donde se pintara), vector2(tamaño), Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarPlanos(Vector3 SUELO_CENTRO, Vector2 SUELO_TAMANYO, Color color){
    DrawPlane(SUELO_CENTRO, SUELO_TAMANYO, DARKGRAY); 
}

/*
    Pinta un triangulo con la funcion de raylib
    INPUTS  -> Vector2, vector2, vector2, Color
    OUPUTS  -> NO
    */
void ElMotorRaylib::DibujarTriangulos(Vector2 ard, Vector2 abi,Vector2 abd, Color color){
    DrawTriangle(ard, abi, abd, BLUE);
}

void ElMotorRaylib::DibujarTextos(std::string texto,int x ,int y ,int TamanyoFuente , Color color){
    DrawText(texto.c_str(), x, y, TamanyoFuente, color);
}
