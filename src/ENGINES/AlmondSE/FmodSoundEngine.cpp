#include "FmodSoundEngine.h"
#include "../../utils/json.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

FmodSoundEngine::FmodSoundEngine(EntityManager &entityManager)
    : entityManager(entityManager), system(nullptr), coreSystem(nullptr) {}

FmodSoundEngine::~FmodSoundEngine() {
    shutdown();
}

void FmodSoundEngine::init(const std::string &configFilePath) {
    // Leer el archivo JSON
    std::ifstream configFile(configFilePath);
    if (!configFile.is_open()) {
        throw std::runtime_error("No se pudo abrir el archivo de configuración: " + configFilePath);
    }

    nlohmann::json config;
    configFile >> config;

    // Crear el sistema FMOD
    FMOD_RESULT result = FMOD_Studio_System_Create(&system, FMOD_VERSION);
    if (result != FMOD_OK) {
        throw std::runtime_error("Error al crear el sistema FMOD: " + std::string(FMOD_ErrorString(result)));
    }

    result = FMOD_Studio_System_Initialize(system, 512, FMOD_STUDIO_INIT_NORMAL, FMOD_INIT_NORMAL, nullptr);
    if (result != FMOD_OK) {
        throw std::runtime_error("Error al inicializar FMOD: " + std::string(FMOD_ErrorString(result)));
    }

    FMOD_Studio_System_GetCoreSystem(system, &coreSystem);

    if (config.contains("banks")) {
        for (const auto &bankPath : config["banks"]) {
            loadBank(bankPath.get<std::string>());
        }
    }
}

void FmodSoundEngine::shutdown() {
    for (auto &pair : banks) {
        FMOD_Studio_Bank_Unload(pair.second);
    }
    banks.clear();

    if (system) {
        FMOD_Studio_System_Release(system);
        system = nullptr;
    }
    std::cout << "FMOD system shut down." << std::endl;
}

void FmodSoundEngine::update() {
    if (system) {
        FMOD_Studio_System_Update(system);
    }
}

void FmodSoundEngine::playSound(EntityManager &em, Entity &entity) {
    auto &soundComp = em.sounds.get(entity.sound_key);
    if (!soundComp.isPlaying) {
        FMOD_STUDIO_EVENTDESCRIPTION *eventDescription = nullptr;
        FMOD_RESULT result = FMOD_Studio_System_GetEvent(system, soundComp.eventPath.c_str(), &eventDescription);

        if (result != FMOD_OK || !eventDescription) {
            std::cerr << "Error obteniendo evento: " << soundComp.eventPath << "\n";
            return;
        }

        FMOD_STUDIO_EVENTINSTANCE *eventInstance = nullptr;
        result = FMOD_Studio_EventDescription_CreateInstance(eventDescription, &eventInstance);

        if (result != FMOD_OK || !eventInstance) {
            std::cerr << "Error creando instancia de evento: " << soundComp.eventPath << "\n";
            return;
        }

        FMOD_Studio_EventInstance_Start(eventInstance);
        eventInstances[entity.id] = eventInstance;
        soundComp.isPlaying = true;
    }
}

void FmodSoundEngine::stopSound(EntityManager &em, Entity &entity) {
    auto it = eventInstances.find(entity.id);
    if (it != eventInstances.end()) {
        FMOD_Studio_EventInstance_Stop(it->second, FMOD_STUDIO_STOP_IMMEDIATE);
        FMOD_Studio_EventInstance_Release(it->second);
        eventInstances.erase(it);
    }
}

void FmodSoundEngine::pauseSound(EntityManager &em, Entity &entity, bool pause) {
    auto it = eventInstances.find(entity.id);
    if (it != eventInstances.end()) {
        FMOD_Studio_EventInstance_SetPaused(it->second, pause);
    }
}

void FmodSoundEngine::updateSoundParameters(EntityManager &em, Entity &entity) {
    auto &soundComp = em.sounds.get(entity.sound_key);
    auto it = eventInstances.find(entity.id);
    if (it != eventInstances.end()) {
        for (const auto &param : soundComp.parameters) {
            FMOD_Studio_EventInstance_SetParameterByName(it->second, param.first.c_str(), param.second, false);
        }
    }
}

void FmodSoundEngine::loadBank(const std::string &bankPath) {
    if (banks.find(bankPath) != banks.end()) return;

    FMOD_STUDIO_BANK *bank = nullptr;
    FMOD_RESULT result = FMOD_Studio_System_LoadBankFile(system, bankPath.c_str(), FMOD_STUDIO_LOAD_BANK_NORMAL, &bank);

    if (result == FMOD_OK) {
        banks[bankPath] = bank;
    }
}

void FmodSoundEngine::setBusVolume(const std::string &busPath, float volume) {
    FMOD_STUDIO_BUS *bus = nullptr;
    FMOD_RESULT result = FMOD_Studio_System_GetBus(system, busPath.c_str(), &bus);
    if (result == FMOD_OK) {
        FMOD_Studio_Bus_SetVolume(bus, volume);
    }
}

void FmodSoundEngine::playUnaVez(const std::string &eventPath) {
    FMOD_STUDIO_EVENTDESCRIPTION *eventDescription = nullptr;
    FMOD_RESULT result = FMOD_Studio_System_GetEvent(system, eventPath.c_str(), &eventDescription);
    if (result != FMOD_OK) return;

    FMOD_STUDIO_EVENTINSTANCE *eventInstance = nullptr;
    result = FMOD_Studio_EventDescription_CreateInstance(eventDescription, &eventInstance);
    if (result != FMOD_OK) return;

    FMOD_Studio_EventInstance_Start(eventInstance);
    FMOD_Studio_EventInstance_Release(eventInstance);
}