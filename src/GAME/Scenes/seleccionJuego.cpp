#include "seleccionJuego.h"
#include <print>
#include "../AlmondGE/EntityManager.h"
#include "../utils/Const.h"

Seleccion::Seleccion(std::shared_ptr<AlmondSE> soundEngine)
    : soundEngine(std::move(soundEngine)) {}

Seleccion::~Seleccion()
{
}

void Seleccion::iniciarSeleccion()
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
        "clasico",
        posXBotones-150, posYInicial,
        anchoBoton, altoBoton,
        "MODO CLASICO",
        colorBotonNormal, colorBotonHover, colorTextoBoton,
        motorRaylib, *soundEngine,
        "event:/PowerUps/RecogerItem", // Sonido clic
        "event:/PowerUps/RecogerItem"  // Sonido hover
    );

    guiManager.agregarBoton(
        "pintura",
        posXBotones + 200, posYInicial,
        anchoBoton, altoBoton,
        "MODO PINTURA",
        colorBotonNormal, colorBotonHover, colorTextoBoton,
        motorRaylib, *soundEngine,
        "event:/PowerUps/RecogerItem",
        "event:/PowerUps/RecogerItem");
}

void Seleccion::bucleSeleccionUpdate()
{
    guiManager.Update();
    manejarClicBoton();
    soundEngine->update();
}

void Seleccion::bucleSeleccionRender()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    motorRaylib.empezarEscena();

    MiColor colorFondo(242, 205, 136, 255); // #F2CD88
    motorRaylib.DibujarRectangulo(0, 0, 1280, 720, colorFondo);

    guiManager.Draw();

    motorRaylib.acabarEscena();
}

void Seleccion::manejarClicBoton()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    for (const auto &id : guiManager.obtenerBotonesPresionados())
    {
        // Acciones según el botón presionado
        if (id == "clasico")
        {
            
            //guiManager.limpiarComponentes();
            motorRaylib.LiberarTexturas();
            this->getESM()->SetAnterior(0);
            this->getESM()->cambiarEstado("Juego");
        }
        else if (id == "pintura")
        {
            
            motorRaylib.LiberarTexturas();
            //guiManager.limpiarComponentes();
            this->getESM()->SetAnterior(0);
            this->getESM()->cambiarEstado("Pintura");
        }
    }
    if (IsKeyPressed(KEY_ENTER))
    {
        this->getESM()->SetAnterior(0);
        this->getESM()->cambiarEstado("Menu");
    }
}