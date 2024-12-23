#include "../../Sys/IAsystem.h" // Incluye el nuevo sistema de IA
#include "../../Sys/FisicaSystem.h"
#include "../../ENGINES/musicEngine/audioManager.h"

class Juego : public Escena {
private:
    ElMotorRaylib &motorRaylib;
    RenderSystem renderSys;
    EntityManager em;
    AudioSystem audioSystem;
    FisicaSystem physics;
    IASystem iaSystem; // Nueva instancia del sistema de IA
    bool jugando;
    int seleccionActual;
    float tiempoRestante;
    int minutosDeJuego;
    int contadorCuadrosJuego;
    const int cuadrosMaximosJuego = 10800;
    bool compruebaJuego;

public:
    Juego(ElMotorRaylib &motorRaylib);
    ~Juego();

    void init();             // Inicializar el juego
    void reset();            // Resetear el juego
    void iniciarEntidades(); // Inicializar entidades
    void iniciarIA();        // Inicializar IA
    void iniciarTodo();      // Inicializar todos los subsistemas
    void game();             // Bucle principal del juego
    void bucleJuegoUpdate(); // Actualizar la lógica del juego
    void bucleJuegoRender(); // Renderizar la escena del juego
    bool getTiempo();        // Obtener tiempo restante
    void comprobarEscena(EntityManager &em, Entity &p); // Comprobar la escena
};
