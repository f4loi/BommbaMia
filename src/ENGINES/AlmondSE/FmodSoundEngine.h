#pragma once

#include "AlmondSE.h"
#include "../../AlmondGE/EntityManager.h"
#include <fmod_studio.h>
#include <fmod_errors.h>
#include <unordered_map>
#include <string>
#include <iostream>

class FmodSoundEngine : public AlmondSE {
public:
    explicit FmodSoundEngine(EntityManager &entityManager);
    ~FmodSoundEngine() override;

    void init(const std::string &configFilePath) override;
    void shutdown() override;

    void playSound(EntityManager &em, Entity &entity) override;
    void stopSound(EntityManager &em, Entity &entity) override;
    void pauseSound(EntityManager &em, Entity &entity, bool pause) override;

    void updateSoundParameters(EntityManager &em, Entity &entity) override;
    void update() override;

    void loadBank(const std::string &bankPath);

    void setBusVolume(const std::string &busPath, float volume);
    void playUnaVez(const std::string &eventPath);

private:
    EntityManager &entityManager;
    FMOD_STUDIO_SYSTEM *system;
    FMOD_SYSTEM *coreSystem;

    std::unordered_map<std::string, FMOD_STUDIO_BANK *> banks;
    std::unordered_map<uint32_t, FMOD_STUDIO_EVENTINSTANCE *> eventInstances;
};
