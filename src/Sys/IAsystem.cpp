#include "IAsystem.h"
#include <iostream>
// #include "../utils/bt.h"
#include "../utils/utility.h"
#include "../utils/Const.h"
#include <chrono>

constexpr int K_rondas = 5;
constexpr float K_speed = 0.10f;

// Inicializa el grafo con nodos y conexiones
void IASystem::init(const std::vector<std::vector<int>>& mapSystem) {
    //limpio los nodos siempre antes de inicializar, para que no haya nada en el reser etc...
    grafo.limpiarNodos(); // Limpia el grafo, incluso si ya está vacío
    grafo.inicializar(mapSystem); // Llama al método `inicializar` del grafo para crear nodos y conexiones
    filas = mapSystem.size();
    columnas = mapSystem[0].size();

}

// Agrega un nodo al grafo
Nodo *IASystem::agregarNodo(int x, int y) {
    auto nodo = grafo.crearNodo(grafo.getLastNodoId() + 1, x, y);
    grafo.instalarNodo(x,y);
    agregarNodoANido(x, y);

    return nodo;
}

void IASystem::agregarNodoANido(int x, int y) {
    auto nodo = grafo.getNodoByPos(x,y);
    grafo.integrarNodoInNido(*nodo);
}

// Agrega una conexión entre dos nodos en el grafo
void IASystem::agregarConexion(int idDesde, int idHacia, double coste) {
    Nodo *nodoDesde = grafo.getNodoById(idDesde);
    Nodo *nodoHacia = grafo.getNodoById(idHacia);

    if (!nodoDesde || !nodoHacia)
    {
        throw std::runtime_error("Los nodos especificados no existen.");
    }

    nodoDesde->addConexion(nodoHacia, coste);
}

// Obtiene un nodo por su ID
Nodo *IASystem::obtenerNodoPorId(int id) const {
    return grafo.getNodoById(id);
}
/*
    Inicializa los componenetes de la IA respectivos a los nodos del Utility Behavior
    INPUTS -> EntityManager y la entidad
    OUTPUT -> Ninguno
*/
void IASystem::crearUtility(EntityManager& em, Entity& entidad){
    
    auto &iaComponent = em.ia.get(entidad.ia_key);

    iaComponent.root            = std::make_shared<Root>();

    iaComponent.Huir            = std::make_shared<Huir>();
    iaComponent.Camino          = std::make_shared<Camino>();
    iaComponent.Wait            = std::make_shared<Wait>();
    iaComponent.Atacar          = std::make_shared<Atacar>();
    iaComponent.RecogerPowerup  = std::make_shared<RecogerPowerup>();

    iaComponent.moverNPCAtacar        = std::make_shared<MoverNPC>();
    iaComponent.colocarBombaAtacar    = std::make_shared<ColocarBomba>();
    iaComponent.crearCaminoAtacar     = std::make_shared<CrearCamino>();

    iaComponent.moverNPCCamino        = std::make_shared<MoverNPC>();
    iaComponent.colocarBombaCamino    = std::make_shared<ColocarBomba>();
    iaComponent.crearCaminoCamino     = std::make_shared<CrearCamino>();

    iaComponent.moverNPCHuir        = std::make_shared<MoverNPC>();
    iaComponent.crearCaminoHuir     = std::make_shared<CrearCamino>();

    iaComponent.moverNPCPw        = std::make_shared<MoverNPC>();
    iaComponent.crearCaminoPw     = std::make_shared<CrearCamino>();

    iaComponent.pararNPC     = std::make_shared<PararNPC>();

    iaComponent.root->addChild(iaComponent.Huir);
    iaComponent.root->addChild(iaComponent.Camino);
    iaComponent.root->addChild(iaComponent.Wait);
    iaComponent.root->addChild(iaComponent.Atacar);
    iaComponent.root->addChild(iaComponent.RecogerPowerup);

    iaComponent.Huir->addChild(iaComponent.crearCaminoHuir);
    iaComponent.Huir->addChild(iaComponent.moverNPCHuir);

    iaComponent.Camino->addChild(iaComponent.crearCaminoCamino);
    iaComponent.Camino->addChild(iaComponent.moverNPCCamino);
    iaComponent.Camino->addChild(iaComponent.colocarBombaCamino);

    iaComponent.Atacar->addChild(iaComponent.crearCaminoAtacar);
    iaComponent.Atacar->addChild(iaComponent.moverNPCAtacar);
    iaComponent.Atacar->addChild(iaComponent.colocarBombaAtacar);

    iaComponent.RecogerPowerup->addChild(iaComponent.crearCaminoPw);
    iaComponent.RecogerPowerup->addChild(iaComponent.moverNPCPw);

    iaComponent.Wait->addChild(iaComponent.pararNPC);
    

    // MODO FOCO
    iaComponent.rootModoFoco    = std::make_shared<Foco>();
    iaComponent.escogerFoco     = std::make_shared<EscogerFoco>();
    iaComponent.moverFoco       = std::make_shared<MoverFoco>();
    iaComponent.atacarFoco      = std::make_shared<AtacarFoco>();

    iaComponent.rootModoFoco->addChild(iaComponent.escogerFoco);
    iaComponent.rootModoFoco->addChild(iaComponent.moverFoco);
    iaComponent.rootModoFoco->addChild(iaComponent.atacarFoco);


}

void IASystem::crearUtilityPintura(EntityManager& em, Entity& entidad){
    auto &iaComponent = em.ia.get(entidad.ia_key);

    iaComponent.RootPintura                   = std::make_shared<Root>();

    iaComponent.HuirPintura            = std::make_shared<Huir>();
    iaComponent.CaminoPintura          = std::make_shared<Camino>();
    iaComponent.WaitPintura            = std::make_shared<Wait>();
    iaComponent.AtacarPintura          = std::make_shared<AtacarPintura>();           //Nuevo nodo
    iaComponent.RecogerPowerupPintura  = std::make_shared<RecogerPowerup>();

    iaComponent.moverNPC        = std::make_shared<MoverNPC>();
    iaComponent.colocarBomba    = std::make_shared<ColocarBomba>();
    iaComponent.crearCamino     = std::make_shared<CrearCamino>();

    iaComponent.pararNPC        = std::make_shared<PararNPC>();

    iaComponent.RootPintura->addChild(iaComponent.HuirPintura);
    iaComponent.RootPintura->addChild(iaComponent.CaminoPintura);
    iaComponent.RootPintura->addChild(iaComponent.WaitPintura);
    iaComponent.RootPintura->addChild(iaComponent.AtacarPintura);                     //Nuevo nodo
    iaComponent.RootPintura->addChild(iaComponent.RecogerPowerupPintura);

    iaComponent.HuirPintura->addChild(iaComponent.crearCamino);
    iaComponent.HuirPintura->addChild(iaComponent.moverNPC);

    iaComponent.CaminoPintura->addChild(iaComponent.crearCamino);
    iaComponent.CaminoPintura->addChild(iaComponent.moverNPC);
    iaComponent.CaminoPintura->addChild(iaComponent.colocarBomba);

    iaComponent.AtacarPintura->addChild(iaComponent.crearCamino);          // Nuevo nodo
    iaComponent.AtacarPintura->addChild(iaComponent.moverNPC);             // Nuevo nodo
    iaComponent.AtacarPintura->addChild(iaComponent.colocarBomba);         // Nuevo nodo

    iaComponent.RecogerPowerupPintura->addChild(iaComponent.crearCamino);
    iaComponent.RecogerPowerupPintura->addChild(iaComponent.moverNPC);

    iaComponent.WaitPintura->addChild(iaComponent.pararNPC);
}

// ============================================================================================================0

void IASystem::ejecutarIASlice(EntityManager &em, Entity &entidad,  std::vector<std::vector<int>> &mapa, BombSystem &bombsystem, MapSystem &mapsystem, float tiempoMaximo) {
    auto start = std::chrono::high_resolution_clock::now();
    bool completado = false;
    while (!completado) {
        completado = iaStep(em, entidad, mapa, bombsystem, mapsystem);
        auto now = std::chrono::high_resolution_clock::now();
        std::chrono::duration<float> elapsed = now - start;
        if (elapsed.count() >= tiempoMaximo) {
            break;  // Se agotó el tiempo asignado para este slice
        }
    }
}


// Realiza un único paso (slice) del proceso de actualización de IA.
// Divide el proceso en tres pasos:
//   - sliceStep == 0: Actualiza variables de utilidad.
//   - sliceStep == 1: Evalúa y ejecuta el selector A* (o Utility Behavior).
//   - sliceStep == 2: Evalúa y ejecuta el selector de acciones (mover, colocar bomba, etc.).
// Retorna true cuando la actualización completa se ha realizado.
bool IASystem::iaStep(EntityManager &em, Entity &entidad, std::vector<std::vector<int>> &mapa, BombSystem &bombsystem, MapSystem &mapsystem) {
    auto &iaComponent = em.ia.get(entidad.ia_key);
    auto &fisicaComponent = em.fisicas.get(entidad.fisica_key);


    auto start = std::chrono::high_resolution_clock::now();
    auto end = start + std::chrono::milliseconds(500000);

    if (iaComponent.sliceStep == 0) {
        // Paso 0: Actualizar variables de utilidad.
        if(!fisicaComponent.esFantasma){
            iaComponent.peligrosidad            = peligrosidadEnUnPunto(em,entidad,mapa);           // Peligrosidad de la casilla actual
            iaComponent.distanciaPW             = distanciaPowerUp(em,entidad);              // Distancia al powerup
            iaComponent.pwObtenidos             = pwObtenidos(em,entidad);
            iaComponent.areaNidos               = calcularEspacioLibre(em,entidad,mapa);             // Area de nidos
            iaComponent.bloquesTotales          = bloquesTotales(em,mapa);          // Bloques totales
            iaComponent.distanciaNPC            = enemigosCercanos(em,entidad);          // Distancia a los enemigos
            iaComponent.bombaCercana            = bombasCercanas(em,entidad,mapa);          // Distancia a las bomba
            iaComponent.puedePW                 = alcanzaUnPW(em, entidad, mapa); // Indica si el NPC puede recoger un powerup
            iaComponent.fuegoCercano            = calculoFuegoCercano(em, entidad, mapa);
        }else{
            iaComponent.rootModoFoco->run(mapa, em, entidad, *this, bombsystem, mapsystem, end);
        }
        iaComponent.sliceStep = 1;
        return false;
    }
    else if (iaComponent.sliceStep == 1) {
        // Paso 1: Evaluar y ejecutar el selector A* o Utility Behavior.
        if(iaComponent.root != nullptr){
            if(!fisicaComponent.esFantasma){
                iaComponent.root->evaluateAndExecute(mapa, em, entidad, *this, bombsystem, mapsystem, end);
            }else{
                iaComponent.rootModoFoco->run(mapa, em, entidad, *this, bombsystem, mapsystem, end);
            }
            iaComponent.sliceStep = 2;

            return false;
        }
    }
    else if (iaComponent.sliceStep == 2) {
        // Paso 2: Evaluar y ejecutar el selector de acciones.
        if(!fisicaComponent.esFantasma){
            iaComponent.root->evaluateAndExecute(mapa, em, entidad, *this, bombsystem, mapsystem, end);
        }else{
            iaComponent.rootModoFoco->run(mapa, em, entidad, *this, bombsystem, mapsystem, end);
        }
        iaComponent.sliceStep = 0; // Reiniciar para la siguiente actualización.
        return true;
    }
    return true;
}


bool IASystem::iaStepPintura(EntityManager &em, Entity &entidad, std::vector<std::vector<int>> &mapa, BombSystem &bombsystem, MapSystem &mapsystem) {
    auto &iaComponent = em.ia.get(entidad.ia_key);
    auto &fisicaComponent = em.fisicas.get(entidad.fisica_key);

    auto start = std::chrono::high_resolution_clock::now();
    auto end = start + std::chrono::milliseconds(50); // Tiempo límite para ejecutar

    if (iaComponent.sliceStep == 0) {
        iaComponent.peligrosidad       = peligrosidadEnUnPunto(em, entidad, mapa);
        iaComponent.distanciaPW        = distanciaPowerUp(em, entidad);
        iaComponent.pwObtenidos        = pwObtenidos(em, entidad);
        iaComponent.areaNidos          = calcularEspacioLibre(em,entidad,mapa);             // Area de nidos
        iaComponent.bloquesTotales     = bloquesTotales(em, mapa);
        iaComponent.distanciaNPC       = enemigosCercanos(em, entidad);
        iaComponent.bombaCercana       = bombasCercanas(em, entidad, mapa);
        iaComponent.puedePW            = alcanzaUnPW(em, entidad, mapa); // Indica si el NPC puede recoger un powerup
        iaComponent.fuegoCercano            = calculoFuegoCercano(em, entidad, mapa);



        iaComponent.sliceStep = 1;
        return false;
    } else if (iaComponent.sliceStep == 1) {
        // Paso 1: Evaluar y ejecutar comportamiento RootPintura
        if (iaComponent.RootPintura != nullptr) {
            iaComponent.RootPintura->evaluateAndExecute(mapa, em, entidad, *this, bombsystem, mapsystem, end);
        }

        iaComponent.sliceStep = 0; 
        return true;
    }

    return true; 
}


void IASystem::ejecutarIASlicePintura(EntityManager &em, Entity &entidad, std::vector<std::vector<int>> &mapa, BombSystem &bombsystem, MapSystem &mapsystem, float tiempoMaximo) {
    auto &fisica = em.fisicas.get(entidad.fisica_key);

    if(!fisica.estaMuerto){
        auto start = std::chrono::high_resolution_clock::now();
        bool completado = false;
        while (!completado) {
            completado = iaStepPintura(em, entidad, mapa, bombsystem, mapsystem);
            auto now = std::chrono::high_resolution_clock::now();
            std::chrono::duration<float> elapsed = now - start;
            if (elapsed.count() >= tiempoMaximo) {
                break;
            }
        }
    }
}

// Actualiza el camino y calcula la velocidad hacia el próximo nodo
void IASystem::actualizarCamino(EntityManager &em, Entity &entidad) {
    auto &iaComponent = em.ia.get(entidad.ia_key);
    auto &fisica = em.fisicas.get(entidad.fisica_key);
    int posNPCTileX = fisica.tileZ;
    int posNPCTileY = fisica.tileX;

    if (iaComponent.camino.empty()){
        fisica.vx = 0;
        fisica.vz = 0;
        return;
    }

    // Extraemos los nodos del camino
    MiVector2 nodoActual = {static_cast<float>(iaComponent.camino.at(0)->getFrom()->getPosX()),
                            static_cast<float>(iaComponent.camino.at(0)->getFrom()->getPosY())};
    MiVector2 nodoSiguiente = {static_cast<float>(iaComponent.camino.at(0)->getTo()->getPosX()),
                               static_cast<float>(iaComponent.camino.at(0)->getTo()->getPosY())};
    iaComponent.siguienteCaminoX = nodoSiguiente.x;
    iaComponent.siguienteCaminoZ = nodoSiguiente.y;

    // Si estamos en el nodo actual, avanzamos al siguiente
    if (posNPCTileX == nodoSiguiente.x && posNPCTileY == nodoSiguiente.y) {
        // std::cout << "Nodos restantes en el camino:\n";
        iaComponent.camx.clear();
        iaComponent.camz.clear();
        for (const auto& nodo : iaComponent.camino) {
            iaComponent.camx.push_back(nodo->getFrom()->getPosX());
            iaComponent.camz.push_back(nodo->getFrom()->getPosY());
            // std::cout << "(" << nodo->getFrom()->getPosX() << ", " << nodo->getFrom()->getPosY() << ") -> " << "(" << nodo->getTo()->getPosX() << ", " << nodo->getTo()->getPosY() << ")\n";
        }
        // std::cout << "----------------------------\n";

        iaComponent.camino.erase(iaComponent.camino.begin()); // Eliminamos el nodo visitado

        if (iaComponent.camino.empty()) {
                iaComponent.inPositionToPlaceBomb = true;
        }
    }

    // Calculamos la dirección del movimiento hacia el nodo siguiente
    MiVector2 direccion = {nodoSiguiente.x - posNPCTileX, nodoSiguiente.y - posNPCTileY};
    // Limitamos el movimiento a los ejes cardinales
    if (direccion.x != 0) {
        if (direccion.x > 0) {direccion.x = K_speed;}
        else {direccion.x = -K_speed;}
        direccion.y = 0; // Forzar movimiento solo en X
    }
    else if (direccion.y != 0) {
        if (direccion.y > 0) { direccion.y = K_speed; }
        else{ direccion.y = -K_speed; }
        direccion.x = 0; // Forzar movimiento solo en Y
    }

    fisica.vx = direccion.x;
    fisica.vz = direccion.y;

    // Depuración
    // std::cout << "Posición NPC: (" << fisica.tileZ << ", " << fisica.tileX << ")\n";
    // std::cout << "Nodo Actual: (" << nodoActual.x << ", " << nodoActual.y << ") ->";
    // std::cout << " (" << nodoSiguiente.x << ", " << nodoSiguiente.y << ")\n";
    // std::cout << "Velocidad: (" << velocidad.x << ", " << velocidad.y << ")\n";
    // std::cout << "----------------------------\n";
}

//CALCULOS IA ESCUTIA

float IASystem::bombasCercanas(EntityManager& em, Entity& entidad, std::vector<std::vector<int>>& mapa) const {
    auto &iaComponent = em.ia.get(entidad.ia_key);
    auto &fisica = em.fisicas.get(entidad.fisica_key);

    int posX = fisica.tileX;
    int posZ = fisica.tileZ;
    int radio = 3;  //Deberia de ir con la personalidad
    double sumaBombas = 0.0f;
    double sumaFuegos = 0.0f;
    double alpha = 2.0f;
    double beta = 10.0f;

    for(int w=0;w<radio;w++){
        for(int i=posZ-w;i<=posZ+w;i++){
            for(int j=posX-w;j<=posX+w;j++){
                if(i < mapa.size() && i >= 0 && j < mapa[0].size() && j >= 0 ){
                    if(i==posZ-w || i==posZ+w || j==posX-w || j==posX+w){
                        if(mapa[i][j] == BOMBA) {//BOMBA
                            sumaBombas += 1.0 / (1 + w);
                        } else if (mapa[i][j] == FUEGO) {//FUEGO
                            sumaFuegos += 1.0 / pow(1 + w, 2);
                        }
                    }
                }
            }
        }
    }
    // Aplicamos la fórmula final
    if(sumaBombas+sumaFuegos <= 0){
        return 0.0f;
    }
    return 1 - exp(-(alpha * sumaBombas + beta * sumaFuegos));
}

float IASystem::enemigosCercanos(EntityManager& em, Entity& entidad) const {
    auto &iaComponent = em.ia.get(entidad.ia_key);
    auto &fisica = em.fisicas.get(entidad.fisica_key);

    // std::array<std::pair<int,int>,3> enemigosPos;
    std::vector<std::pair<int,int>> enemigosPos;
    // int iterator = 0;

    for(auto& e : em.getEnemies(entidad)){
        if(e.type == EntityType::NPC || e.type == EntityType::PLAYER)    
        {
            if (!em.fisicas.get(e.fisica_key).estaMuerto) {
                // enemigosPos[iterator] = {em.fisicas.get(e.fisica_key).tileX, em.fisicas.get(e.fisica_key).tileZ};
                enemigosPos.push_back({em.fisicas.get(e.fisica_key).tileX, em.fisicas.get(e.fisica_key).tileZ});
                // iterator++;
            }
        }
        
    }

    // Si no hay enemigos, peligrosidad = 0
    if (enemigosPos.size() == 0) return 0.0f;

    // //Puede que necesite comprobar si el player esta vivo o muerto
    // const auto& player = em.getEntitiesByType(EntityType::PLAYER);
    // enemigosPos[iterator] = {em.fisicas.get(player.begin()->fisica_key).tileX, em.fisicas.get(player.begin()->fisica_key).tileZ};
    // iterator++;
    // Calcular la peligrosidad en base a la distancia de los enemigos

    float peligrosidad = 0.0f;
    float pesoMaximo = 1.0f / enemigosPos.size();  // Cada enemigo aporta hasta 1/N

    for (int i = 0; i < enemigosPos.size(); i++) {
        int ex = enemigosPos[i].first;
        int ez = enemigosPos[i].second;

        // Calcular distancia Manhattan
        int distancia = std::abs(ex - fisica.tileX) + std::abs(ez - fisica.tileZ);

        // Evitar división por cero si está en la misma posición
        if (distancia == 0) distancia = 1;

        // Sumar contribución de este enemigo
        peligrosidad += pesoMaximo / (1.0f + distancia);
    }

    return peligrosidad;
}

float IASystem::peligrosidadEnUnPunto(EntityManager& em, Entity& entidad, std::vector<std::vector<int>>& mapa) const {
    return (0.6f * bombasCercanas(em, entidad, mapa)) + (0.4f * enemigosCercanos(em ,entidad));
}

float IASystem::calcularEspacioLibre(EntityManager& em, Entity& entidad, std::vector<std::vector<int>>& mapa) const {
    auto &iaComponent = em.ia.get(entidad.ia_key);
    auto &fisica = em.fisicas.get(entidad.fisica_key);
    int posX = fisica.tileX;
    int posZ = fisica.tileZ;
    int radio = 3;
    float freeSpace = 0.0f;
    float calculatedSpace = 0.0f;

    for(int i=posX - radio; i<=posX + radio;i++) {
        for(int j=posZ - radio;j<=posZ + radio;j++) {
            if(i < mapa.size() && i >= 0 && j < mapa[0].size() && j >= 0 ) {
                if(mapa[i][j] != 1) {
                    calculatedSpace++;
                    if(mapa[i][j] == FUEGO || mapa[i][j] == BOMBA|| mapa[i][j] == 0) {
                        freeSpace++;
                    }
                }
            }
        }
    }

    return (freeSpace/calculatedSpace);
}

//CALCULOS IA MANU

float IASystem::distanciaPowerUp(EntityManager& em, Entity& entidad) const
{
    auto &fisica = em.fisicas.get(entidad.fisica_key);

    std::vector<std::pair<int, int>> powerUpsPos;

    for (auto& p : em.getEntitiesByType(EntityType::POWERUP)) {
        powerUpsPos.push_back({em.fisicas.get(p.fisica_key).tileX, em.fisicas.get(p.fisica_key).tileZ});
    }

    int x = fisica.tileX;
    int z = fisica.tileZ;

    // Si no hay power-ups, retorno 0.0f
    if (powerUpsPos.empty()) return 0.0f;

    // Calcular el valor basado en la distancia de los power-ups
    float influencia = 0.0f;
    float pesoMaximo = 1.0f / powerUpsPos.size();  // Cada power-up aporta hasta 1/N

    for (const auto& [px, pz] : powerUpsPos) {
        int distancia = std::abs(px - x) + std::abs(pz - z);
        if (distancia == 0) distancia = 1;  // Evitar división por cero

        influencia += pesoMaximo / (1.0f + distancia);
    }

    return influencia;
}

float IASystem::bloquesTotales(EntityManager& em, std::vector<std::vector<int>>& mapa) const
{
    int bloques = 0;

    for (int i = 0; i < mapa.size(); i++)
    {
        for (int j = 0; j < mapa[i].size(); j++)
        {
            if (mapa[i][j] == 2 || mapa[i][j] >109 && mapa[i][j] < 119)
            {
                bloques++;
            }
        }
    }

    return   static_cast<float>(bloques) / B_MAX; //3/70 =

}

bool IASystem::alcanzaUnPW(EntityManager& em, Entity& entidad, std::vector<std::vector<int>>& mapa) const {
    auto &fisicaPersonaje = em.fisicas.get(entidad.fisica_key);
    auto nodoStart = grafo.getNodoByPos(fisicaPersonaje.tileZ, fisicaPersonaje.tileX);
    if(nodoStart == nullptr){
        return false;
    }
    SimpleHeuristic heuristic;
    std::vector<Conexion*> elVeldaeroCamino;
    for(int i=0;i<mapa.size(); i++){
        for(int j=0;j<mapa[0].size(); j++){
            if(mapa[i][j] > 9 && mapa[i][j] < 18) {
                const auto nodoFinish = grafo.getNodoByPos(i,j);
                elVeldaeroCamino = AStar::pathfindAStar(const_cast<Grafo&>(grafo), nodoStart, nodoFinish, heuristic);
                if(elVeldaeroCamino.size()>0) 
                    return true;
                }
        }
    }
    return false;
}

float IASystem::pwObtenidos(EntityManager& em, Entity& entidad) const
{
    auto &pwComponent = em.powerUps.get(entidad.powerUp_key);


    return static_cast<float>(pwComponent.collectedPowerUps.size()) / P_MAX;
}

//METODOs ENCONTRAR OBJETIVO
std::vector<Conexion*> IASystem::valorarCasillas(int x, int y,  const std::vector<std::vector<int>>& mapa, const std::vector<std::vector<int>>& mapaColor, EntityManager& em, Entity& entidad, int id) {
    auto &fisica = em.fisicas.get(entidad.fisica_key);
    auto &iacomponentVariables = em.ia.get(entidad.ia_key);
    // Inicializa el mapa de probabilidades con -1
    if (iacomponentVariables.mapaProbabilidades.empty()) 
    iacomponentVariables.mapaProbabilidades.assign(mapa.size(), std::vector<float>(mapa[0].size(), -1.0f));

    if (iacomponentVariables.mapaProbabilidades1.empty()) 
        iacomponentVariables.mapaProbabilidades1.assign(mapa.size(), std::vector<float>(mapa[0].size(), -1.0f));

    if (iacomponentVariables.mapaProbabilidades2.empty()) 
        iacomponentVariables.mapaProbabilidades2.assign(mapa.size(), std::vector<float>(mapa[0].size(), -1.0f));

    if (iacomponentVariables.mapaProbabilidades3.empty()) 
        iacomponentVariables.mapaProbabilidades3.assign(mapa.size(), std::vector<float>(mapa[0].size(), -1.0f));

    if (iacomponentVariables.mapaProbabilidades4.empty()) 
        iacomponentVariables.mapaProbabilidades4.assign(mapa.size(), std::vector<float>(mapa[0].size(), -1.0f));
    
    float distancia = 0.0f;
    float calculo = 0.0f;
    float auxPuntuacion = 0.0f;
    std::vector<std::tuple<int,int,float>> puntuacionPorCasilla;

    //METEMOS EL RESTO DE ENEMIGOS PARA CALCULAR CON ELLOS
    std::array<std::pair<int,int>,3> enemigosPos;
    int counter = 0;
    for(auto e : em.getEntitiesByType(EntityType::NPC)){
        if(e.getId() != entidad.getId()){
            enemigosPos[counter] = {em.fisicas.get(e.fisica_key).tileX, em.fisicas.get(e.fisica_key).tileZ};
            counter++;
        }
    }

    enemigosPos[counter] = {em.fisicas.get(em.getEntitiesByType(EntityType::PLAYER)[0].fisica_key).tileX, em.fisicas.get(em.getEntitiesByType(EntityType::PLAYER)[0].fisica_key).tileZ};

    for(int i=0;i<mapa.size();i++){
        for(int j=0;j<mapa[0].size();j++){
            if(casillaAtravesable(i,j,mapa)){
                switch (id) {
                    case 0: //CAMINO
                        // distancia = std::sqrt(std::pow(x - fisica.tileX, 2) + std::pow(y - fisica.tileZ, 2));
                        distancia = distanciaNormalizada(x, y, i , j);
                        calculo = puntosDestruccionCruz(i,j,mapa) * (1.0f - distancia);
                        puntuacionPorCasilla.push_back({i, j, calculo});
                        iacomponentVariables.mapaProbabilidades[i][j] = calculo;
                        break;

                    case 1: //HUIR
                    //ANOTACION PARA ESCUTIA
                    //SEGURAMENTE HAYA QUE CAMBIAR EL VALOR DE SEGURIDAD DE CASILLA PORQUE CREO QUE DA EL VALOR INVERSO
                        distancia = distanciaNormalizada(x, y, i , j);
                        auxPuntuacion = -puntosSeguridadCasilla(i, j, mapa, em) + puntosAlineamientoEscape( std::pair<int,int>{fisica.tileX, fisica.tileZ}, std::pair<int,int>{i, j}, std::pair<int,int>{fisica.vx, fisica.vz});
                        //calculo = auxPuntuacion + 5.0f / (1 + distancia);
                        calculo = auxPuntuacion * (1.0f - distancia);
                        puntuacionPorCasilla.push_back({i, j, calculo});

                        iacomponentVariables.mapaProbabilidades1[i][j] = calculo;
                        break;

                    case 2: //POWER UP
                        if (puntosPowerUp(i, j, mapa)) {
                            // Calcular la distancia entre la casilla (i, j) y la posición del power-up (x, y)
                            distancia = distanciaNormalizada(x, y, i , j);
                            // Cuanto menor sea la distancia, mayor será la puntuación
                            // calculo = 5.0f / (1.0f + distancia);
                            // calculo = puntosDestruccionCruz(i,j,mapa) + (1.0f - distancia);
                            calculo = 1.0f - distancia;
                            puntuacionPorCasilla.push_back({i, j, calculo});
                            iacomponentVariables.mapaProbabilidades2[i][j] = calculo;
                        }
                        break;

                    case 3: //ATACAR
                        distancia = distanciaNormalizada(x, y, i , j);
                        calculo =  puntosAtacarCelda(std::make_pair(i,j), std::make_pair(x,y),mapa,enemigosPos) * (1.0f - distancia);
                        puntuacionPorCasilla.push_back({i, j, calculo});  

                        iacomponentVariables.mapaProbabilidades3[i][j] = calculo;                   
                        break;

                    case 4: //PINTAR
                        distancia = distanciaNormalizada(x, y, i , j);
                        calculo =  puntosColorear(i , j,mapa, mapaColor, em.getPinturaId(entidad.getId())) * (1.0f - distancia);
                        puntuacionPorCasilla.push_back({i, j, calculo});  

                        //Falta debugger de pintura
                        // iacomponentVariables.mapaProbabilidades3[i][j] = calculo;                   
                        break;

                    default:
                        distancia = distanciaNormalizada(x, y, i , j);
                        calculo = puntosDestruccionCruz(i,j,mapa) * (1.0f - distancia);
                        puntuacionPorCasilla.push_back({i, j, calculo});
                        iacomponentVariables.mapaProbabilidades[i][j] = calculo;
                        break;
                }
            }
        }
    }

    //Ordena las puntuaciones de los boques validos de mayor a menor.
    std::sort(puntuacionPorCasilla.begin(), puntuacionPorCasilla.end(), 
        [](const std::tuple<int, int, float>& a, const std::tuple<int, int, float>& b) {
            return std::get<2>(a) > std::get<2>(b);
        });

    std::vector<Conexion*> elVeldaeroCamino;

    auto nodoStart = grafo.getNodoByPos(x,y);
    SimpleHeuristic heuristic;
    
    //Prueba en cada una de las puntuaciones hasta que encuentra una buena y la utiliza
    for(int i=0; i<puntuacionPorCasilla.size(); i++){
        auto nodoFinish = grafo.getNodoByPos(std::get<0>(puntuacionPorCasilla[i]),std::get<1>(puntuacionPorCasilla[i]));
        elVeldaeroCamino = AStar::pathfindAStar(grafo, nodoStart, nodoFinish, heuristic);
        if(elVeldaeroCamino.size()>0) 
            break;
    }

    return elVeldaeroCamino;    
}

float IASystem::puntosDestruccionCruz(int x, int y, const std::vector<std::vector<int>>& mapa) {
    int rango = 4;

    std::array<int,4> Up_Right_Down_Left {0,0,0,0};
    int freeSpaceCounter = 0;

    int xx = x;
    int yy = y;

    for (int i = 0; i < rango; i++) {
        for (int j = 0; j < 4; j++) {
            switch (j) {
                case 0:
                    xx = x-i;
                    yy = y;
                    break;

                case 1:
                    xx = x;
                    yy = y+i;
                    break;

                case 2:
                    xx = x+i;
                    yy = y;
                    break;

                case 3:
                    xx = x;
                    yy = y-i;
                    break;
                
                default:
                    break;
            }
            if (Up_Right_Down_Left[j] != 1 && Up_Right_Down_Left[j] != 3 && (enRangoMapa(xx,yy))) {
                if (mapa[xx][yy] == SOLIDO) {
                    //Bloque irrompible
                    Up_Right_Down_Left[j] = 1;
                }else if(Up_Right_Down_Left[j] == 2 && bloqueRRompible(xx,yy,mapa)) {
                    Up_Right_Down_Left[j] = 3;
                }else if (Up_Right_Down_Left[j] == 2 && casillaAtravesable(xx,yy,mapa)) {
                    auto nAUX = grafo.getNodoByPos(xx, yy);
                    if(nAUX != nullptr) {
                        auto nAUX2 = grafo.buscarIdNidoPorNodo(nAUX);
                        auto nAUX3 = grafo.getNido(nAUX2);
                        freeSpaceCounter += nAUX3.size();
                        Up_Right_Down_Left[j] = 3;
                    }
                } else if (Up_Right_Down_Left[j] != 3 && bloqueRRompible(xx,yy,mapa)) {
                    Up_Right_Down_Left[j] = 2;
                }
            }
        }
    }

    float destruccionCruz = 0.0f;
    int maxSpaceForNido = 30;
    //Comprobar que no exceda el limite puesto
    if(freeSpaceCounter > maxSpaceForNido) {
        freeSpaceCounter = maxSpaceForNido;
    }

    //Sumamos por cada direccion 
    for(int i=0;i<Up_Right_Down_Left.size(); i++) {
        if(Up_Right_Down_Left[i] == 2 || Up_Right_Down_Left[i] == 3){
            destruccionCruz += 0.33f;
        }
    }
    // float hola = static_cast<float>(freeSpaceCounter) / static_cast<float>(maxSpaceForNido) * 0.8f;
    return (destruccionCruz * 0.5) + ((static_cast<float>(freeSpaceCounter) / static_cast<float>(maxSpaceForNido)) * 0.5);
}

float IASystem::puntosAlineamientoEscape(std::pair<int, int> actual, std::pair<int, int> vecino, std::pair<int, int> velocidad) {
    int dx = vecino.first - actual.first;
    int dy = vecino.second - actual.second;

    // Producto punto: mide la similitud entre los vectores (dx, dy) y (dirX, dirY)
    double dotProduct = dx * velocidad.first + dy * velocidad.second;

    // Normalizamos dividiendo entre la magnitud del movimiento del enemigo
    double magnitude = sqrt(dx * dx + dy * dy) * sqrt(velocidad.first * velocidad.first + velocidad.second * velocidad.second);
    
    return magnitude == 0 ? 0 : dotProduct / magnitude; // Coseno del ángulo entre ambos vectores   
}

float IASystem::puntosSeguridadCasilla(int x, int y, const std::vector<std::vector<int>>& mapa, EntityManager& em){

    auto bombas =  em.getBombs();

    float bombDanger = 0.5f;
    float fireDanger = 0.3f;
    float peligroTotal = 0.0f;
    float dist = 0.0f;

    std::array<int,4> Up_Right_Down_Left {0,0,0,0};
    int xx;
    int yy;
    int rango = 4;

    for(auto b : bombas){
        auto& fisicas = em.fisicas.get(b.fisica_key);
        auto& bomba = em.bombs.get(b.bomb_key);
        
        float fil = fisicas.tileZ;
        float col = fisicas.tileX;

        dist = distanciaNormalizada(x, y, fil, col);
        if(dist < 0.55f){
            peligroTotal += bombDanger / dist;
            if(bomba.isExploding){
                for (int i = 1; i <= rango; i++) {
                    for (int j = 0; j < 4; j++) {
                        switch (j) {
                            case 0:
                                xx = x-i;
                                yy = y;
                                break;

                            case 1:
                                xx = x;
                                yy = y+i;
                                break;

                            case 2:
                                xx = x+i;
                                yy = y;
                                break;

                            case 3:
                                xx = x;
                                yy = y-i;
                                break;
                            
                            default:
                                break;
                        }
                        if (Up_Right_Down_Left[j] != 1 && Up_Right_Down_Left[j] != 2 && (enRangoMapa(xx,yy))) {
                            if (mapa[xx][yy] == 1) {
                                //Me he topado con un irrompible
                                Up_Right_Down_Left[j] = 1;
                            } else if (bloqueRRompible(xx,yy,mapa)) {
                                //Me he topado con un rompible
                                Up_Right_Down_Left[j] = 2;

                            } else if (mapa[xx][yy] == FUEGO) {
                                //Me he topado con fuego
                                Up_Right_Down_Left[j] = 0;
                                dist = distanciaNormalizada(x,y,xx,yy);
                                if(dist < 0.55f){
                                    peligroTotal += fireDanger * dist;
                                }   
                            }
                        }
                    }
                }
            }
        }       
    }

    return peligroTotal;
    

    // int radio = 4;
    // float sumaBombas = 0.0f;
    // float sumaFuegos = 0.0f;
    // float alpha = 2.0f;
    // float beta = 10.0f;

    // for(int w=0;w<radio;w++) {
    //     for(int i=x-w;i<=x+w;i++) {
    //         for(int j=y-w;j<=y+w;j++) {
    //             if(enRangoMapa(i,j)){
    //                 if(i==x-w || i==x+w || j==y-w || j==y+w){
    //                     if(mapa[i][j] == BOMBA) {//BOMBA
    //                         sumaBombas += 1.0 / (1 + w);
    //                     } else if (mapa[i][j] == FUEGO) {//FUEGO
    //                         sumaFuegos += 1.0 / pow(1 + w, 2);
    //                     }
    //                 }
    //             }
    //         }
    //     }
    // }
    // return 1 - exp(-(alpha * sumaBombas + beta * sumaFuegos));
}

bool IASystem::puntosPowerUp(int x, int y, const std::vector<std::vector<int>>& mapa) {
    if(mapa[x][y] > 9 && mapa[x][y] < 18) {
        return true;
    } else {
        return false;
    }
}

float IASystem::puntosAtacarCelda(const std::pair<int,int>& objetivo,const std::pair<int,int>& player, const std::vector<std::vector<int>>& mapa, const std::array<std::pair<int,int>,3> enemigos) {
    float score = 0.0;
    int radioBomba = 3;

    // Revisar todas las direcciones de explosión (arriba, abajo, izquierda, derecha)
    std::array<std::pair<int, int>, 4> direcciones = {std::make_pair(1, 0), std::make_pair(-1, 0), std::make_pair(0, 1), std::make_pair(0, -1)};

    for (auto dir : direcciones) {
        for (int i = 1; i <= radioBomba; i++) {
            int nx = objetivo.first + dir.first * i;
            int ny = objetivo.second + dir.second * i;

            if (!enRangoMapa(nx, ny)) break; // Si sale del mapa, detener búsqueda

            // Si hay un bloque indestructible, la explosión no continúa
            if (mapa[nx][ny] == SOLIDO) break;

            // Si hay un bloque destructible, darle puntuación y detener explosión
            if (mapa[nx][ny] == DESTRUIBLE) {
                score += 50;
                break;
            }

            // Verificar si hay un enemigo en la zona de explosión
            for (const auto &enemigo : enemigos) {
                if (enemigo.first== nx && enemigo.second == ny) {
                    score += 100; // Golpear a un enemigo es prioritario
                }
            }
        }
    }

    // Penalización si el jugador se pone en peligro con la bomba
    for (auto dir : direcciones) {
        for (int i = 1; i <= radioBomba; i++) {
            int nx = objetivo.first + dir.first * i;
            int ny = objetivo.second + dir.second * i;

            if (!enRangoMapa(nx, ny)) break;
            if (mapa[nx][ny] == SOLIDO) break;

            if (nx == player.first && ny == player.second) {
                score -= 150; // Penalizar fuerte si el jugador se pone en peligro
            }
        }
    }

    return score;
}

float IASystem::puntosColorear(int x, int y, const std::vector<std::vector<int>>& mapa, const std::vector<std::vector<int>>& mapaColor, int idColor){
    int rango = 3;

    std::array<int,4> Up_Right_Down_Left {0,0,0,0};
    float puntuacionPorPintar = 0.0f;

    int xx = x;
    int yy = y;

    for (int i = 1; i <= rango; i++) {
        for (int j = 0; j < 4; j++) {
            switch (j) {
                case 0:
                    xx = x-i;
                    yy = y;
                    break;

                case 1:
                    xx = x;
                    yy = y+i;
                    break;

                case 2:
                    xx = x+i;
                    yy = y;
                    break;

                case 3:
                    xx = x;
                    yy = y-i;
                    break;
                
                default:
                    break;
            }

            if (Up_Right_Down_Left[j] != 1 && Up_Right_Down_Left[j] != 2 && (enRangoMapa(xx,yy))) {
                if (mapa[xx][yy] == 1) {
                    //Me he topado con un irrompible
                    Up_Right_Down_Left[j] = 1;
                } else if (bloqueRRompible(xx,yy,mapa)) {
                    //Me he topado con un rompible
                    Up_Right_Down_Left[j] = 2;
                    puntuacionPorPintar += 0.5f;

                } else if (casillaAtravesable(xx,yy,mapa)) {
                    //Me he topado con un espacio de color
                    //Si esta sin pintar +1.0
                    //Si esta pintador por otro +1.5
                    if(mapaColor[xx][yy] == 0){
                        //COLOR BLANCO + 1
                        puntuacionPorPintar+=1.0f;
                    } else if(mapaColor[xx][yy] != idColor){
                        //OTRO COLOR
                        puntuacionPorPintar+=1.5f;
                    }
                        //MISMO COLOR + 0

                    Up_Right_Down_Left[j] = 0;
                }
            }
        }
    }

    return puntuacionPorPintar;
}

bool IASystem::casillaAtravesable(int x, int y, const std::vector<std::vector<int>>& mapa){
    if(mapa[x][y] == 0 || mapa[x][y] == 9 || (mapa[x][y] > 9 && mapa[x][y] < 18)) {
        return true;
    }
    return false;
}

bool IASystem::enRangoMapa(int x, int y){
    if( x >= 0 && x < filas && y >= 0 & y < columnas){
        return true;
    } 
    return false;
}

bool IASystem::bloqueRRompible(int x, int y, const std::vector<std::vector<int>>& mapa){
    if( mapa[x][y] == 2 || (mapa[x][y] > 109 && mapa[x][y] < 118 )){
        return true;
    }
    return false;
}

int IASystem::takeFocoTarget(float x, float y, EntityManager& em, Entity& entidad, float pesado){
    auto &focoId = em.ia.get(entidad.ia_key).idFocoTarget;
    std::vector<std::pair<int,float>> distancia;
    int contador = 0;

    // std::vector<fisicaComponent> fisicasjoder;

    auto enemigos = em.getEnemies(entidad);
    for(auto& e : enemigos) {
        auto &fisicaComponent = em.fisicas.get(e.fisica_key);
        // fisicasjoder.push_back(fisicaComponent);

        if(!fisicaComponent.esFantasma && e.getId() != focoId){
            distancia.push_back({contador,distanciaNormalizada(x,y,fisicaComponent.x,fisicaComponent.z)});
            

            // if(e.getId() == focoId){
            //     distancia.back().second *= pesado;
            // }
        }
        contador++;
    }
    
    float auxPuntos = 999.0f;
    int pos = 0;
    for(auto& d : distancia){
        if(d.second < auxPuntos){
            auxPuntos = d.second;
            pos = d.first;
        }
    }

    return enemigos[pos].getId();
}


void IASystem::moverFocoNpc(EntityManager& em, Entity& entidad){
    auto &iaComponent = em.ia.get(entidad.ia_key);
    auto &fisicaComponent = em.fisicas.get(entidad.fisica_key);

    Entity enemigo;

    for(auto& e : em.getEnemies(entidad)) {
        if(e.getId() == iaComponent.idFocoTarget){
            enemigo = e;
            break;
        }
    }
    auto &fisicaComponentEnemigo = em.fisicas.get(enemigo.fisica_key);

    if(fisicaComponentEnemigo.esFantasma){
        iaComponent.idFocoTarget = takeFocoTarget(fisicaComponent.x, fisicaComponent.z, em, entidad, 1);
        for(auto& e : em.getEnemies(entidad)) {
            if(e.getId() == iaComponent.idFocoTarget){
                enemigo = e;
                break;
            }
        }
        auto &fisicaComponentEnemigo = em.fisicas.get(enemigo.fisica_key);
    }

    float distanciaX = fisicaComponentEnemigo.x - fisicaComponent.x;
    float distanciaZ = fisicaComponentEnemigo.z - fisicaComponent.z;

    // fisicaComponent.vz = sign(distanciaX) * 0.1f;
    // fisicaComponent.vx = sign(distanciaZ) * 0.1f;

    if(distanciaX > 0){
        fisicaComponent.moverDerecha = true;
        fisicaComponent.moverIzquierda = false;
    }else if(distanciaX < 0){
        fisicaComponent.moverIzquierda = true;
        fisicaComponent.moverDerecha = false;
    }
    if(distanciaZ > 0){
        fisicaComponent.moverAbajo = true;
        fisicaComponent.moverArriba = false;
    }else if(distanciaZ < 0){
        fisicaComponent.moverArriba = true;
        fisicaComponent.moverAbajo = false;
    }

    if(abs(distanciaX) + abs(distanciaZ) < 3){
        iaComponent.inPositionToFlash = true;
    }else{
        iaComponent.inPositionToFlash = false;
    }
}


float IASystem::distanciaNormalizada(float x1, float y1, float x2, float y2) {
    float d_max = 17.0;
    float distancia = std::sqrt(std::pow(x2 - x1, 2) + std::pow(y2 - y1, 2));
    float res = distancia / d_max;
    if(res>1) {res = 1;}
    return res;
}

int IASystem::sign(int h){
    if(h > 0) return 1;
    if(h < 0) return -1;
    return 0;
}

bool IASystem::noQuieroMorir(std::vector<std::vector<int>>& mapa, EntityManager& em, Entity& e){
    fisicaComponent fisicas = em.fisicas.get(e.fisica_key);

    int x = fisicas.tileZ;
    int y = fisicas.tileX;
    int auxMapa = mapa[x][y];
    bool exit = false;

    mapa[x][y] = BOMBA;

    int radio = 3;
    float seguridad = 0.0f;

    for(int w=0;w<radio;w++) {
        for(int i=x-w;i<=x+w;i++) {
            for(int j=y-w;j<=y+w;j++) {
                if(enRangoMapa(i,j)){
                    if(casillaAtravesable(i,j,mapa) && (i==x-w || i==x+w || j==y-w || j==y+w)){
                        seguridad = puntosSeguridadCasilla(i, j, mapa, em);
                        if(seguridad < 3.0f && !casillaEstaRodeada(i, j, mapa)){
                            exit = true;
                            break;
                        }
                    }
                }
            }
            if(exit){break;}
        }
        if(exit){break;}
    }

    mapa[x][y] = auxMapa;
    return exit;
}

bool IASystem::casillaEstaRodeada(int x, int y, std::vector<std::vector<int>>& mapa){
    if(casillaAtravesable(x+1, y, mapa) && casillaAtravesable(x-1, y, mapa) && casillaAtravesable(x, y+1, mapa) && casillaAtravesable(x, y-1, mapa)){
        return true;
    }
    return false;
}

float IASystem::calculoFuegoCercano(EntityManager& em, Entity& entidad, std::vector<std::vector<int>>& mapa){
    auto& fisicas = em.fisicas.get(entidad.fisica_key);
    int x = fisicas.tileZ;
    int y = fisicas.tileX;
    
    float peligroFuego = 0.0f;
    int radio = 2;
    bool exit = false;

    for(int w=0;w<radio;w++) {
        for(int i=x-w;i<=x+w;i++) {
            for(int j=y-w;j<=y+w;j++) {
                if(enRangoMapa(i,j)){
                    if(i==x-w || i==x+w || j==y-w || j==y+w){
                        if(mapa[i][j] == FUEGO){
                            peligroFuego = 1.0f;
                            exit = true;
                            break;
                        }
                    }
                }
            }
            if(exit){break;}
        }
        if(exit){break;}
    }
    
    return peligroFuego;
}