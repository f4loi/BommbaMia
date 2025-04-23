#include <iostream>
#include "selecPersonajes.h"
#include "../AlmondGE/EntityManager.h"
#include "../../ENGINES/AlmondSE/FmodSoundEngine.h"
#include "../../utils/Const.h"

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
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");

    // cargarBancosSonido();
    initPersonajes();
    iniciarBotones();
}

void SelecPersonajes::initPersonajes()
{
    Entity &player = em.createEntity(EntityType::PLAYER);
    fisicaComponent fisicaJugador{
        -10.0f,
        0,
        -10.0f,
    };
    MiColor colorPersonalizado(0, 121, 241, 255);
    renderComponent renderJugador{size, colorPersonalizado};
    powerUpComponent powerBloque{};
    soundComponent soundJugador{};
    bombaComponent bombaJugador{};
    iaComponent playertieneBT{false};
    buttonComponent buttonJugador{};

    em.createEntityComponents(player, fisicaJugador, renderJugador, powerBloque, soundJugador, bombaJugador, playertieneBT, buttonJugador);

    Entity &player2 = em.createEntity(EntityType::PLAYER);
    fisicaComponent fisicaNpc{-2.0f, 0, -10.0f};
    MiColor colorPersonalizado2(230, 41, 55, 255);
    renderComponent renderNpc{size, colorPersonalizado2};
    soundComponent soundNpc{};
    powerUpComponent powerBloqueNpc{};
    bombaComponent bombaNpc{};
    iaComponent npctieneBT{true};

    em.createEntityComponents(player2, fisicaNpc, renderNpc, powerBloqueNpc, soundNpc, bombaNpc, npctieneBT, buttonJugador);

    Entity &npc2 = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc2{2.0f, 0, 22.0f};
    MiColor colorPersonalizadoNPC(230, 41, 55, 255);
    renderComponent renderNpc2{size, colorPersonalizado2};
    soundComponent soundNpc2{};
    powerUpComponent powerBloqueNpc2{};
    bombaComponent bombaNpc2{};
    iaComponent npctieneBT2{true};

    em.createEntityComponents(npc2, fisicaNpc2, renderNpc2, powerBloqueNpc2, soundNpc2, bombaNpc2, npctieneBT2, buttonJugador);

    Entity &npc3 = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc3{26.0f, 0, 2.0f};
    MiColor colorPersonalizadoNPC2(230, 41, 55, 255);
    renderComponent renderNpc3{size, colorPersonalizado2};
    soundComponent soundNpc3{};
    powerUpComponent powerBloqueNpc3{};
    bombaComponent bombaNpc3{};
    iaComponent npctieneBT3{true};

    em.createEntityComponents(npc3, fisicaNpc3, renderNpc3, powerBloqueNpc3, soundNpc3, bombaNpc3, npctieneBT3, buttonJugador);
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
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    motorRaylib.empezarEscena();
    motorRaylib.SeleccionRender(em, physics);
    motorRaylib.acabarEscena();
}

void SelecPersonajes::bucleSelecPersonajesUpdate()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    if (setReset == false)
    {
        motorRaylib.getMotorDeJuego().Reset();
        motorRaylib.initCamara();
        setReset = true;
    }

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
                    auto players = em.getEntitiesByType(EntityType::PLAYER);
                    auto &jugador2 = players[0];
                    auto &jugador2Render = em.renders.get(jugador2.render_key);

                    if (jugador2Render.isRendering == false)
                    {
                        motorRaylib.pintaALosPersonajes(em, physics, jugador2.id);
                        jugador2Render.isRendering = true;
                    }
                    else if (jugador2Render.isRendering == true)
                    {
                        motorRaylib.despintaALosPersonajes(em, physics, jugador2.id);
                        jugador2Render.isRendering = false;
                    }

                    numPlayers = 2;
                }
                else if(botonCMP.id == 2)
                {
                    auto players = em.getEntitiesByType(EntityType::PLAYER);
                    auto &jugador3 = players[1];
                    auto &jugador3Render = em.renders.get(jugador3.render_key);

                    if (jugador3Render.isRendering == false)
                    {
                        motorRaylib.pintaALosPersonajes(em, physics, jugador3.id);
                        jugador3Render.isRendering = true;
                    }
                    else if (jugador3Render.isRendering == true)
                    {
                        motorRaylib.despintaALosPersonajes(em, physics, jugador3.id);
                        jugador3Render.isRendering = false;
                    }

                    numPlayers = 3;
                }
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
