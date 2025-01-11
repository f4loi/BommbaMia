#include "ajustes.h"
#include <print>
#include "../AlmondGE/EntityManager.h"

Ajustes::Ajustes(std::shared_ptr<AlmondSE> soundEngine)
    : soundEngine(std::move(soundEngine)) {}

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

    // Llamadas a funciones de ajuste de volumen
    volumenMusica();
    volumenSFX();

    // Finaliza la escena
    motorRaylib.acabarEscena();
}

void Ajustes::volumenMusica()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    valor_musica = motorRaylib.ajustesRenderMusica(valor_musica);
    soundEngine->setBusVolume("bus:/Music", valor_musica);
}

void Ajustes::volumenSFX()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    valor_sfx = motorRaylib.ajustesRenderSFX(valor_sfx);
    soundEngine->setBusVolume("bus:/SFX", valor_sfx);
}