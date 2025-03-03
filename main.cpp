#include <iostream>
#include "src/GAME/Scenes/juego.h"
#include "src/GAME/Scenes/pintura.h"
#include "src/GAME/Scenes/menu.h"
#include "src/GAME/Scenes/intro.h"
#include "src/GAME/Scenes/ajustes.h"
#include "src/GAME/Scenes/sceneManager.h"
#include "src/GAME/Scenes/escena.h"
#include "src/GAME/Scenes/seleccionJuego.h"
#include "src/GAME/Scenes/gameOver.h"
#include "src/GAME/Scenes/win.h"

#include "src/Sys/RenderSystem.h"
#include "src/utils/Const.h"

/*
    Desde el main unicamente se llamara al Manejador de Escenas para controlar el juego.
    INPUTS  -> NO
    OUTPUTS -> un int pero ns pa q
    */
int main() {
    ElMotorRaylib& motorRaylib = ElMotorRaylib::CrearMotor(screenW, screenH, "BommbaMia");
    SceneManager ESM;  //creamos el manegador de escenas
    //creamos las escenas del juego
     // Crear EntityManager
    EntityManager entityManager;

    // Crear un unique_ptr de FmodSoundEngine que implementa AlmondSE
    std::shared_ptr<AlmondSE> fmodEngine = std::make_shared<FmodSoundEngine>(entityManager);
    Juego juego(motorRaylib, fmodEngine);
    Pintura pintura(motorRaylib, fmodEngine);
    Menu menu(fmodEngine);
    Intro intro;
    Ajustes ajustes(fmodEngine);
    Seleccion seleccion(fmodEngine);
    GameOver gameOver(fmodEngine);  
    Win win(fmodEngine);
    //inicializa las escenas
    juego.init();
    menu.init();
    pintura.init();
    intro.init();
    ajustes.init();
    seleccion.init();
    gameOver.init();
    win.init();

    //les pasa el esm para despues poder usarlo y cambiar de escena
    juego.inicializarEscena(&ESM);
    menu.inicializarEscena(&ESM);
    intro.inicializarEscena(&ESM);
    ajustes.inicializarEscena(&ESM);
    seleccion.inicializarEscena(&ESM);
    pintura.inicializarEscena(&ESM);
    gameOver.inicializarEscena(&ESM);
    win.inicializarEscena(&ESM);

    

    while(motorRaylib.run()){
        
        ESM.actualizar();   // Actualiza la escena actual
        if(motorRaylib.run()){
            ESM.renderizar();   // Renderiza la escena actual
        }
        

        //parte que recibe si hay que cambiar de escena
        if(ESM.estado == 0){
            ESM.ActualmenteUsada = &menu;
        }
        else if(ESM.estado == 1){
            ESM.ActualmenteUsada = &juego;
        }
        else if(ESM.estado == 2){
            ESM.ActualmenteUsada = &intro;
        }
        else if(ESM.estado == 3){
            ESM.ActualmenteUsada = &ajustes;
        }
        else if(ESM.estado == 4){
            ESM.ActualmenteUsada = &seleccion;
        }
        else if(ESM.estado == 5){
            ESM.ActualmenteUsada = &pintura;
        }
        else if(ESM.estado == 6){
            ESM.ActualmenteUsada = &gameOver;
        }
        else if(ESM.estado == 7){
            ESM.ActualmenteUsada = &win;
        }


    }

    return 0;
}
