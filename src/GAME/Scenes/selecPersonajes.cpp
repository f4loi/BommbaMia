#include <iostream>
#include "selecPersonajes.h"
#include "../AlmondGE/EntityManager.h"
#include "../../ENGINES/AlmondSE/FmodSoundEngine.h"

SelecPersonajes::SelecPersonajes()
{
    // Se crea la implementación concreta del motor de sonido (FmodSoundEngine) usando el EntityManager de esta escena.
    soundSystem = std::make_unique<SoundSystem>(
        std::make_unique<FmodSoundEngine>(em),
        &em);
}


SelecPersonajes::~SelecPersonajes() {}


void SelecPersonajes::iniciarSelecPersonajes()
{
    cargarBancosSonido();
    iniciarBotones();
}

void SelecPersonajes::iniciarBotones()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");

    Entity &jugador1 = em.createEntity(EntityType::BUTTON);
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
        1, 136, 108, 200, 100, "assets/sprites/opciones.png", "assets/sprites/opcionesHover.png", "assets/sprites/opciones.png", false};
    em.createEntityComponents(jugador1, fisicaBoton, renderBoton, powerBloqueBoton, soundBoton, bombaBoton, botontieneBT, buttonBoton);

    Entity &jugador2 = em.createEntity(EntityType::BUTTON);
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
    // Agrega el evento al componente
    soundBoton2.addSoundEvent(se3);
    powerUpComponent powerBloqueBoton2{};
    bombaComponent bombaBoton2{};
    iaComponent botontieneBT2{false};
    buttonComponent buttonBoton2{
        2, 548, 108, 200, 100, "assets/sprites/opciones.png", "assets/sprites/opcionesHover.png", "assets/sprites/opciones.png", false};
    em.createEntityComponents(jugador2, fisicaBoton2, renderBoton2, powerBloqueBoton2, soundBoton2, bombaBoton2, botontieneBT2, buttonBoton2);
}

void SelecPersonajes::bucleSelecPersonajesRender()
{

}

void SelecPersonajes::bucleSelecPersonajesUpdate()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    manejarClicBoton();
}


void SelecPersonajes::manejarClicBoton()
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
                if (botonCMP.id == 1)
                {
                    numPlayers = 2;
                }
            }
        }
        else
        {
            isButtonPressed = false; // Reiniciar la variable si no está presionado
        }
    }
}