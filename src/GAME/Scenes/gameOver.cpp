#include "gameOver.h"

GameOver::GameOver(std::shared_ptr<AlmondSE> soundEngine)
    : soundEngine(std::move(soundEngine)) {}

GameOver::~GameOver()
{
}

void GameOver::iniciarGameOver()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");

    MiColor colorBotonNormal(217, 181, 137, 255); // #D9B589
    MiColor colorBotonHover(166, 121, 81, 255);   // #A67951
    MiColor colorTextoBoton(44, 21, 22, 255);     // #2C1516

    // Medidas y posición de botones
    int anchoBoton = 250;
    int altoBoton = 60;
    int espaciado = 20;

    int posXBotones = 500;
    int posYInicial = 220;

    guiManager.agregarBoton(
        "gameover",
        posXBotones, posYInicial,
        anchoBoton, altoBoton,
        "GAME OVER",
        colorBotonNormal, colorBotonHover, colorTextoBoton,
        motorRaylib, *soundEngine,
        "event:/PowerUps/RecogerItem", // Sonido clic
        "event:/PowerUps/RecogerItem"  // Sonido hover
    );
}

void GameOver::bucleGameOverUpdate()
{
    guiManager.Update();
    manejarClicBoton();
    soundEngine->update();
}

void GameOver::bucleGameOverRender()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    motorRaylib.empezarEscena();
    MiColor colorFondo(242, 205, 136, 255); // #F2CD88
    motorRaylib.DibujarRectangulo(0, 0, 1280, 720, colorFondo);
    guiManager.Draw();
    motorRaylib.acabarEscena();
}

void GameOver::manejarClicBoton()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    for (const auto &id : guiManager.obtenerBotonesPresionados())
    {
        // Acciones según el botón presionado
        if (id == "gameover")
        {

            // guiManager.limpiarComponentes();
            motorRaylib.LiberarTexturas();
            this->getESM()->SetAnterior(0);
            this->getESM()->cambiarEstado("Menu");
        }
    }
}
