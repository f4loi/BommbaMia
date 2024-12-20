#include <iostream>
#include "src/GAME/Scenes/juego.h"
#include "src/GAME/Scenes/menu.h"
#include "src/GAME/Scenes/sceneManager.h"
#include "src/GAME/Scenes/escena.h"
#include "src/ENGINES/GraphicEngine/motorGrafico.h" // Motor gráfico

/*
    Desde el main unicamente se llamara al Manejador de Escenas para controlar el juego.
    INPUTS  -> NO
    OUTPUTS -> un int pero ns pa q
    */
int main() {
    ElMotorRaylib& motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    SceneManager ESM;  //creamos el manegador de escenas
    //creamos las escenas del juego
    Juego juego;
    Menu menu;
    //inicializa las escenas
    juego.init();
    menu.init();
    //les pasa el esm para despues poder usarlo y cambiar de escena
    juego.inicializarEscena(&ESM);
    menu.inicializarEscena(&ESM);

    ESM.ActualmenteUsada = &menu; // Apuntamos a la escena "menu", la primera del juego

    

    while(motorRaylib.run()){
        if(IsKeyPressed(KEY_G)){
            ESM.ActualmenteUsada = &juego;
        }
        if(IsKeyPressed(KEY_H)){
            ESM.ActualmenteUsada = &menu;
            ESM.cambiarEstado("Menu");
        }
        
        ESM.actualizar();   // Actualiza la escena actual
        ESM.renderizar();   // Renderiza la escena actual

        //parte que recibe si hay que cambiar de escena
        if(ESM.estado == 0){
            ESM.ActualmenteUsada = &menu;
        }
        else if(ESM.estado == 1){
            ESM.ActualmenteUsada = &juego;
        }

    }

    return 0;
}
