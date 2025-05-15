#include "ajustes.h"
#include <print>
#include "../AlmondGE/EntityManager.h"
#include "../../ENGINES/AlmondSE/FmodSoundEngine.h"

Ajustes::Ajustes()
{
    soundSystem = std::make_unique<SoundSystem>(
        std::make_unique<FmodSoundEngine>(em),
        &em);
}

Ajustes::~Ajustes()
{
}

void Ajustes::iniciarAjustes()
{
}

void Ajustes::bucleAjustesUpdate()
{
    // if (IsKeyPressed(KEY_ENTER))
    // {
    //     if (this->getESM()->GetAnterior() == 0)
    //     {
    //         this->getESM()->SetAnterior(3);
    //         this->getESM()->cambiarEstado("Menu");
    //     }
    //     else if (this->getESM()->GetAnterior() == 1)
    //     {
    //         this->getESM()->SetAnterior(3);
    //         this->getESM()->cambiarEstado("Juego");
    //     }
    // }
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
    //soundEngine->setBusVolume("bus:/Music", valor_musica);
}

void Ajustes::volumenSFX()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    valor_sfx = motorRaylib.ajustesRenderSFX(valor_sfx);
    //soundEngine->setBusVolume("bus:/SFX", valor_sfx);
}