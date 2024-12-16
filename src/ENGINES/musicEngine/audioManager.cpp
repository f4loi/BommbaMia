#include "audioManager.h"

AudioSystem::AudioSystem(EntityManager &entityManager)
    : entityManager(entityManager), system(nullptr), coreSystem(nullptr), bankManager(nullptr) {}

AudioSystem::~AudioSystem()
{
    shutdown();
}

void AudioSystem::init()
{
    // Inicializa los logs de FMOD
    FMOD::Debug_Initialize(FMOD_DEBUG_LEVEL_LOG, FMOD_DEBUG_MODE_FILE);

    // Crear el sistema FMOD
    FMOD_RESULT result = FMOD::Studio::System::create(&system);
    if (result != FMOD_OK)
    {
        std::cerr << "FMOD error: " << FMOD_ErrorString(result) << std::endl;
        exit(-1);
    }

    result = system->initialize(512, FMOD_STUDIO_INIT_NORMAL, FMOD_INIT_NORMAL, nullptr);
    if (result != FMOD_OK)
    {
        std::cerr << "FMOD error: " << FMOD_ErrorString(result) << std::endl;
        exit(-1);
    }

    system->getCoreSystem(&coreSystem);

    // Inicializar el administrador de bancos
    bankManager = new BankManager(system);
}

void AudioSystem::loadBank(const std::string &bankPath)
{
    if (bankManager)
    {
        bankManager->loadBank(bankPath);
    }
    else
    {
        std::cerr << "BankManager not initialized!" << std::endl;
    }
}
void AudioSystem::unloadBank(const std::string &bankPath)
{
    if (bankManager)
    {
        bankManager->unloadBank(bankPath);
    }
}

void AudioSystem::playEvent(const std::string &eventPath)
{
    if (!bankManager)
    {
        std::cerr << "BankManager not initialized!" << std::endl;
        return;
    }

    FMOD::Studio::EventDescription *eventDescription = bankManager->getEvent(eventPath);
    if (!eventDescription)
    {
        std::cerr << "Event not found: " << eventPath << std::endl;
        return;
    }

    FMOD::Studio::EventInstance *eventInstance = nullptr;
    FMOD_RESULT result = eventDescription->createInstance(&eventInstance);
    if (result != FMOD_OK)
    {
        std::cerr << "FMOD error creating instance for event: " << eventPath << " - " << FMOD_ErrorString(result) << std::endl;
        return;
    }

    result = eventInstance->start();
    if (result != FMOD_OK)
    {
        std::cerr << "FMOD error starting event: " << eventPath << " - " << FMOD_ErrorString(result) << std::endl;
    }

    eventInstance->release();
}

void AudioSystem::update()
{
    system->update();
}

void AudioSystem::shutdown()
{
    if (bankManager)
    {
        delete bankManager;
        bankManager = nullptr;
    }

    if (system)
    {
        system->release();
        system = nullptr;
    }
}

