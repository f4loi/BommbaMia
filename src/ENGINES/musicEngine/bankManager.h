#ifndef BANK_MANAGER_H
#define BANK_MANAGER_H

#include <fmod_studio.hpp>
#include <fmod_errors.h>
#include <unordered_map>
#include <string>

class BankManager {
public:
    BankManager(FMOD::Studio::System* system);
    ~BankManager();

    void loadBank(const std::string& bankPath);         // Carga un banco de audio
    void unloadBank(const std::string& bankPath);       // Descarga un banco de audio
    FMOD::Studio::EventDescription* getEvent(const std::string& eventPath); // Obtiene un evento de un banco

    void unloadAllBanks();                              // Libera todos los bancos cargados

private:
    FMOD::Studio::System* system;                      // Sistema FMOD Studio
    std::unordered_map<std::string, FMOD::Studio::Bank*> banks; // Almacena los bancos cargados
};

#endif // BANK_MANAGER_H
