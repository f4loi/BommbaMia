#include "SoundSystem.h"

// Constructor: almacena los punteros al motor de sonido y al EntityManager.
SoundSystem::SoundSystem(AlmondSE* engine, EntityManager* entityManager)
    : engine(engine), entityManager(entityManager) {}

SoundSystem::~SoundSystem() {
    // Aquí podrías liberar recursos propios del SoundSystem si fuera necesario.
}

void SoundSystem::update(float deltaTime) {
    // Obtenemos todas las entidades del EntityManager.
    auto entities = entityManager->getEntities();
    
    // Iteramos sobre cada entidad y actualizamos aquellas que tengan un soundComponent.
    // Se asume que un soundComponent es válido si entity.sound_key es distinto de -1.
    for (auto &entity : entities) {
        if (entity.sound_key.id != -1) {  // Ajusta la condición según la definición de un soundComponent válido.
            engine->updateSoundParameters(*entityManager, entity);
        }
    }

    // Llama a la actualización del motor de sonido para procesar internamente todas las actualizaciones.
    engine->update();
}

void SoundSystem::playSound(Entity &entity) {
    engine->playSound(*entityManager, entity);
}

void SoundSystem::stopSound(Entity &entity) {
    engine->stopSound(*entityManager, entity);
}

void SoundSystem::pauseSound(Entity &entity, bool pause) {
    engine->pauseSound(*entityManager, entity, pause);
}

void SoundSystem::updateListener(const Vector3 &position, const Vector3 &forward, const Vector3 &up) {
    // Este método es un placeholder para actualizar la posición y orientación del listener.
    // Si decides extender AlmondSE (y su implementación) para actualizar el listener,
    // aquí podrías delegar esa llamada, por ejemplo:
    //
    // engine->updateListener(position, forward, up);
    //
    // O bien, implementar la lógica directamente si el motor lo permite.
}
