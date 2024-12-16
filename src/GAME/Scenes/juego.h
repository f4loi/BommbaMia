#ifndef JUEGO_H
#define JUEGO_H

#include "../../ENGINES/ECS/EntityManager.h"          // Gestión de entidades
#include "../../ENGINES/GraphicEngine/motorGrafico.h" // Motor gráfico
#include "../../ENGINES/FisEngine/fisicas.h"          // Motor de físicas
#include "../../ENGINES/musicEngine/audioManager.h"   // Motor de audio

/*
    Clase: Juego
    -------------
    Clase principal que gestiona el flujo del juego. Incluye la inicialización,
    el bucle principal y los recursos necesarios como el motor gráfico, el motor
    de físicas y el gestor de entidades.
*/
class Juego
{
public:
    /*
        Constructor: Juego
        -------------------
        Inicializa el estado del juego, incluyendo la creación del motor gráfico
        y configurando el estado inicial como activo.
    */
    Juego();

    /*
        Destructor: ~Juego
        -------------------
        Libera los recursos asociados al juego, cerrando el motor gráfico.
    */
    ~Juego();

    /*
        Método: iniciarTodo
        --------------------
        Punto de entrada principal para inicializar todos los subsistemas del juego.
        Coordina la inicialización de entidades, IA, motor gráfico y otros componentes.
    */
    void iniciarTodo();

    /*
        Método: game
        -------------
        Ejecuta el bucle principal del juego. En este método se gestionan las
        entradas del jugador, se actualizan las físicas y se renderiza el contenido.
    */
    void game();

    /*
        Atributo: seleccionActual
        --------------------------
        Índice del elemento actualmente seleccionado en el menú de power-ups.
    */
    int seleccionActual = 0;

private:
    /*
        Método: iniciarEntidades
        -------------------------
        Inicializa las entidades principales del juego, como el jugador.
    */
    void iniciarEntidades();

    /*
        Método: iniciarIA
        ------------------
        Configura el sistema de IA, incluyendo la inicialización del grafo
        y la ejecución de ejemplos de búsqueda de caminos.
    */
    void iniciarIA();

    /*
        Atributo: em (EntityManager)
        -----------------------------
        Gestor de entidades que almacena y organiza todas las entidades del juego.
    */
    EntityManager em;

    /*
        Atributo: motorRaylib (ElMotorRaylib)
        --------------------------------------
        Motor gráfico que se encarga de renderizar las entidades y otros elementos
        en pantalla utilizando Raylib.
    */
    ElMotorRaylib motorRaylib;

    /*
        Atributo: jugando
        ------------------
        Indica si el juego está activo. Se utiliza para controlar el bucle principal.
    */

    /*
         Atributo: audioSystem (AudioSystem)
         ------------------------------------
         Sistema de sonido que gestiona la reproducción de eventos y el manejo
         de bancos de sonido a través de FMOD.
     */
    AudioSystem audioSystem;


    
    bool jugando;

    /*
        Atributo: physics (Physics)
        ----------------------------
        Motor de físicas que gestiona las interacciones físicas entre las entidades,
        como colisiones y movimiento.
    */
    Physics physics;
};

#endif // JUEGO_H
