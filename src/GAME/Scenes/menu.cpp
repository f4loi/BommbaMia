#include "menu.h"
#include <print>

Menu::Menu() {

}

Menu::~Menu() {

}

void Menu::iniciarMenu() {
    OpcionSeleccionada = 0;
    UltimaOpcion = 1;
    OpcionEnter = 3;
} 

void Menu::bucleMenuUpdate() {
    if (IsKeyPressed(KEY_DOWN)) {
        if(OpcionSeleccionada == UltimaOpcion){
            OpcionSeleccionada = 0;
        }else{
            OpcionSeleccionada = OpcionSeleccionada + 1;
        }
        
    }

    if (IsKeyPressed(KEY_UP)) {
          if(OpcionSeleccionada == 0){
            OpcionSeleccionada = UltimaOpcion;
        }else{
            OpcionSeleccionada = OpcionSeleccionada - 1;
        }
    }

    if (IsKeyPressed(KEY_ENTER)) {
          if(OpcionSeleccionada == 0){
            //ParaReiniciarJuego->init();//hay que arreglarlo y hacerlo que limpie todo lo anterior y vuelva a crearlo desde el inicio-----------------------
            OpcionEnter = 0;
            this->getESM()->cambiarEstado("Juego");
            
        }else if(OpcionSeleccionada == 1){
             ElMotorRaylib& motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");//coge la instancia unica del motor
             motorRaylib.closeMotor();
        }
    }
}

void Menu::bucleMenuRender() {
    ElMotorRaylib& motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");//coge la instancia unica del motor
        // Comienza una nueva escena para renderizar
        motorRaylib.empezarEscena();

        motorRaylib.menuRender(OpcionSeleccionada);
        // Finaliza la escena
        motorRaylib.acabarEscena();
}