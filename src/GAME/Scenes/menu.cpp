#include "menu.h"
#include <iostream> // Para depuración
#include "../AlmondGE/EntityManager.h"
#include "../../ENGINES/AlmondSE/FmodSoundEngine.h"

// Constructor y destructor
Menu::Menu()
    : clickMenuEntity(nullptr), physics()
{
    // Se crea la implementación concreta del motor de sonido (FmodSoundEngine) usando el EntityManager de esta escena.
    soundSystem = std::make_unique<SoundSystem>(
        std::make_unique<FmodSoundEngine>(em),
        &em);
}

Menu::~Menu() {}

// -----------------------------------------------------------------------------
//                               iniciarMenu()
// -----------------------------------------------------------------------------
// Aquí inicializamos todos los botones del menú con la nueva paleta de colores
// y los alineamos a la izquierda.
void Menu::iniciarMenu()
{
    // soundSystem->unloadAllBanks();
    // soundSystem->init("/home/f4loi/Escritorio/ABP/almond_studio_abp24/src/utils/audioConfig.json");
    // soundSystem->loadBanksForScene("global", "/home/f4loi/Escritorio/ABP/almond_studio_abp24/src/utils/audioConfig.json");
    // soundSystem->loadBanksForScene("EscenaGameplay", "/home/f4loi/Escritorio/ABP/almond_studio_abp24/src/utils/audioConfig.json");

    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");

    Entity &boton = em.createEntity(EntityType::BUTTON);
    fisicaComponent fisicaBoton{};
    MiColor colorPersonalizado2(0, 0, 0, 0);
    renderComponent renderBoton{0, colorPersonalizado2};
    soundComponent soundBoton;
    SoundEvent se2;
    se2.eventPath = "event:/PowerUps/RecogerItem"; // Ruta del evento
    se2.playOnce = false;                          // No reproducir solo una vez (se puede ajustar)
    se2.looping = false;                           // No en bucle
    se2.isPlaying = false;                         // No está reproduciéndose inicialmente
    se2.volume = 1.0f;                             // Volumen predeterminado

    // Agrega el evento al componente
    soundBoton.addSoundEvent(se2);

    powerUpComponent powerBloqueBoton{};
    bombaComponent bombaBoton{};
    iaComponent botontieneBT{false};
    buttonComponent buttonBoton{
        300, 300, 200, 100, "assets/sprites/prueba.png", false};
    em.createEntityComponents(boton, fisicaBoton, renderBoton, powerBloqueBoton, soundBoton, bombaBoton, botontieneBT, buttonBoton);
}
// -----------------------------------------------------------------------------
//                               bucleMenuUpdate()
// -----------------------------------------------------------------------------
// Se encarga de actualizar la lógica del menú (eventos de los botones, etc.)
void Menu::bucleMenuUpdate()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    if(glfwGetKey(motorRaylib.getMotorDeJuego().getWindow(), GLFW_KEY_P) == GLFW_PRESS)
    {
        this->getESM()->SetAnterior(1);
        this->getESM()->cambiarEstado("Pintura");
    }

    auto botones = em.getEntitiesByType(EntityType::BUTTON);


    for (auto &boton : botones)
    {
        motorRaylib.IsMouseOver(boton);
        auto &botonCMP = em.buttons.get(boton.button_key);
        if (botonCMP.isHovered)
        {
            std::cout << "JORGE EL SALVAJE\n";
        }
    }
    // Actualizar sonido
    // soundEngine->update();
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
    motorRaylib.getMotorDeJuego().limpiarPantalla(colorFondo.r, colorFondo.g, colorFondo.b, colorFondo.a);

    motorRaylib.menuRender(em, physics);

    // motorRaylib.DibujarRectangulo(0, 0, 1280, 720, colorFondo);
    

    // Finalizar renderizado
    motorRaylib.acabarEscena();
}

// -----------------------------------------------------------------------------
//                             manejarClicBoton()
// -----------------------------------------------------------------------------
// Aquí defines la acción que ocurre cuando se hace clic en cada botón.
void Menu::manejarClicBoton()
{
    
}
