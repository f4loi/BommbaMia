#pragma once

#include "../../AlmondGE/EntityManager.h"
#include <string>

class AlmondSE {
public:
    virtual ~AlmondSE() = default;

    /*
        * Inicializa el motor de sonido
        * configFilePath: Ruta del archivo de configuración
    */
    virtual void init(const std::string &configFilePath) = 0; 

    /*
        * Detiene el motor de sonido
    */
    virtual void shutdown() = 0; 

    /*
        * Hace sonar el sonido asociado a la entidad
        * em: EntityManager
        * entity: Entidad que contiene el sonido
    */                            
    virtual void playSound(EntityManager &em, Entity &entity) = 0;

    /*
        * Detiene el sonido asociado a la entidad
        * em: EntityManager
        * entity: Entidad que contiene el sonido
    */
    virtual void stopSound(EntityManager &em, Entity &entity) = 0;  

    /*
        * Pausa o reanuda el sonido asociado a la entidad
        * em: EntityManager
        * entity: Entidad que contiene el sonido
        * pause: True para pausar, false para reanudar
    */
    virtual void pauseSound(EntityManager &em, Entity &entity, bool pause) = 0;

    /*
        * Actualiza los parámetros del sonido asociado a la entidad
        * em: EntityManager
        * entity: Entidad que contiene el sonido
    */ 
    virtual void updateSoundParameters(EntityManager &em, Entity &entity) = 0;  

    /*
        * Establece el volumen de un bus
        * busPath: Ruta del bus
        * volume: Volumen
    */
    virtual void setBusVolume(const std::string &busPath, float volume) = 0;

    virtual void playUnaVez(const std::string &eventPath) = 0;

    
    virtual void loadBanksForScene(const std::string &sceneName, const std::string &jsonPath) = 0;
    virtual void unloadBanksForScene(const std::string &sceneName, const std::string &jsonPath) = 0;
    virtual void loadAllBanks(const std::string &jsonPath) = 0;


    /*
        * Actualiza el motor de sonido
    */
    virtual void update() = 0;                                // Actualizar motor
};
