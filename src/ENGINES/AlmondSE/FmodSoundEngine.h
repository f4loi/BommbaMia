#pragma once

#include "AlmondSE.h"
#include "../../AlmondGE/EntityManager.h"
#include <fmod_studio.hpp>
#include <fmod_errors.h>
#include <unordered_map>
#include <string>

class FmodSoundEngine : public AlmondSE
{
public:
    explicit FmodSoundEngine(EntityManager &entityManager);
    ~FmodSoundEngine() override;

    void init(const std::string &configFilePath) override; // Inicializa el motor con un archivo JSON
    void shutdown() override;

    void playSound(EntityManager &em, Entity &entity) override;
    void stopSound(EntityManager &em, Entity &entity) override;
    void pauseSound(EntityManager &em, Entity &entity, bool pause) override;

    void updateSoundParameters(EntityManager &em, Entity &entity) override;
    void updateListenerAttributes(const float position[3], const float forward[3], const float up[3]) override;
    void update() override;

    void loadBank(const std::string &bankPath); // Cargar un banco de sonido

    void setBusVolume(const std::string &busPath, float volume);

private:
    EntityManager &entityManager;
    FMOD::Studio::System *system;
    FMOD::System *coreSystem;

    std::unordered_map<std::string, FMOD::Studio::Bank *> banks;
    std::unordered_map<uint32_t, FMOD::Studio::EventInstance *> eventInstances;
};
