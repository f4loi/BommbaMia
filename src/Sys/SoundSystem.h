#pragma once

#include <memory>
#include "../../AlmondGE/EntityManager.h"
#include "../ENGINES/AlmondSE/AlmondSE.h" // Ajusta la ruta si es necesario
#include "../ENGINES/AlmondSE/FmodSoundEngine.h" // Asegúrate de incluir el motor concreto
#include "../../utils/miVector3.h"         // Asegúrate de que este archivo define Vector3

class SoundSystem {
public:
    // Acceso al singleton. La primera vez requiere un EntityManager para inicialización.
    static SoundSystem& getInstance(EntityManager* entityManager = nullptr) {
        static SoundSystem instance(
            std::make_unique<FmodSoundEngine>(*entityManager), entityManager
        );
        return instance;
    }

    // Elimina constructor/operador de copia y movimiento
    SoundSystem(const SoundSystem&) = delete;
    SoundSystem& operator=(const SoundSystem&) = delete;
    SoundSystem(SoundSystem&&) = delete;
    SoundSystem& operator=(SoundSystem&&) = delete;

    // Inicialización explícita (solo debes llamarla una vez)
    void init(const std::string& configFilePath);

    void update();

    void playSound(Entity& entity);
    void stopSound(EntityManager& em, Entity& entity);
    void pauseSound(Entity& entity, bool pause);

    void updateListener(const MiVector3& position, const MiVector3& forward, const MiVector3& up);

    void loadBank(const std::string& bankPath);
    void unloadBank(const std::string& bankPath);
    void loadBanksForScene(const std::string& sceneName, const std::string& jsonPath);
    void unloadBanksForScene(const std::string& sceneName, const std::string& jsonPath);
    void loadAllBanks(const std::string& jsonPath);
    void unloadAllBanks();

    void stopAllSounds(EntityManager& em);
    void stopSoundById(EntityManager& em, int entityId);

    void playMusicaFondo(EntityManager& em, Entity& entity);
    void playSoundEffect(EntityManager& em, Entity& entity);

    void setBusVolume(const std::string& busName, float volume);

private:
    // Constructor privado
    SoundSystem(std::unique_ptr<AlmondSE> engine, EntityManager* entityManager);
    ~SoundSystem();

    std::unique_ptr<AlmondSE> engine;
    EntityManager* entityManager;
};
