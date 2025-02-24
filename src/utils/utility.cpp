#include "utility.h"
#include <iostream>
#include "../AlmondGE/EntityManager.h"   // y EntityManager
#include "../Sys/IAsystem.h"
#include "../Sys/BombSystem.h"
#include "../Sys/MapSystem.h"


/*

    En este archivo se deben ejecutar las siguientes funciones:
                - Los run de todos los nodos
                    CrearCaminoHuida
                    CrearCaminoIda
                    MoverNpc
                    ColocarBomba
                    Wait
                - Los evaluate de los utilitySelector
                    Calcula la utility de los hijos y run el que tiene mas utility

        - Los evaluateAndExecute de los nodos hijos del root
            Ejecuta nodos utilitySelector hijos del root (el arbol entero)

*/

/*
    ==============================================================
                        METODOS ADICIONALES
    ==============================================================
*/

int puntuarCasillaRodeada(int estoyx, int estoyz, std::vector<std::vector<int>> mapa, int ronda){
    int cantidadDeBloques = 0;
    for(int i=1; i<=3; i++){
        if(estoyx+i < mapa.size() && estoyx-i >= 0){
            if(mapa[estoyx+i][estoyz] == 2 || (mapa[estoyx+i][estoyz] > 109 && mapa[estoyx+i][estoyz] <118) ||
               mapa[estoyx-i][estoyz] == 2 || (mapa[estoyx-i][estoyz] > 109 && mapa[estoyx-i][estoyz] <118)){
                if(i == 1){
                    cantidadDeBloques += 3;
                }
                if(i == 2){
                    cantidadDeBloques += 2;
                }
                if(i == 3){
                    cantidadDeBloques +=1;
                }
            } 
            if(mapa[estoyx+i][estoyz] == 1 || mapa[estoyx-i][estoyz] == 1){
                cantidadDeBloques--;
            }
        }
        if(estoyz+i < mapa[0].size() && estoyz-i >= 0){
            
            if(mapa[estoyx][estoyz+i] == 2 || (mapa[estoyx][estoyz+i] > 109 && mapa[estoyx][estoyz+i] <118) ||
               mapa[estoyx][estoyz-i] == 2 || (mapa[estoyx][estoyz-i] > 109 && mapa[estoyx][estoyz-i] <118)){
                if(i == 1){
                    cantidadDeBloques += 3;
                }
                if(i == 2){
                    cantidadDeBloques += 2;
                }
                if(i == 3){
                    cantidadDeBloques +=1;
                }
            }
            if(mapa[estoyx][estoyz+i] == 1 || mapa[estoyx][estoyz-i] == 1){
                cantidadDeBloques-2;
            } 
        }
    }
    int aux = cantidadDeBloques + ronda;
    if(aux<0) aux = 0;
    return aux;
}



std::vector<Conexion*> buscarCaminoObjetivo(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iasystem){
    auto &fisicacomponent = em.fisicas.get(e.fisica_key);
    int estoyx = fisicacomponent.tileX;
    int estoyz = fisicacomponent.tileZ;

    SimpleHeuristic heuristic;

    std::vector<std::vector<int>> casillasDisponibles;
    std::vector<std::vector<Conexion*>> caminosPosibles;
    std::vector<Conexion*> camino;


    std::vector<std::vector<int>> posicionesPosibles;
    std::vector<int> puntosRonda;

    float rx = 0;
    float rz = 0;
    bool r = false;
    int rondo = mapa.size();

    for(int w=rondo;w>0;w--){
        for(int i=estoyz-w;i<=estoyz+w;i++){
            for(int j=estoyx-w;j<=estoyx+w;j++){
                if(i < mapa.size() && i >= 0 && j < mapa[0].size() && j >= 0 ){
                    if(i==estoyz-w || i==estoyz+w){
                        if(iasystem.casillaEsSalva(mapa, em, j,i)){
                            posicionesPosibles.push_back({i,j});
                            puntosRonda.push_back(w);
                        }
                    }else if(j==estoyx-w || j==estoyx+w){
                        if(iasystem.casillaEsSalva(mapa, em, j,i)){
                            posicionesPosibles.push_back({i,j});
                            puntosRonda.push_back(w);
                        }
                    }
                }
            }
        }
        // if(r == true){ break; }
    }
    std::vector<int> puntuacionesDeCasillas;
    //SIGUIENTE PASO
    for(int i=0; i<posicionesPosibles.size(); i++){
        puntuacionesDeCasillas.push_back(puntuarCasillaRodeada(posicionesPosibles[i][0], posicionesPosibles[i][1], mapa, puntosRonda[i]));        
    }
    
    int n = puntuacionesDeCasillas.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (puntuacionesDeCasillas[j] > puntuacionesDeCasillas[j + 1]) {
                // Intercambia puntuacionesDeCasillas[j] y puntuacionesDeCasillas[j+1]
                int temp = puntuacionesDeCasillas[j];
                puntuacionesDeCasillas[j] = puntuacionesDeCasillas[j + 1];
                puntuacionesDeCasillas[j + 1] = temp;

                std::vector<int> temp2 = posicionesPosibles[j];
                posicionesPosibles[j] = posicionesPosibles[j + 1];
                posicionesPosibles[j + 1] = temp2;
            }
        }
    }
    std::vector<Conexion*> elVeldaeroCamino;
    std::vector<Conexion*> elFarzoCamino;

    for(int i=puntuacionesDeCasillas.size()-1; i>=0; i--){
        elFarzoCamino = iasystem.encontrarCamino(estoyz, estoyx, posicionesPosibles[i][0], posicionesPosibles[i][1], heuristic);
        if(!elFarzoCamino.empty()){
            elVeldaeroCamino = elFarzoCamino;
            break;
        }
    }
    return elVeldaeroCamino;
}



/*
    ==============================================================
                            TODOS LOS RUN
    ==============================================================
*/

/*
    Nodo de espera, no ejecuta nada, simplemente pasa la ejecucion
    INPUTS -> NO
    OUTPUT -> NO
*/
void Wait::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem) const{
    
    if(mode==LEFT){
        std::cout<<"Espero IZQUIERDA\n";
        auto &iaComponent = em.ia.get(e.ia_key);
        iaComponent.estadoDebugger = 5;
    } else{
        std::cout<<"Espero DERECHA\n";
        auto &iaComponent = em.ia.get(e.ia_key);
        iaComponent.estadoDebugger = 6;
    }
}

/*
    CORRIGEME ESTA
    Iguala el componente caminoHuida al camino por el cual se va a mover
    INPUTS -> 
    OUTPUT -> NO -> Guarda el camino en caminoNPC
*/
void CrearCaminoHuida::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem) const{
    std::cout<<"Creo camino HUIDA\n";
    auto &iaComponent = em.ia.get(e.ia_key);
    iaComponent.camino = iaComponent.caminoHuida;
    iaComponent.hasHuidaPath = true;
    iaComponent.totalPathDistance = iaComponent.camino.size();


    //DEBUGGER IA
    iaComponent.estadoDebugger = 1;
    if (!iaComponent.caminoHuida.empty()) {
        Conexion* lastConnection = iaComponent.caminoHuida.back();
        if (lastConnection) {
            // Obtener el nodo "to" de la última conexión
            Nodo* toNode = lastConnection->getTo();
            if (toNode) {
                // Obtener las posiciones X e Y del nodo "to"
                iaComponent.dondeVoyX = toNode->getPosX(); 
                iaComponent.dondeVoyZ = toNode->getPosY(); 
            } 
        }
    }
    //DEBUGGER IA

}

/*
    Busca la casilla mas alejada accesible y guarda el camino con a* hacia ella
    INPUTS -> Casilla en la que esta el npc
    OUTPUT -> NO -> Guarda el camino en caminoNPC
*/
void CrearCaminoIda::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem) const{
    std::cout<<"Creo camino IDA\n";
    auto &iaComponent = em.ia.get(e.ia_key);
    iaComponent.camino = buscarCaminoObjetivo(mapa, em, e, iaSystem);
    iaComponent.hasHuidaPath = false;
    iaComponent.totalPathDistance       = iaComponent.camino.size();
    

    //DEBUGGER IA
    iaComponent.estadoDebugger = 2;

    if (!iaComponent.camino.empty()) {
        Conexion* lastConnection = iaComponent.camino.back(); // arreglar---------------------------------
        if (lastConnection) {
            // Obtener el nodo "to" de la última conexión
            Nodo* toNode = lastConnection->getTo();
            if (toNode) {
                // Obtener las posiciones X e Y del nodo "to"
                iaComponent.buscoCaminoX = toNode->getPosX(); 
                iaComponent.buscoCaminoZ = toNode->getPosY(); 
            } 
        }
    }
    //DEBUGGER IA
}

/*
    Mueve al NPC siguiendo el caminoNPC que se ha creado anteriormente
    INPUTS -> NO
    OUTPUT -> NO -> El resultado es el movimiento mediante las fisics
*/
void MoverNPC::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem) const{
    std::cout<<"MOVIENDOME\n";
    iaSystem.actualizarCamino(em, e);

    auto &iaComponent = em.ia.get(e.ia_key);
    iaComponent.estadoDebugger = 3;
}

/*
    Coloca una bomba en la posicion en la que esté
    INPUTS -> NO
    OUTPUT -> NO
*/
void ColocarBomba::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem) const{

    auto &iaComponent = em.ia.get(e.ia_key);
    std::cout<<"BOMBA\n";
    bombsystem.crearBomba(e, em, mapsystem);
    iaComponent.inPositionToPlaceBomb = false;

    iaComponent.estadoDebugger = 4;
}

/*
    ==============================================================
                        EVALUATE DE CADA NODO
    ==============================================================
*/

/*
    Rubrica:
        dangerLevel             = 1 si esta en peligro 0 si no
        distanceToBomb          = distancia a la bomba 0 < 1
        hasPath                 = 1 si tiene 0 si no tiene
        distanceToTarget        = distancia al objetivo (casillas) 0 < 1
        distanceToNextNode      = distancia a la siguiente casilla (siempre va a ser la misma)
        inPositionToPlaceBomb   = 1 si esta en la posicion 0 si no esta en esa posicion
        canEscapeAfterBomb      = 1 si puede escapar 0 si no puede escapar
*/
float CrearCaminoHuida::calculateUtility() const{
    float size = 2.0f;
    float originalScore = dangerLevel*(1-hasHuidaPath);
    float modFactor     = 1-(1/size);
    float makeupValue   = (1-originalScore)*modFactor;
    float score         = originalScore + (makeupValue*originalScore);
    return score;
}

float CrearCaminoIda::calculateUtility() const{
    float size = 2.0f;
    float originalScore =  (1-dangerLevel)*(1-hasPath);
    float modFactor     = 1-(1/size);
    float makeupValue   = (1-originalScore)*modFactor;
    float score         = originalScore + (makeupValue*originalScore);
    return score;
}

float Wait::calculateUtility() const{
    return 0;
    // if(mode == Mode::LEFT){
    //     return hasPath*(1-dangerLevel);
    // }else{
    //     return (1-hasPath) + (1-canEscapeAfterBomb);
    // }
        
}

float MoverNPC::calculateUtility() const{
    float size = 2.0f;
    float originalScore = hasPath*(1-inPositionToPlaceBomb);
    float modFactor     = 1-(1/size);
    float makeupValue   = (1-originalScore)*modFactor;
    float score         = originalScore + (makeupValue*originalScore);
    return score;
}

float ColocarBomba::calculateUtility() const{ 
    float size = 2.0f;
    float originalScore = inPositionToPlaceBomb*canEscapeAfterBomb; 
    float modFactor     = 1-(1/size);
    float makeupValue   = (1-originalScore)*modFactor;
    float score         = originalScore + (makeupValue*originalScore);
    return score;
}

/*
    ==============================================================
                RUN DEL NODO UTILITY SELECTOR
    ==============================================================
*/

void UtilitySelector::evaluateAndExecute(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem) {
    float maxUtility = -std::numeric_limits<float>::infinity();
    std::shared_ptr<Action> bestAction = nullptr;

    // Itera por todos los hijos
    for (const auto& action : childs) {
        float utility = action->calculateUtility();
        if (utility > maxUtility) {
            maxUtility = utility;
            bestAction = action;
        }
    }
    // Ejecuta la mejor accion
    if (bestAction) {
        bestAction->run(mapa, em, e, iaSystem, bombsystem, mapsystem);
    }
}

