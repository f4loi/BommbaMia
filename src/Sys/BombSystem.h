#ifndef BOMBSYSTEM_H
#define BOMBSYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include "../ENGINES/AlmondSE/FmodSoundEngine.h"
#include "../../Sys/SoundSystem.h"
#include "../utils/Const.h"
#include "../Sys/MapSystem.h"
#include "IAsystem.h"

class BombSystem {
private:
    std::unique_ptr<SoundSystem> soundSystem;
    IASystem* iaSystemPtr;
    EntityManager em;
    
public:
    BombSystem();
    ~BombSystem();
    // Creación de bomba
    void crearBomba(const Entity &jugador, EntityManager &em, MapSystem &mapSystem);

    // Actualización general de bombas: reduce lifetime, explota, etc.
    void updateBombs(EntityManager &em,  float deltaTime, MapSystem &mapSystem);

    // Eliminación de bombas explotadas
    void removeBombs(EntityManager &em, const std::vector<int> &ids);

    //Buscar la celda libre
    void buscarTileLibre(fisicaComponent &fisica, MapSystem &mapSystem);

    //Guarda IASystem como referencia
    void saveIaSystem(IASystem& iaSystem) {
        iaSystemPtr = &iaSystem;
    }
};

#endif