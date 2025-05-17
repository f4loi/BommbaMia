#include "SoundSystem.h"

SoundSystem::SoundSystem(std::unique_ptr<AlmondSE> engine, EntityManager *entityManager)
    : engine(std::move(engine)), entityManager(entityManager) {}

SoundSystem::~SoundSystem()
{
    // Llamamos a shutdown para liberar recursos del motor de sonido
    if (engine)
    {
        engine->shutdown();
    }
}

void SoundSystem::init(const std::string &configFilePath)
{
    engine->init(configFilePath);
}

void SoundSystem::update()
{
    // Obtenemos todas las entidades del EntityManager.
    auto entities = entityManager->getEntities();

    // Iteramos sobre cada entidad y actualizamos aquellas que tengan un soundComponent.
    // Se asume que un soundComponent es válido si entity.sound_key.id != -1.
    for (auto &entity : entities)
    {
        if (entity.sound_key.id != -1)
        {
            engine->updateSoundParameters(*entityManager, entity);
        }
    }

    // Llama a la actualización del motor de sonido para procesar internamente todas las actualizaciones.
    engine->update();
}

void SoundSystem::playSound(Entity &entity)
{
    engine->playSound(*entityManager, entity);
}

void SoundSystem::stopSound(EntityManager &em, Entity &entity)
{
    engine->stopSound(em, entity);
}

void SoundSystem::pauseSound(Entity &entity, bool pause)
{
    engine->pauseSound(*entityManager, entity, pause);
}

void SoundSystem::updateListener(const MiVector3 &position, const MiVector3 &forward, const MiVector3 &up)
{
    // Placeholder: si tu motor de sonido admite actualizar el listener, delega la llamada aquí.
    // Ejemplo: engine->updateListener(position, forward, up);
}

// En SoundSystem.h
void SoundSystem::loadBanksForScene(const std::string &sceneName, const std::string &jsonPath)
{
    engine->loadBanksForScene(sceneName, jsonPath);
}
void SoundSystem::unloadBanksForScene(const std::string &sceneName, const std::string &jsonPath)
{
    engine->unloadBanksForScene(sceneName, jsonPath);
}

void SoundSystem::loadAllBanks(const std::string &jsonPath)
{
    engine->loadAllBanks(jsonPath);
}

void SoundSystem::unloadAllBanks()
{
    engine->unloadAllBanks();
}

void SoundSystem::stopAllSounds(EntityManager &em)
{
    engine->stopAllSounds(em);
}

void SoundSystem::stopSoundById(EntityManager &em, int entityId)
{
    engine->stopSoundById(em, entityId);
}

void SoundSystem::playMusicaFondo(EntityManager &em, Entity &entity)
{
    engine->playMusicaFondo(em, entity);
}
void SoundSystem::playSoundEffect(EntityManager &em, Entity &entity)
{
    engine->playSoundEffect(em, entity);
}