#pragma once

#include "AlmondSE.h"
#include "../../AlmondGE/EntityManager.h"
#include <fmod_studio.h>
#include <fmod_errors.h>
#include <unordered_map>
#include <string>
#include <iostream>

// Macro para verificación de errores FMOD
#define ERR_CHECK(result) \
    if ((result) != FMOD_OK) { \
        std::cerr << "FMOD Error: " << FMOD_ErrorString(result) << std::endl; \
    }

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
    void unloadBank(const std::string &bankPath);
    void loadBanksForScene(const std::string &sceneName, const std::string &jsonPath) override;
    void unloadBanksForScene(const std::string &sceneName, const std::string &jsonPath ) override;
    void loadAllBanks(const std::string &jsonPath);
    void unloadAllBanks();

    void stopAllSounds(EntityManager &em);
    void stopSoundById(EntityManager &em, int entityId);

    void playMusicaFondo(EntityManager &em, Entity &entity);
    void playSoundEffect(EntityManager &em, Entity &entity);

private:
    EntityManager &entityManager;
    FMOD_STUDIO_SYSTEM *system;
    FMOD_SYSTEM *coreSystem;

    std::unordered_map<std::string, FMOD_STUDIO_BANK *> banks;
    std::unordered_map<uint16_t, std::vector<FMOD_STUDIO_EVENTINSTANCE*>> eventInstances;
    // Registro de EventDescriptions para caching
    std::unordered_map<std::string, FMOD_STUDIO_EVENTDESCRIPTION*> eventDescriptionsCache;

    // Función interna para obtener (o cargar) la descripción del evento de forma cacheada.
    FMOD_STUDIO_EVENTDESCRIPTION* getEventDescription(const std::string &eventPath);
};
