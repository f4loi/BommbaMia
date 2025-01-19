#include "menu.h"
#include <iostream> // Para depuración
#include "../AlmondGE/EntityManager.h"

// Constructor y destructor
Menu::Menu(std::shared_ptr<AlmondSE> soundEngine)
    : soundEngine(std::move(soundEngine)), clickMenuEntity(nullptr) {}

Menu::~Menu() {}

// -----------------------------------------------------------------------------
//                               iniciarMenu()
// -----------------------------------------------------------------------------
// Aquí inicializamos todos los botones del menú con la nueva paleta de colores
// y los alineamos a la izquierda.
void Menu::iniciarMenu()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");

    // Paleta de colores en MiColor (RGBA):
    // F2CD88 -> (242, 205, 136, 255)
    // D9B589 -> (217, 181, 137, 255)
    // A67951 -> (166, 121, 81, 255)
    // 593028 -> (89, 48, 40, 255)
    // 2C1516 -> (44, 21, 22, 255)

    // Usamos un color de botón normal y uno para hover
    // y un color oscuro para el texto de botón:
    MiColor colorBotonNormal(217, 181, 137, 255); // #D9B589
    MiColor colorBotonHover(166, 121, 81, 255);   // #A67951
    MiColor colorTextoBoton(44, 21, 22, 255);     // #2C1516

    // Medidas y posición de botones
    int anchoBoton = 250;
    int altoBoton = 60;
    int espaciado = 20;

    // Posición X a la izquierda (p.e. 50 píxeles de margen)
    int posXBotones = 50;
    // Posición Y inicial para el primer botón (puedes ajustar si lo deseas)
    int posYInicial = 220;

    // Crear botones (JUGAR, AJUSTES, SALIR)
    guiManager.agregarBoton(
        "jugar",
        posXBotones, posYInicial,
        anchoBoton, altoBoton,
        "JUGAR",
        colorBotonNormal, colorBotonHover, colorTextoBoton,
        motorRaylib, *soundEngine,
        "event:/PowerUps/RecogerItem", // Sonido clic
        "event:/PowerUps/RecogerItem"  // Sonido hover
    );

    guiManager.agregarBoton(
        "ajustes",
        posXBotones, posYInicial + altoBoton + espaciado,
        anchoBoton, altoBoton,
        "AJUSTES",
        colorBotonNormal, colorBotonHover, colorTextoBoton,
        motorRaylib, *soundEngine,
        "event:/PowerUps/RecogerItem",
        "event:/PowerUps/RecogerItem");

    guiManager.agregarBoton(
        "salir",
        posXBotones, posYInicial + 2 * (altoBoton + espaciado),
        anchoBoton, altoBoton,
        "SALIR",
        colorBotonNormal, colorBotonHover, colorTextoBoton,
        motorRaylib, *soundEngine,
        "event:/PowerUps/RecogerItem",
        "event:/PowerUps/RecogerItem");

    motorRaylib.CargarTextura("logoJuego", "assets/logoJuego.png");

    // Dimensiones y posición del logo
    int logoX = (1280 - 400) / 2;         // Centrado horizontalmente
    int logoY = 50;                       // A 50 píxeles desde la parte superior
    int logoWidth = 400;                  // Ancho del logo
    int logoHeight = 200;                 // Altura del logo
    float logoScale = 1.0f;               // Escala predeterminada
    float logoRotation = 0.0f;            // Sin rotación
    MiColor logoTint(255, 255, 255, 255); // Blanco (sin cambios de color)

    // Agregar el logo como un sprite al GUIManager
    guiManager.AgregarSprite(
        "logoJuego",  // ID único
        "logoJuego",  // Nombre de la textura cargada
        logoX,        // Posición X
        logoY,        // Posición Y
        logoWidth,    // Ancho
        logoHeight,   // Altura
        motorRaylib,  // Motor gráfico
        logoScale,    // Escala
        logoRotation, // Rotación
        logoTint      // Tinte
    );
}
// -----------------------------------------------------------------------------
//                               bucleMenuUpdate()
// -----------------------------------------------------------------------------
// Se encarga de actualizar la lógica del menú (eventos de los botones, etc.)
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

// -----------------------------------------------------------------------------
//                               bucleMenuRender()
// -----------------------------------------------------------------------------
// Se encarga de dibujar el menú en pantalla.
// Agregamos el color de fondo (#F2CD88) y un título centrado con #593028.
void Menu::bucleMenuRender()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");

    // Comenzar renderizado
    motorRaylib.empezarEscena();

    // Fondo del menú
    MiColor colorFondo(242, 205, 136, 255); // #F2CD88
    motorRaylib.DibujarRectangulo(0, 0, 1280, 720, colorFondo);

    // Dibujar GUI
    guiManager.Draw();

    // Finalizar renderizado
    motorRaylib.acabarEscena();
}


// -----------------------------------------------------------------------------
//                             manejarClicBoton()
// -----------------------------------------------------------------------------
// Aquí defines la acción que ocurre cuando se hace clic en cada botón.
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
