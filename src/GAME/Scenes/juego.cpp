#include "juego.h"
#include "../gameplay/mecanicas.h"

/* 
    Constructor. Crea el motor tambien y pone la variable de juego a true. Relacion de aspecto 16:9
    */
Juego::Juego() : motorRaylib(ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia")), jugando(true) {}

/*
    Destructor
    */
Juego::~Juego() {
    motorRaylib.closeMotor(); 
}

/*
    Inicializador del juego. En este momento crea dos entidades e inicializa el motor grafico.
    */
void Juego::iniciar() {
    // Inicialización del juego, carga de entidades, etc.
    // Si se requiere, crea algunas entidades y asigna sus componentes
    Entity &player = em.createEntity(EntityType::PLAYER);
    fisicaComponent fisicaJugador{0.0f, 0.0f, 0.0f}; // Posición inicial
    renderComponent renderJugador{2.0f, BLUE};           // Tamaño y color
    em.createEntityComponents(player, fisicaJugador, renderJugador);

    // Puedes crear más entidades (NPCs, obstáculos, etc.) aquí
    Entity &npc = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc{5.0f, 0.0f, 5.0f}; // Posición del NPC
    renderComponent renderNpc{1.5f, RED};        // Tamaño y color
    em.createEntityComponents(npc, fisicaNpc, renderNpc);

    motorRaylib.iniciarMotor();
}

/*
    BUCLE DE JUEGO. 
    El orden del bucle tiene que ser:
                            -> REVISAR INPUTS       (gameplay)
                            -> UPDATE PLAYER        (gameplay) [ambos se pueden unir en una sola llamada para simplificar]
                            -> REVISA FISICAS PJ    (fisicas)
                            -> UPDATE IA            (ia)
                            -> REVISA FISICAS NPC   (fisicas)
                            -> RENDER               (motorGrafico)
    */
void Juego::game() {   
    while (motorRaylib.run() && jugando)
    {
        gameplay(em);
        motorRaylib.empezarEscena(); 
        motorRaylib.gameRender(em);
        motorRaylib.acabarEscena(); 
    }
}
