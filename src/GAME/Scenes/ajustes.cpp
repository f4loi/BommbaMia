#include "ajustes.h"
#include <print>
#include "../AlmondGE/EntityManager.h"

Ajustes::Ajustes(){

}

Ajustes::~Ajustes()
{
}

void Ajustes::iniciarAjustes()
{
    
}

void Ajustes::bucleAjustesUpdate()
{
    if (IsKeyPressed(KEY_ENTER))
    {   
        this->getESM()->cambiarEstado("Menu");
    }
}

void Ajustes::bucleAjustesRender()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia"); // coge la instancia unica del motor
    // Comienza una nueva escena para renderizar
    motorRaylib.empezarEscena();

    valor_musica = motorRaylib.ajustesRender(valor_musica); //hacer el de ajustes

    // Finaliza la escena
    motorRaylib.acabarEscena();
}