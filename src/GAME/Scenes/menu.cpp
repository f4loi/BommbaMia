#include "menu.h"
#include <iostream> // Para depuración
#include "../AlmondGE/EntityManager.h"
#include "../../ENGINES/AlmondSE/FmodSoundEngine.h"

// Constructor y destructor
Menu::Menu()
    : physics()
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

    Entity &clasico = em.createEntity(EntityType::BUTTON);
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
        1, 100, 100, 200, 100, "assets/sprites/clasico.png", "assets/sprites/clasicoHover.png", "assets/sprites/clasico.png", false};
    em.createEntityComponents(clasico, fisicaBoton, renderBoton, powerBloqueBoton, soundBoton, bombaBoton, botontieneBT, buttonBoton);

    Entity &pintura = em.createEntity(EntityType::BUTTON);
    fisicaComponent fisicaBoton2{};
    MiColor colorPersonalizado3(0, 0, 0, 0);
    renderComponent renderBoton2{0, colorPersonalizado3};
    soundComponent soundBoton2;
    SoundEvent se3;
    se3.eventPath = "event:/PowerUps/RecogerItem"; // Ruta del evento
    se3.playOnce = false;                          // No reproducir solo una vez (se puede ajustar)
    se3.looping = false;                           // No en bucle
    se3.isPlaying = false;                         // No está reproduciéndose inicialmente
    se3.volume = 1.0f;                             // Volumen predeterminado
    soundBoton2.addSoundEvent(se3);
    powerUpComponent powerBloqueBoton2{};
    bombaComponent bombaBoton2{};
    iaComponent botontieneBT2{false};
    buttonComponent buttonBoton2{
        2, 100, 300, 200, 100, "assets/sprites/pintura.png", "assets/sprites/pinturaHover.png", "assets/sprites/pintura.png", false};
    em.createEntityComponents(pintura, fisicaBoton2, renderBoton2, powerBloqueBoton2, soundBoton2, bombaBoton2, botontieneBT2, buttonBoton2);
}
// -----------------------------------------------------------------------------
//                               bucleMenuUpdate()
// -----------------------------------------------------------------------------
// Se encarga de actualizar la lógica del menú (eventos de los botones, etc.)
void Menu::bucleMenuUpdate()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");

    // Cambiar de estado al presionar la tecla 'P'
    if (glfwGetKey(motorRaylib.getMotorDeJuego().getWindow(), GLFW_KEY_P) == GLFW_PRESS)
    {
        this->getESM()->SetAnterior(1);
        this->getESM()->cambiarEstado("Pintura");
    }
    manejarClicBoton();

    // Actualizar sonido (si lo tienes)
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

    // Finalizar renderizado
    motorRaylib.acabarEscena();
}

// -----------------------------------------------------------------------------
//                             manejarClicBoton()
// -----------------------------------------------------------------------------
// Aquí defines la acción que ocurre cuando se hace clic en cada botón.
void Menu::manejarClicBoton()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    // Obtener todos los botones
    auto botones = em.getEntitiesByType(EntityType::BUTTON);

    for (auto &boton : botones)
    {
        auto &botonCMP = em.buttons.get(boton.button_key);

        // Verificar si el ratón está sobre el botón
        botonCMP.isHovered = motorRaylib.IsMouseOver(botonCMP.x, botonCMP.y, botonCMP.ancho, botonCMP.largo, botonCMP.pathSprite);

        static bool isButtonPressed = false; // Solo se establece una vez por clic

        if (botonCMP.isHovered)
        {

            botonCMP.pathSprite = botonCMP.pathHovered;
            // Si el botón es presionado y aún no se ha registrado como presionado
            if (motorRaylib.BotonMousePresionado(GLFW_MOUSE_BUTTON_LEFT) && !isButtonPressed)
            {
                isButtonPressed = true; // Marcar que el botón ha sido presionado
                std::cout << "Botón clicado\n";
                if (botonCMP.id = 1)
                {
                    this->getESM()->SetAnterior(1);
                    this->getESM()->cambiarEstado("Juego");
                }
                if (botonCMP.id = 2)
                {
                    this->getESM()->SetAnterior(1);
                    this->getESM()->cambiarEstado("Pintura");
                }

                // Ejecutar la acción del botón, por ejemplo, cambiar el estado
                // Agregar lógica específica para cada botón, si es necesario.
            }

            // Si el botón no está siendo presionado, restablecer el estado
            if (!motorRaylib.BotonMousePresionado(GLFW_MOUSE_BUTTON_LEFT))
            {
                isButtonPressed = false;
            }
        }
        else
        {
            botonCMP.pathSprite = botonCMP.auxiliarArenderear;
        }
    }
}
