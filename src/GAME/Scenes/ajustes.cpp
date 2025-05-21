#include "ajustes.h"
#include <print>
#include "../AlmondGE/EntityManager.h"
#include "../../ENGINES/AlmondSE/FmodSoundEngine.h"

Ajustes::Ajustes()
{
}

Ajustes::~Ajustes()
{
}

void Ajustes::iniciarAjustes()
{
    Entity &salir = em.createEntity(EntityType::BUTTON);
    fisicaComponent fisicaBoton3{};
    MiColor colorPersonalizado4(0, 0, 0, 0);
    renderComponent renderBoton3{0, colorPersonalizado4};
    soundComponent soundBoton3;
    SoundEvent se4;
    se4.eventPath = "event:/PowerUps/RecogerItem"; // Ruta del evento
    se4.soundId = 1; // ID del sonido
    soundBoton3.addSoundEvent(se4);
    powerUpComponent powerBloqueBoton3{};
    bombaComponent bombaBoton3{};
    iaComponent botontieneBT3{false};
    buttonComponent buttonBoton3{
        1, 0, 570, 200, 100, "assets/sprites/salir.png", "assets/sprites/salirHover.png", "assets/sprites/salir.png", false};
    em.createEntityComponents(salir, fisicaBoton3, renderBoton3, powerBloqueBoton3, soundBoton3, bombaBoton3, botontieneBT3, buttonBoton3);

    Entity &subirVol = em.createEntity(EntityType::BUTTON);
    fisicaComponent fisicaBoton4{};
    MiColor colorPersonalizado5(0, 0, 0, 0);
    renderComponent renderBoton4{0, colorPersonalizado5};
    soundComponent soundBoton4;
    SoundEvent se5;
    se5.eventPath = "event:/PowerUps/RecogerItem"; // Ruta del evento
    se5.soundId = 2; // ID del sonido
    soundBoton4.addSoundEvent(se5);
    powerUpComponent powerBloqueBoton4{};
    bombaComponent bombaBoton4{};
    iaComponent botontieneBT4{false};
    buttonComponent buttonBoton4{
        2, 0, 340, 200, 100, "assets/sprites/opciones.png", "assets/sprites/opcionesHover.png", "assets/sprites/opciones.png", false};
    em.createEntityComponents(subirVol, fisicaBoton4, renderBoton4, powerBloqueBoton4, soundBoton4, bombaBoton4, botontieneBT4, buttonBoton4);

    Entity &bajarVol = em.createEntity(EntityType::BUTTON);
    fisicaComponent fisicaBoton5{};
    MiColor colorPersonalizado6(0, 0, 0, 0);
    renderComponent renderBoton5{0, colorPersonalizado6};
    soundComponent soundBoton5;
    SoundEvent se6;
    se6.eventPath = "event:/PowerUps/RecogerItem"; // Ruta del evento
    se6.soundId = 3; // ID del sonido
    soundBoton5.addSoundEvent(se6);
    powerUpComponent powerBloqueBoton5{};
    bombaComponent bombaBoton5{};
    iaComponent botontieneBT5{false};
    buttonComponent buttonBoton5{
        3, 0, 455, 200, 100, "assets/sprites/gameOver.png", "assets/sprites/gameOverHover.png", "assets/sprites/gameOver.png", false};
    em.createEntityComponents(bajarVol, fisicaBoton5, renderBoton5, powerBloqueBoton5, soundBoton5, bombaBoton5, botontieneBT5, buttonBoton5);

    Entity &subirVol2 = em.createEntity(EntityType::BUTTON);
    fisicaComponent fisicaBoton6{};
    MiColor colorPersonalizado7(0, 0, 0, 0);
    renderComponent renderBoton6{0, colorPersonalizado7};
    soundComponent soundBoton6;
    SoundEvent se7;
    se7.eventPath = "event:/PowerUps/RecogerItem"; // Ruta del evento
    se7.soundId = 4; // ID del sonido
    soundBoton6.addSoundEvent(se7);
    powerUpComponent powerBloqueBoton6{};
    bombaComponent bombaBoton6{};
    iaComponent botontieneBT6{false};
    buttonComponent buttonBoton6{
        4, 0, 340, 200, 100, "assets/sprites/subirVolumen.png", "assets/sprites/subirVolumenHover.png", "assets/sprites/subirVolumen.png", false};
    em.createEntityComponents(subirVol2, fisicaBoton6, renderBoton6, powerBloqueBoton6, soundBoton6, bombaBoton6, botontieneBT6, buttonBoton6);

    Entity &bajarVol2 = em.createEntity(EntityType::BUTTON);
    fisicaComponent fisicaBoton7{};
    MiColor colorPersonalizado8(0, 0, 0, 0);
    renderComponent renderBoton7{0, colorPersonalizado8};
    soundComponent soundBoton7;
    SoundEvent se8;
    se8.eventPath = "event:/PowerUps/RecogerItem"; // Ruta del evento
    se8.soundId = 5; // ID del sonido
    soundBoton7.addSoundEvent(se8);
    powerUpComponent powerBloqueBoton7{};
    bombaComponent bombaBoton7{};
    iaComponent botontieneBT7{false};
    buttonComponent buttonBoton7{
        5, 0, 455, 200, 100, "assets/sprites/bajarVolumen.png", "assets/sprites/bajarVolumenHover.png", "assets/sprites/bajarVolumen.png", false};
    em.createEntityComponents(bajarVol2, fisicaBoton7, renderBoton7, powerBloqueBoton7, soundBoton7, bombaBoton7, botontieneBT7, buttonBoton7);
}

void Ajustes::bucleAjustesUpdate()
{
    manejarClicBoton();
    SoundSystem::getInstance().update();
}

void Ajustes::bucleAjustesRender()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia"); // coge la instancia unica del motor

    // Comienza una nueva escena para renderizar
    motorRaylib.empezarEscena();

    // Llamadas a funciones de ajuste de volumen
    motorRaylib.opcionesRender(em, physics);

    // Finaliza la escena
    motorRaylib.acabarEscena();
}

void Ajustes::volumenMusica()
{
    SoundSystem::getInstance();
}

void Ajustes::volumenSFX()
{
}

void Ajustes::manejarClicBoton()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    auto botones = em.getEntitiesByType(EntityType::BUTTON);

    for (auto &boton : botones)
    {
        auto &botonCMP = em.buttons.get(boton.button_key);

        botonCMP.isHovered = motorRaylib.IsMouseOver(botonCMP.x, botonCMP.y, botonCMP.ancho, botonCMP.largo, botonCMP.pathSprite);

        if (botonCMP.isHovered)
        {
            botonCMP.pathSprite = botonCMP.pathHovered;

            // Solo permitimos el clic si se ha soltado el botón desde el último clic
            if (motorRaylib.BotonMousePresionado(GLFW_MOUSE_BUTTON_LEFT) && mouseReleased)
            {
                mouseReleased = false;

                if (botonCMP.id == 1)
                {
                    this->getESM()->SetAnterior(1);
                    this->getESM()->cambiarEstado("Menu");
                }
                else if (botonCMP.id == 2)
                {
                    valor_musica += 0.05f;

                    
                    if (valor_musica > 1.0f)
                        valor_musica = 1.0f;
                
                    // Aplicar nuevo volumen
                    SoundSystem::getInstance().setBusVolume("bus:/Music", valor_musica);
                }
                else if (botonCMP.id == 3)
                {
                    valor_musica -= 0.05f;

                    if (valor_musica < 0.0f)
                        valor_musica = 0.0f;

                    // Aplicar nuevo volumen
                    SoundSystem::getInstance().setBusVolume("bus:/Music", valor_musica);
                }
            }
        }
        else
        {
            botonCMP.pathSprite = botonCMP.auxiliarArenderear;
        }
    }

    // Si el ratón ya no está presionado, permitimos un nuevo clic
    if (!motorRaylib.BotonMousePresionado(GLFW_MOUSE_BUTTON_LEFT))
    {
        mouseReleased = true;
    }
}