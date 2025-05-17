#pragma once

#include <memory>
#include "../../AlmondGE/EntityManager.h"
#include "../ENGINES/AlmondSE/AlmondSE.h" // Ajusta la ruta si es necesario
#include "../../utils/miVector3.h"         // Asegúrate de que este archivo define Vector3

class SoundSystem {
public:
    // Constructor: recibe un unique_ptr a AlmondSE (por ejemplo, FmodSoundEngine) y un puntero al EntityManager.
    SoundSystem(std::unique_ptr<AlmondSE> engine, EntityManager* entityManager);
    ~SoundSystem();

    void init(const std::string &configFilePath);
    // Actualiza el sistema de sonido cada frame.
    void update();

    // Reproduce el sonido asociado a una entidad.
    void playSound(Entity &entity);

    // Detiene el sonido asociado a una entidad.
    void stopSound(EntityManager &em,Entity &entity);

    // Pausa o reanuda el sonido asociado a una entidad.
    void pauseSound(Entity &entity, bool pause);

    // Actualiza la posición y orientación del listener.
    void updateListener(const MiVector3 &position, const MiVector3 &forward, const MiVector3 &up);
    void loadBank(const std::string &bankPath);
    void unloadBank(const std::string &bankPath);
    void loadBanksForScene(const std::string &sceneName, const std::string &jsonPath);
    void unloadBanksForScene(const std::string &sceneName, const std::string &jsonPath);
    void loadAllBanks(const std::string &jsonPath);
    void unloadAllBanks();
    void stopAllSounds(EntityManager &em);
    void stopSoundById(EntityManager &em, int entityId);
    void playMusicaFondo(EntityManager &em, Entity &entity);
    void playSoundEffect(EntityManager &em, Entity &entity);

private:
    std::unique_ptr<AlmondSE> engine;
    EntityManager* entityManager;
};
