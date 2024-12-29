#include "intro.h"

Intro::Intro() : alpha(0.0f), fadingIn(true) {}

Intro::~Intro() {
    UnloadTexture(logoTexture);
}

void Intro::iniciarIntro() {
    logoTexture = LoadTexture("../assets/almondLogo.png"); // Logotipo del estilo Rockstar
} 

void Intro::bucleIntroUpdate() {
    if (fadingIn) {
        alpha += 0.01f; // Incrementar opacidad
        if (alpha >= 1.0f) {
            fadingIn = false;
        }
    } else {
        alpha -= 0.01f; // Decrementar opacidad
    }

    if (isFinished()) {
            // Cambiar a la siguiente escena, como el menú principal
            //cambia de escena 
            this->getESM()->cambiarEstado("Menu");
        }
    
}

void Intro::bucleIntroRender() {
    ElMotorRaylib& motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");//coge la instancia unica del motor
        // Comienza una nueva escena para renderizar
        motorRaylib.empezarEscena();

        motorRaylib.introRender(alpha,logoTexture); 
        // Finaliza la escena
        motorRaylib.acabarEscena();
}

bool Intro::isFinished() {
    return alpha <= 0.0f && !fadingIn;
}