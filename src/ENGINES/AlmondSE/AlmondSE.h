#pragma once

#include "../../AlmondGE/EntityManager.h"
#include <string>

class AlmondSE {
public:
    virtual ~AlmondSE() = default;

    virtual void init(const std::string &configFilePath) = 0; // Inicializar motor
    virtual void shutdown() = 0;                             // Apagar motor
    virtual void playSound(EntityManager &em, Entity &entity) = 0;  // Reproducir sonido
    virtual void stopSound(EntityManager &em, Entity &entity) = 0;  // Detener sonido
    virtual void pauseSound(EntityManager &em, Entity &entity, bool pause) = 0; // Pausar sonido
    virtual void updateSoundParameters(EntityManager &em, Entity &entity) = 0;  // Actualizar parámetros
    virtual void setBusVolume(const std::string &busPath, float volume) = 0;
    virtual void updateListenerAttributes(const float position[3], const float forward[3], const float up[3]) = 0; // Punto de escucha
    virtual void update() = 0;                                // Actualizar motor
};
