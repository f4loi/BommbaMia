#include "bankManager.h"
#include <iostream>

BankManager::BankManager(FMOD::Studio::System *system) : system(system) {}

BankManager::~BankManager()
{
    unloadAllBanks();
}

void BankManager::loadBank(const std::string &bankPath)
{
    if (banks.find(bankPath) != banks.end())
    {
        std::cerr << "Warning: Bank already loaded: " << bankPath << std::endl;
        return;
    }

    FMOD::Studio::Bank *bank = nullptr;
    FMOD_RESULT result = system->loadBankFile(bankPath.c_str(), FMOD_STUDIO_LOAD_BANK_NORMAL, &bank);

    if (result != FMOD_OK)
    {
        std::cerr << "Error loading bank: " << bankPath << " - " << FMOD_ErrorString(result) << std::endl;
        return;
    }

    // Agrega lógica específica para bancos de cadenas
    if (bankPath.find(".strings.bank") != std::string::npos)
    {
        std::cout << "Loaded strings bank: " << bankPath << std::endl;
    }
    else
    {
        std::cout << "Loaded bank: " << bankPath << std::endl;
    }

    // Guardar el banco en el mapa
    banks[bankPath] = bank;

    // Listar los eventos del banco
    int eventCount = 0;
    result = bank->getEventCount(&eventCount);
    if (result != FMOD_OK)
    {
        std::cerr << "Error getting event count: " << FMOD_ErrorString(result) << std::endl;
        return;
    }

    std::cout << "Number of events in bank: " << eventCount << std::endl;

    FMOD::Studio::EventDescription **eventList = new FMOD::Studio::EventDescription *[eventCount];
    result = bank->getEventList(eventList, eventCount, &eventCount);
    if (result != FMOD_OK)
    {
        std::cerr << "Error getting event list: " << FMOD_ErrorString(result) << std::endl;
        delete[] eventList;
        return;
    }

    for (int i = 0; i < eventCount; ++i)
    {
        char path[256];
        result = eventList[i]->getPath(path, sizeof(path), nullptr);
        if (result == FMOD_OK)
        {
            std::cout << "Event " << i + 1 << ": " << path << std::endl;
        }
        else
        {
            std::cerr << "Error getting path for event " << i + 1 << ": " << FMOD_ErrorString(result) << std::endl;
        }
    }

    delete[] eventList;
}

void BankManager::unloadBank(const std::string &bankPath)
{
    auto it = banks.find(bankPath);
    if (it == banks.end())
    {
        std::cerr << "Warning: Bank not found: " << bankPath << std::endl;
        return;
    }

    it->second->unload();
    banks.erase(it);
    std::cout << "Bank unloaded: " << bankPath << std::endl;
}

FMOD::Studio::EventDescription *BankManager::getEvent(const std::string &eventPath)
{
    FMOD::Studio::EventDescription *eventDescription = nullptr;
    FMOD_RESULT result = system->getEvent(eventPath.c_str(), &eventDescription);
    if (result != FMOD_OK)
    {
        std::cerr << "Error getting event: " << eventPath << " - " << FMOD_ErrorString(result) << std::endl;
        return nullptr;
    }

    return eventDescription;
}

void BankManager::unloadAllBanks()
{
    for (auto &pair : banks)
    {
        pair.second->unload();
    }
    banks.clear();
    std::cout << "All banks unloaded." << std::endl;
}
