#ifndef AUDIO_SYSTEM_H
#define AUDIO_SYSTEM_H

#include "../../AlmondGE/EntityManager.h"
#include <fmod_studio.hpp>
#include <fmod_errors.h>
#include <iostream>
#include "bankManager.h"

class AudioSystem
{
public:
    AudioSystem(EntityManager &entityManager);
    ~AudioSystem();

    void init();                                  // Inicializar FMOD y el administrador de bancos
    void loadBank(const std::string &bankPath);   // Cargar un banco de audio
    void unloadBank(const std::string &bankPath); // Descargar un banco de audio
    void playEvent(const std::string &eventPath); // Reproducir un evento
    void update();
    void shutdown();

private:
    void playSound(Entity &entity, soundComponent &sound);

    EntityManager &entityManager;
    FMOD::Studio::System *system;
    FMOD::System *coreSystem;

    BankManager *bankManager; // Administrador de bancos
};

#endif // AUDIO_SYSTEM_H
