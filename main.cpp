#include <iostream>
#include "src/GAME/Scenes/juego.h"

/*
    Desde el main unicamente se llamara al Manejador de Escenas para controlar el juego.
    INPUTS  -> NO
    OUTPUTS -> un int pero ns pa q
    */
int main() {
    Juego juego;

    juego.iniciar();

    juego.game();

    return 0;
}
