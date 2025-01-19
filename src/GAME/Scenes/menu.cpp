#include "menu.h"
#include <iostream> // Para depuración
#include "../AlmondGE/EntityManager.h"

Menu::Menu(std::shared_ptr<AlmondSE> soundEngine)
    : soundEngine(std::move(soundEngine)), clickMenuEntity(nullptr) {}

Menu::~Menu() {}

void Menu::iniciarMenu()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");

    MiColor colorNormal(100, 100, 200, 255);
    MiColor colorHover(150, 150, 250, 255);
    MiColor colorTexto(255, 255, 255, 255);

    int anchoBoton = 300;
    int altoBoton = 60;
    int espaciado = 20;

    int centroX = (motorRaylib.GetAnchuraPantalla() - anchoBoton) / 2;
    int inicioY = 200;

    // Crear botones y asignar sonidos para clic y hover
    guiManager.agregarBoton("jugar", centroX, inicioY, anchoBoton, altoBoton, "JUGAR", colorNormal, colorHover, colorTexto, motorRaylib, *soundEngine, "event:/PowerUps/RecogerItem", "event:/PowerUps/RecogerItem");
    guiManager.agregarBoton("ajustes", centroX, inicioY + altoBoton + espaciado, anchoBoton, altoBoton, "AJUSTES", colorNormal, colorHover, colorTexto, motorRaylib, *soundEngine, "event:/PowerUps/RecogerItem", "event:/PowerUps/RecogerItem");
    guiManager.agregarBoton("salir", centroX, inicioY + 2 * (altoBoton + espaciado), anchoBoton, altoBoton, "SALIR", colorNormal, colorHover, colorTexto, motorRaylib, *soundEngine, "event:/PowerUps/RecogerItem", "event:/PowerUps/RecogerItem");
}

void Menu::bucleMenuUpdate()
{
    // Verificar si los botones están inicializados
    if (guiManager.estaVacio())
    {
        iniciarMenu(); // Inicializar el menú si los botones no están configurados
    }

    // Actualizar estado de la GUI
    guiManager.Update();

    // Manejar clics en los botones
    manejarClicBoton();

    // Actualizar sonido
    soundEngine->update();
}

void Menu::bucleMenuRender()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");

    // Verificar si los botones están inicializados
    if (guiManager.estaVacio())
    {
        iniciarMenu(); // Inicializar el menú si los botones no están configurados
    }

    // Comenzar renderizado
    motorRaylib.empezarEscena();

    // Dibujar la GUI
    guiManager.Draw();

    // Finalizar renderizado
    motorRaylib.acabarEscena();
}

void Menu::manejarClicBoton()
{
    for (const auto &id : guiManager.obtenerBotonesPresionados())
    {
        // Acciones según el botón presionado
        if (id == "jugar")
        {
            guiManager.limpiarComponentes();
            this->getESM()->SetAnterior(0);
            this->getESM()->cambiarEstado("Juego");
        }
        else if (id == "ajustes")
        {
            guiManager.limpiarComponentes();
            this->getESM()->SetAnterior(0);
            this->getESM()->cambiarEstado("Ajustes");
        }
        else if (id == "salir")
        {
            guiManager.limpiarComponentes();
            ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
            motorRaylib.closeMotor();
        }
    }
}
