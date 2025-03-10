#pragma once

#include "../../AlmondGE/EntityManager.h"
#include "../ENGINES/AlmondSE/AlmondSE.h" // Asegúrate de que este archivo existe o ajusta la ruta correspondiente
#include "../../utils/miVector3.h" // Asegúrate de que este archivo existe o ajusta el tipo correspondiente

class SoundSystem {
    public:
        // Constructor: recibe un puntero al motor de sonido (implementación de AlmondSE)
        // y al EntityManager.
        SoundSystem(AlmondSE* engine, EntityManager* entityManager);
        ~SoundSystem();
    
        // Actualiza el sistema de sonido cada frame.
        // deltaTime se puede usar para animaciones o transiciones en el audio.
        void update(float deltaTime);
    
        // Reproduce el sonido asociado a una entidad.
        void playSound(Entity &entity);
    
        // Detiene el sonido asociado a una entidad.
        void stopSound(Entity &entity);
    
        // Pausa o reanuda el sonido asociado a una entidad.
        void pauseSound(Entity &entity, bool pause);
    
        // Actualiza la posición y orientación del listener (por ejemplo, la cámara o el jugador).
        void updateListener(const Vector3 &position, const Vector3 &forward, const Vector3 &up);
    
    private:
        AlmondSE* engine;
        EntityManager* entityManager;
    };
