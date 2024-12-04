#include "juego.h"

Juego::Juego() : motorRaylib(800, 600, "Mi Juego"), jugando(true)
{
    // Aquí puedes inicializar cualquier cosa adicional
}

Juego::~Juego()
{
    // Aquí puedes limpiar los recursos si es necesario
    motorRaylib.closeMotor(); // Cierra el motor gráfico cuando termine el juego
}

void Juego::iniciar()
{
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
}

void Juego::game()
{
    motorRaylib.iniciarMotor();
    
    while (motorRaylib.run() && jugando)
    {
        motorRaylib.empezarEscena(); // Inicia el dibujo de la escena
    
        motorRaylib.gameRender(em);

        motorRaylib.acabarEscena(); // Termina el dibujo de la escena

    }
}
