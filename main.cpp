#include <iostream>
#include "src/GAME/Scenes/juego.h"

int main()
{
    // Crear una instancia de la clase Juego
    Juego juego;

    // Iniciar el juego (esto configura las entidades, el motor gráfico, etc.)
    juego.iniciar();

    // Ejecutar el bucle principal del juego
    juego.game();

    return 0;
}
