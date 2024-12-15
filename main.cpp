#include <iostream>
#include "src/GAME/Scenes/juego.h"
#include "src/GAME/Scenes/menu.h"

/*
    Desde el main unicamente se llamara al Manejador de Escenas para controlar el juego.
    INPUTS  -> NO
    OUTPUTS -> un int pero ns pa q
    */
int main() {
    Juego juego;
    juego.iniciarTodo();
    juego.game();

    //Menu menu;
    //menu.iniciarMenu();
    //menu.bucleMenu();

    return 0;
}
