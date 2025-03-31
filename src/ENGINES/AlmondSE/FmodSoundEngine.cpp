#include "FmodSoundEngine.h"
#include "../../utils/json.hpp"
#include <fstream>

FmodSoundEngine::FmodSoundEngine(EntityManager &entityManager)
    : entityManager(entityManager), system(nullptr), coreSystem(nullptr) {}

FmodSoundEngine::~FmodSoundEngine()
{
    shutdown();
}


void FmodSoundEngine::init(const std::string &configFilePath)
{
    // Leer el archivo JSON
    std::ifstream configFile(configFilePath);
    if (!configFile.is_open())
    {
        throw std::runtime_error("No se pudo abrir el archivo de configuración: " + configFilePath);
    }

    nlohmann::json config;
    configFile >> config;

    // Configurar logging si está habilitado
    if (config.contains("logging") && config["logging"].get<bool>())
    {
        FMOD::Debug_Initialize(FMOD_DEBUG_LEVEL_LOG, FMOD_DEBUG_MODE_FILE);
    }

    // Crear el sistema FMOD
    FMOD_RESULT result = FMOD::Studio::System::create(&system);
    if (result != FMOD_OK)
    {
        throw std::runtime_error("Error al crear el sistema FMOD: " + std::string(FMOD_ErrorString(result)));
    }

    result = system->initialize(512, FMOD_STUDIO_INIT_NORMAL, FMOD_INIT_NORMAL, nullptr);
    if (result != FMOD_OK)
    {
        throw std::runtime_error("Error al inicializar el sistema FMOD: " + std::string(FMOD_ErrorString(result)));
    }

    system->getCoreSystem(&coreSystem);

    // Cargar bancos de sonido
    if (config.contains("banks"))
    {
        for (const auto &bankPath : config["banks"])
        {
            loadBank(bankPath.get<std::string>());
        }
    }

}

void FmodSoundEngine::shutdown()
{
    for (auto &pair : banks)
    {
        pair.second->unload();
    }
    banks.clear();

    if (system)
    {
        system->release();
        system = nullptr;
    }

    // std::cout << "FMOD system shut down." << std::endl;
}

void FmodSoundEngine::update()
{
    if (system)
    {
        system->update();
    }
}



void FmodSoundEngine::playSound(EntityManager &em, Entity &entity)
{
    // Obtén el componente de sonido asociado a la entidad
    auto &soundComp = em.sounds.get(entity.sound_key);

    if (!soundComp.isPlaying)
    {
        FMOD::Studio::EventDescription *eventDescription = nullptr;
        FMOD_RESULT result = system->getEvent(soundComp.eventPath.c_str(), &eventDescription);

        if (result != FMOD_OK || !eventDescription)
        {
            std::cerr << "Failed to find event description for: " << soundComp.eventPath
                      << " (FMOD error: " << FMOD_ErrorString(result) << ")\n";
            return;
        }

        // Crear una instancia del evento
        FMOD::Studio::EventInstance *eventInstance = nullptr;
        result = eventDescription->createInstance(&eventInstance);

        if (result != FMOD_OK || !eventInstance)
        {
            std::cerr << "Failed to create event instance for: " << soundComp.eventPath
                      << " (FMOD error: " << FMOD_ErrorString(result) << ")\n";
            return;
        }

        // Configurar volumen y otras propiedades
        eventInstance->setVolume(soundComp.volume);
        // Iniciar reproducción
        result = eventInstance->start();
        if (result != FMOD_OK)
        {
            std::cerr << "Failed to start event instance for: " << soundComp.eventPath
                      << " (FMOD error: " << FMOD_ErrorString(result) << ")\n";
            eventInstance->release();
            return;
        }

        // Guardar la instancia en el soundComponent
        soundComp.eventInstance = eventInstance;
        soundComp.isPlaying = true;

        // Registrar la instancia en el mapa para esta entidad
        eventInstances[entity.id] = eventInstance;
    }
}

void FmodSoundEngine::stopSound(EntityManager &em, Entity &entity)
{
    auto &soundComp = em.sounds.get(entity.sound_key);
    auto it = eventInstances.find(entity.id);
    if (it != eventInstances.end())
    {
        it->second->stop(FMOD_STUDIO_STOP_IMMEDIATE);
        it->second->release();
        eventInstances.erase(it);
        soundComp.isPlaying = false;
    }
}

void FmodSoundEngine::pauseSound(EntityManager &em, Entity &entity, bool pause)
{
    auto it = eventInstances.find(entity.id);
    if (it != eventInstances.end())
    {
        it->second->setPaused(pause);
    }
}

void FmodSoundEngine::updateSoundParameters(EntityManager &em, Entity &entity)
{
    auto &soundComp = em.sounds.get(entity.sound_key);
    auto it = eventInstances.find(entity.id);
    if (it != eventInstances.end())
    {
        for (const auto &param : soundComp.parameters)
        {
            it->second->setParameterByName(param.first.c_str(), param.second);
        }
    }
}



void FmodSoundEngine::loadBank(const std::string &bankPath)
{
    if (banks.find(bankPath) != banks.end())
    {
        std::cerr << "Bank already loaded: " << bankPath << std::endl;
        return;
    }

    FMOD::Studio::Bank *bank = nullptr;
    FMOD_RESULT result = system->loadBankFile(bankPath.c_str(), FMOD_STUDIO_LOAD_BANK_NORMAL, &bank);

    if (result != FMOD_OK || !bank)
    {
        std::cerr << "Error loading bank: " << bankPath << " (FMOD error: " << FMOD_ErrorString(result) << ")\n";
        return;
    }

    banks[bankPath] = bank;
    // std::cout << "Bank loaded: " << bankPath << std::endl;
}


void FmodSoundEngine::setBusVolume(const std::string &busPath, float volume)
{
    FMOD::Studio::Bus *bus = nullptr;
    FMOD_RESULT result = system->getBus(busPath.c_str(), &bus);

    if (result != FMOD_OK || !bus)
    {
        std::cerr << "Failed to find bus: " << busPath << " (FMOD error: " << FMOD_ErrorString(result) << ")\n";
        return;
    }

    bus->setVolume(volume);
}


void FmodSoundEngine::playUnaVez(const std::string &eventPath) {
    if (!system) {
        std::cerr << "FMOD System is not initialized." << std::endl;
        return;
    }

    // Obtener la descripción del evento
    FMOD::Studio::EventDescription *eventDescription = nullptr;
    FMOD_RESULT result = system->getEvent(eventPath.c_str(), &eventDescription);
    if (result != FMOD_OK || !eventDescription) {
        std::cerr << "Failed to find event description for: " << eventPath
                  << " (FMOD error: " << FMOD_ErrorString(result) << ")\n";
        return;
    }

    // Crear una instancia del evento
    FMOD::Studio::EventInstance *eventInstance = nullptr;
    result = eventDescription->createInstance(&eventInstance);
    if (result != FMOD_OK || !eventInstance) {
        std::cerr << "Failed to create event instance for: " << eventPath
                  << " (FMOD error: " << FMOD_ErrorString(result) << ")\n";
        return;
    }

    // Reproducir el evento
    result = eventInstance->start();
    if (result != FMOD_OK) {
        std::cerr << "Failed to start event instance for: " << eventPath
                  << " (FMOD error: " << FMOD_ErrorString(result) << ")\n";
        eventInstance->release(); // Liberar la instancia en caso de error
        return;
    }

    // Liberar la instancia automáticamente después de reproducirla
    result = eventInstance->release();
    if (result != FMOD_OK) {
        std::cerr << "Failed to release event instance for: " << eventPath
                  << " (FMOD error: " << FMOD_ErrorString(result) << ")\n";
    }
}
