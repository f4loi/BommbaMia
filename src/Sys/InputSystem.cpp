#include "InputSystem.h"

// Manejar entradas del jugador y modificar las aceleraciones en el componente físico
void manejarInputsJugador(EntityManager &em, Entity &player) {
    auto &fisicas = em.fisicas.get(player.fisica_key);

    // Resetear aceleraciones
    fisicas.ax = 0.0f;
    fisicas.az = 0.0f;

    // Detectar entradas del teclado
    if (IsKeyDown(KEY_RIGHT)) {
        fisicas.ax = 0.05f;
    }
    if (IsKeyDown(KEY_LEFT)) {
        fisicas.ax = -0.05f;
    }
    if (IsKeyDown(KEY_UP)) {
        fisicas.az = -0.05f;
    }
    if (IsKeyDown(KEY_DOWN)) {
        fisicas.az = 0.05f;
    }
}
