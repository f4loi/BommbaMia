#include "controles.h"
#include "../../ENGINES/AlmondSE/FmodSoundEngine.h"

Controles::Controles()
    : physics()
{
    soundSystem = std::make_unique<SoundSystem>(
        std::make_unique<FmodSoundEngine>(em),
        &em);
}
Controles::~Controles()
{
}

void Controles::iniciarControles()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");

    // ENTIDADES
    Entity &controles = em.createEntity(EntityType::BUTTON);
    fisicaComponent fisicaBoton{};
    MiColor colorPersonalizado(0, 0, 0, 0);
    renderComponent renderBoton{0, colorPersonalizado};
    soundComponent soundBoton;
    SoundEvent se;
    se.eventPath = "event:/PowerUps/RecogerItem"; // Ruta del evento
    se.playOnce = false;                          // No reproducir solo una vez (se puede ajustar)
    se.looping = false;                           // No en bucle
    se.isPlaying = false;                         // No está reproduciéndose inicialmente
    se.volume = 1.0f;                             // Volumen predeterminado
    soundBoton.addSoundEvent(se);
    powerUpComponent powerBloqueBoton{};
    bombaComponent bombaBoton{};
    iaComponent botontieneBT{false};
    buttonComponent buttonBoton{
        1, 1100, 600, 150, 720, "assets/sprites/salir.png", "assets/sprites/salirHover.png", "assets/sprites/salir.png", false};
    em.createEntityComponents(controles, fisicaBoton, renderBoton, powerBloqueBoton, soundBoton, bombaBoton, botontieneBT, buttonBoton);
}

void Controles::bucleControlesUpdate()
{
    manejarClicBoton();
}

void Controles::bucleControlesRender()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    motorRaylib.empezarEscena();
    MiColor colorFondo(242, 205, 136, 255); // #F2CD88
    motorRaylib.getMotorDeJuego().limpiarPantalla(colorFondo.r, colorFondo.g, colorFondo.b, colorFondo.a);
    motorRaylib.controlesRender(em, physics);
    motorRaylib.acabarEscena();
}

void Controles::manejarClicBoton()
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
                    this->getESM()->SetAnterior(1);
                    this->getESM()->cambiarEstado("Menu");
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