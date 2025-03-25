#include "intro.h"

#include "../../ENGINES/GraphicEngine/GUISprite.h"
#include "../../ENGINES/AlmondSE/FmodSoundEngine.h"

Intro::Intro()
    : alpha(0.0f), fadingIn(true), logoVisible(true), guiManager(), em()
{
    // Se crea la implementación concreta del motor de sonido (FmodSoundEngine) usando el EntityManager de esta escena.
    // soundSystem = std::make_unique<SoundSystem>(
    //     std::make_unique<FmodSoundEngine>(em),
    //     &em);
}

Intro::~Intro()
{
    //soundSystem->unloadBanksForScene("global", "/home/f4loi/Escritorio/ABP/almond_studio_abp24/src/utils/audioConfig.json");
    //soundSystem->unloadBanksForScene("EscenaGameplay", "/home/f4loi/Escritorio/ABP/almond_studio_abp24/src/utils/audioConfig.json");
}

void Intro::iniciarIntro()
{
    //soundSystem->unloadAllBanks();
    //soundSystem->init("/home/f4loi/Escritorio/ABP/almond_studio_abp24/src/utils/audioConfig.json");
    //soundSystem->loadBanksForScene("global", "/home/f4loi/Escritorio/ABP/almond_studio_abp24/src/utils/audioConfig.json");
    //soundSystem->loadBanksForScene("EscenaGameplay", "/home/f4loi/Escritorio/ABP/almond_studio_abp24/src/utils/audioConfig.json");

    Entity &musicaPartida = em.createEntity(EntityType::SOUND);
    fisicaComponent fisicaMusica{};
    MiColor colorPersonalizado3(0, 0, 0, 0);
    renderComponent renderMusica{0, colorPersonalizado3};

    // Nuevo soundComponent que admite múltiples eventos de sonido
    soundComponent soundMusica;
    SoundEvent se;
    se.eventPath = "event:/PowerUps/RecogerItem"; // Ruta del evento
    se.playOnce = false;                          // No reproducir solo una vez (se puede ajustar)
    se.looping = false;                           // No en bucle
    se.isPlaying = false;                         // No está reproduciéndose inicialmente
    se.volume = 1.0f;                             // Volumen predeterminado

    // Agrega el evento al componente
    soundMusica.addSoundEvent(se);

    powerUpComponent powerBloqueMusica{};
    bombaComponent bombaMusica{};
    iaComponent musicatieneBT{false};

    em.createEntityComponents(musicaPartida, fisicaMusica, renderMusica, powerBloqueMusica, soundMusica, bombaMusica, musicatieneBT);
}

void Intro::bucleIntroUpdate()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");

    if (logoVisible)
    {
        if (fadingIn)
        {
            alpha += 0.01f; // Incrementar opacidad
            if (alpha >= 1.0f)
            {
                fadingIn = false;
            }
        }
        else
        {

            alpha -= 0.01f; // Decrementar opacidad
            if (alpha <= 0.0f)
            {
                // Cuando la animación del logo termina, cambiamos a la siguiente etapa
                logoVisible = false;

                // Agregar el sprite del juego al GUIManager
                int logoX = 1280 / 2 - 270;           // Centrado horizontalmente
                int logoY = 720 / 2 - 200;            // Posición vertical
                int logoWidth = 400;                  // Ancho del sprite
                int logoHeight = 200;                 // Alto del sprite
                float logoScale = 1.0f;               // Escala predeterminada
                float logoRotation = 0.0f;            // Sin rotación
                MiColor logoTint(255, 255, 255, 255); // Blanco (sin cambios de color)

                guiManager.AgregarSprite(
                    "assets/sprites/logoMenu.png",   // ID único
                    "assets/sprites/logoMenu.png",   // Nombre de la textura cargada
                    logoX,        // Posición X
                    logoY,        // Posición Y
                    logoWidth,    // Ancho
                    logoHeight,   // Alto
                    motorRaylib,  // Motor gráfico
                    logoScale,    // Escala
                    logoRotation, // Rotación
                    logoTint      // Color
                );
            }
        }
    }
    else
    {
        // Esperar a que el usuario presione Enter para continuar
        if (glfwGetKey(motorRaylib.getMotorDeJuego().getWindow(), GLFW_KEY_ENTER) == GLFW_PRESS)
        {

            //soundSystem->playSound(em.getEntityOfType(EntityType::SOUND));

            //motorRaylib.LiberarTexturas();
            this->getESM()->SetAnterior(2);
            this->getESM()->cambiarEstado("Menu");
        }
    }
    //soundSystem->update(GetFrameTime());
}

void Intro::bucleIntroRender()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    motorRaylib.empezarEscena();

    if (logoVisible)
    {
        // Renderizar el logo inicial con la opacidad ajustada por alpha
        motorRaylib.introRender(alpha);
    }
    else
    {
        MiColor colorFondo(217, 181, 137, 255);
        //ClearBackground({colorFondo.r, colorFondo.g, colorFondo.b, colorFondo.a}); // Fondo personalizado
        motorRaylib.getMotorDeJuego().limpiarPantalla(colorFondo.r, colorFondo.g, colorFondo.b, colorFondo.a);
        // Dibujar el sprite del juego a través del GUIManager
        guiManager.Draw();

        // Mostrar un mensaje para continuar
        //MiColor mensajeColor(0, 0, 0, 255); // Blanco
        //motorRaylib.DibujarTextos("Presiona Enter para continuar", 1280 / 2 - 100, 530, 20, mensajeColor);
    }

    motorRaylib.acabarEscena();
}
bool Intro::isFinished()
{
    return alpha <= 0.0f && !fadingIn;
}