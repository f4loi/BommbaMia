#include "menu.h"
#include <print>
#include "../AlmondGE/EntityManager.h"

Menu::Menu(std::shared_ptr<AlmondSE> soundEngine)
    : soundEngine(std::move(soundEngine)) {}

Menu::~Menu()
{
}

void Menu::iniciarMenu()
{
    OpcionSeleccionada = 0;
    UltimaOpcion = 2;
    OpcionEnter = 3;

    Entity &clickMenu = em.createEntity(EntityType::SOUND);
    clickMenuEntity = &clickMenu; // Guarda la referencia a la entidad

    fisicaComponent fisicaClickMenu{};
    MiColor colorPersonalizado2(0, 0, 0, 0);
    renderComponent renderClickMenu{0, colorPersonalizado2};
    soundComponent soundClickMenu{
        "event:/PowerUps/RecogerItem", // Ruta del evento
        false,                // Reproducir inmediatamente
        false,                // En bucle
        false,                // Está reproduciendo
        1.0f                  // Volumen predeterminado
    };
    powerUpComponent powerBloqueClickMenu{};
    bombaComponent bombaClickMenu{};
    iaComponent clickMenutieneBT{false};

    em.createEntityComponents(clickMenu, fisicaClickMenu, renderClickMenu, powerBloqueClickMenu, soundClickMenu, bombaClickMenu, clickMenutieneBT);
}

void Menu::bucleMenuUpdate()
{
    //vuelvo a crear el entity si estamos en esta pestaña y ya lo habiamos eliminado
    if(clickMenuEntity == nullptr){
    Entity &clickMenu = em.createEntity(EntityType::SOUND);
    clickMenuEntity = &clickMenu; // Guarda la referencia a la entidad

    fisicaComponent fisicaClickMenu{};
    MiColor colorPersonalizado2(0, 0, 0, 0);
    renderComponent renderClickMenu{0, colorPersonalizado2};
    soundComponent soundClickMenu{
        "event:/PowerUps/RecogerItem", // Ruta del evento
        false,                // Reproducir inmediatamente
        false,                // En bucle
        false,                // Está reproduciendo
        1.0f                  // Volumen predeterminado
    };
    powerUpComponent powerBloqueClickMenu{};
    bombaComponent bombaClickMenu{};
    iaComponent clickMenutieneBT{false};

    em.createEntityComponents(clickMenu, fisicaClickMenu, renderClickMenu, powerBloqueClickMenu, soundClickMenu, bombaClickMenu, clickMenutieneBT);
    }

    if (IsKeyPressed(KEY_UP))
    {   
        auto &soundComp = em.sounds.get(clickMenuEntity->sound_key); // Obtén el componente de sonido
        soundComp.isPlaying = false; // Reinicia el estado de reproducción
        soundEngine->playSound(em, *clickMenuEntity); // Usa la entidad guardada
        if (OpcionSeleccionada == UltimaOpcion)
        {
            OpcionSeleccionada = 0;
        }
        else
        {
            OpcionSeleccionada++;
        }
    }

    if (IsKeyPressed(KEY_DOWN))
    {   
        auto &soundComp = em.sounds.get(clickMenuEntity->sound_key); // Obtén el componente de sonido
        soundComp.isPlaying = false; // Reinicia el estado de reproducción
        soundEngine->playSound(em, *clickMenuEntity); // Usa la entidad guardada
        if (OpcionSeleccionada == 0)
        {
            OpcionSeleccionada = UltimaOpcion;
        }
        else
        {
            OpcionSeleccionada--;
        }
        
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        if (OpcionSeleccionada == 0)
        {
            OpcionEnter = 0;
            em.eraseEntity(clickMenuEntity->getId()); // Borra la entidad al cambiar de escena
            clickMenuEntity = nullptr;
            this->getESM()->SetAnterior(0);
            this->getESM()->cambiarEstado("Juego");
        }
        else if (OpcionSeleccionada == 1)
        {
            ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
            motorRaylib.closeMotor();
        }
         else if (OpcionSeleccionada == 2)
        {
            OpcionEnter = 2;
            this->getESM()->SetAnterior(0);
            this->getESM()->cambiarEstado("Ajustes");
        }
    }

    soundEngine->update();
}

void Menu::bucleMenuRender()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia"); // coge la instancia unica del motor
    // Comienza una nueva escena para renderizar
    motorRaylib.empezarEscena();

    motorRaylib.menuRender(OpcionSeleccionada);

    // Finaliza la escena
    motorRaylib.acabarEscena();
}