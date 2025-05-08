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
                            TODOS LOS INVOKE
    ==============================================================
*/

TaskStatus NodoUB::invoke(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& BombSystem, MapSystem& mapsystem, std::chrono::high_resolution_clock::time_point& end){
    
    auto start = std::chrono::high_resolution_clock::now();
    if(start<end){                                                          
        return run(mapa, em, e, iaSystem, BombSystem, mapsystem, end);      // Devuelve success si esta hecho y failure si no
    }else{
        return TaskStatus::WAITING;                                         // Devuelve waiting si se queda sin tiempo
    }
}

/* 
    ==============================================================
                            TODOS LOS RUN
    ==============================================================
*/

/*
    HACE FALTA QUE CUANDO UN NODO MOVERNPC O COLOCAR BOMBA DEVUELVA FALSE PQ NO SE HA PODIDO EJECUTAR QUE NO SE SIGA EJECUTANDO LA ACCION
    QUE DEVUELVA FALSE Y SE VUELVA AL ROOT
*/

/*
    Ejecuta Huir
    Pone como nodo en ejecucion Huir
    HAce el while raro
*/
TaskStatus NodoPrimerNivel::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem, std::chrono::high_resolution_clock::time_point& end){
    // std::cout<<"Ejecuto nodo Huir\n";
    auto &iaComponent = em.ia.get(e.ia_key);

    int i = 0;
    TaskStatus r = TaskStatus::WAITING;

    if(nodoClass == NodoClass::ATACARPINTURA){
        std::cout<<"ATACO MODO PINTURA\n";
    }
    
    while (i<childs.size()) {         //Mientras no haya recorrido todos sus hijos

        const auto& action = childs[i]; //La accion actual es el hijo[i]

        if(action->getStatus() == TaskStatus::RUNNING){                    // Si aun esta en ejecucion
            r = action->invoke(mapa, em, e, iaSystem, bombsystem, mapsystem, end);  // Miras si te queda tiempo y ejecutas

            if(r == TaskStatus::SUCCESS){           // Si el nodo ha terminado lo seteamos a success y seguimos con la ejecucion           
                action->setStatusSuccess();
            } else if(r == TaskStatus::FAILURE){    // Si el nodo ha fallado lo seteamos a failure y seguimos con la ejecucion
                action->setStatusFailure();
            } else if(r == TaskStatus::WAITING){    // Si el nodo no puede seguir ejecutandose por tiempo se setea a waiting y se sale del bucle
                action->setStatusWaiting();
                break;
            }
        } else if(action->getStatus() == TaskStatus::SUCCESS){                    // Si ya es success sumo uno a i y paso al siguiente hijo (las condiciones ya seran del siguiente hijo) 
            i++;
        } else if(action->getStatus() == TaskStatus::FAILURE){         // Si es failure return false y se para la ejecucion de la accion padre pq no puede continuar
            return TaskStatus::FAILURE;
        } else if(action->getStatus() == TaskStatus::WAITING){         // Si el nodo estaba esperando se setea a running
            action->setStatusRunning();
        }
    }

    bool checkAllStatus = true;     

    for(auto& child : childs) {                             // Recorre los hijos y comprueba que todos estén a succes (hemos terminado jefe)
        if(child->getStatus() != TaskStatus::SUCCESS) {     
            checkAllStatus = false;
            break;
        }
    }
 
    if(checkAllStatus){                         // SI tiene todos los hijos a success ha terminado
        for(auto& action : childs){
            action->setStatusWaiting();
        }
        return TaskStatus::SUCCESS;
    }
    else{
        return TaskStatus::RUNNING;
    }
}

/*
    Mueve al NPC siguiendo el caminoNPC que se ha creado anteriormente
    INPUTS -> NO
    OUTPUT -> NO -> El resultado es el movimiento mediante las fisics
*/
TaskStatus MoverNPC::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem, std::chrono::high_resolution_clock::time_point& end){
    
    iaSystem.actualizarCamino(em, e);

    auto &iaComponent = em.ia.get(e.ia_key);
    iaComponent.estadoDebugger = 3;

    if (iaComponent.inPositionToPlaceBomb){
        return TaskStatus::SUCCESS;
    } else {
        return TaskStatus::WAITING;
    }
}

/*
    Coloca una bomba en la posicion en la que esté
    INPUTS -> NO
    OUTPUT -> NO
*/
TaskStatus ColocarBomba::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem, std::chrono::high_resolution_clock::time_point& end){

    auto &iaComponent = em.ia.get(e.ia_key);
    // std::cout<<"BOMBA\n";
    if(iaSystem.noQuieroMorir(mapa,em,e)){
        // bombsystem.crearBomba(e, em, mapsystem);
    }
    iaComponent.inPositionToPlaceBomb = false;

    iaComponent.estadoDebugger = 4;

    return TaskStatus::SUCCESS;
}

/*
    Camino ataque
    Camino huir
    Camino camino romper
    Camino PW
*/
TaskStatus CrearCamino::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem, std::chrono::high_resolution_clock::time_point& end) {
    auto &iaComponent = em.ia.get(e.ia_key);
    auto &fisicaComponent = em.fisicas.get(e.fisica_key);
    

    switch (iaComponent.nodoActual){
        case NodoClass::CAMINO:
            iaComponent.camino = iaSystem.valorarCasillas(fisicaComponent.tileZ, fisicaComponent.tileX, mapsystem.getMap(), mapsystem.getColorMap(), em, e, 0);
            break;

        case NodoClass::HUIR:
            iaComponent.camino = iaSystem.valorarCasillas(fisicaComponent.tileZ, fisicaComponent.tileX, mapsystem.getMap(), mapsystem.getColorMap(), em, e, 1);
            break;

        case NodoClass::POWERUP:
            iaComponent.camino = iaSystem.valorarCasillas(fisicaComponent.tileZ, fisicaComponent.tileX, mapsystem.getMap(), mapsystem.getColorMap(), em, e, 2);
            break;

        case NodoClass::ATACAR:
            iaComponent.camino = iaSystem.valorarCasillas(fisicaComponent.tileZ, fisicaComponent.tileX, mapsystem.getMap(), mapsystem.getColorMap(), em, e, 3);
            break;

        case NodoClass::ATACARPINTURA:
            iaComponent.camino = iaSystem.valorarCasillas(fisicaComponent.tileZ, fisicaComponent.tileX, mapsystem.getMap(), mapsystem.getColorMap(), em, e, 4);
            break;
        default:
            break;
    }
        
    return TaskStatus::SUCCESS;
}

TaskStatus EscogerFoco::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem, std::chrono::high_resolution_clock::time_point& end) {
    std::cout<<"Escojo enemigo\n";
    auto &iaComponent = em.ia.get(e.ia_key);
    auto &fisicaComponent = em.fisicas.get(e.fisica_key);
    iaComponent.idFocoTarget = iaSystem.takeFocoTarget(e.getId(), fisicaComponent.x, fisicaComponent.z, em, e, iaComponent.idFocoTarget, 1.5);
    return TaskStatus::SUCCESS;
}

TaskStatus MoverFoco::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem, std::chrono::high_resolution_clock::time_point& end) {
    std::cout<<"Muevo a enemigo\n";

    iaSystem.moverFocoNpc(em, e);

    auto &iaComponent = em.ia.get(e.ia_key);

    if (iaComponent.inPositionToFlash){
        return TaskStatus::SUCCESS;
    } else {
        return TaskStatus::WAITING;
    }
}
TaskStatus AtacarFoco::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem, std::chrono::high_resolution_clock::time_point& end) {
    std::cout<<"Ataco a enemigo\n";
    //Atacar FOCO
    return TaskStatus::SUCCESS;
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
float Huir::calculateUtility(EntityManager& em, Entity& e) {
    auto &iaComponent = em.ia.get(e.ia_key);
    return iaComponent.peligrosidad;
}

float Camino::calculateUtility(EntityManager& em, Entity& e) {
    //Previamente rasgo1 ,2 y 3 eran a b y c respectivamente. Ahora son un iacomponent para poder cambiarlo desde el json
    auto &iaComponent = em.ia.get(e.ia_key);
    float utilidad = pow(iaComponent.areaNidos,iaComponent.rasgo3) * pow(1-iaComponent.bloquesTotales, iaComponent.rasgo1) * pow(1-iaComponent.peligrosidad, iaComponent.rasgo2);
    return utilidad-1;
    //de aqui falta ver el areaNido ya que devuleve un tipo conexion y deberia devolver un float
}

float Wait::calculateUtility(EntityManager& em, Entity& e) {
    return 0;
    // if(mode == Mode::LEFT){
    //     return hasPath*(1-dangerLevel);
    // }else{
    //     return (1-hasPath) + (1-canEscapeAfterBomb);
    // }
        
}

float Atacar::calculateUtility(EntityManager& em, Entity& e) {
    auto &iaComponent = em.ia.get(e.ia_key);
    float utilidad = iaComponent.distanciaNPC * (1-iaComponent.bombaCercana);
    return utilidad;
}

float RecogerPowerup::calculateUtility(EntityManager& em, Entity& e) {
    auto &iaComponent = em.ia.get(e.ia_key);
    float a=0.3f, b=0.5f, c=0.8f;
    float utilidad = iaComponent.puedePW * (pow(1 - iaComponent.peligrosidad, a) * pow(iaComponent.distanciaPW, b) * pow(1 - iaComponent.pwObtenidos, c));
    return utilidad;

}

/*
    HAY QUE MIRAR ESTO PARA QUE CALCULE BIEN BIEN
*/
float AtacarPintura::calculateUtility(EntityManager& em, Entity& e) {
    auto &iaComponent = em.ia.get(e.ia_key);
    float a=0.3f, b=0.5f, c=0.8f;
    float utilidad = iaComponent.puedePW * (pow(1 - iaComponent.peligrosidad, a) * pow(iaComponent.distanciaPW, b) * pow(1 - iaComponent.pwObtenidos, c));
    // Por ahora le meto return 1
    return 1;
}

float Foco::calculateUtility(EntityManager& em, Entity& e) {
    return 0;    
}

/*
    ==============================================================
                RUN DEL NODO UTILITY SELECTOR
    ==============================================================
*/

void Root::evaluateAndExecute(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem, std::chrono::high_resolution_clock::time_point& end) {
    float maxUtility = -std::numeric_limits<float>::infinity();
    std::shared_ptr<NodoPrimerNivel> bestAction = nullptr;
    auto &iacomponentVariables = em.ia.get(e.ia_key);

    int contador = 0;

    for (auto& action : childs) {
        float utility = action->calculateUtility(em, e);
        if (utility > maxUtility) {
            maxUtility = utility;
            bestAction = action;
        }
        
        switch (contador){
        case 0:
            std::cout<<"HUIDA ::  |"<<utility<<"|\n";
            iacomponentVariables.huirlargo = utility;
            break;
        case 1:
            std::cout<<"CAMINO :: |"<<utility<<"|\n";
            iacomponentVariables.caminolargo = utility;
            break;
        case 2:
            std::cout<<"WAIT ::   |"<<utility<<"|\n";
            iacomponentVariables.powerlargo = utility;
            break;
        case 3:
            std::cout<<"ATACAR :: |"<<utility<<"|\n";
            iacomponentVariables.atacarlargo = utility;
            break;
        case 4:
            std::cout<<"TAKEPW :: |"<<utility<<"|\n";
            iacomponentVariables.defaultlargo = utility;
            break;
        
        default:
            break;
        }

        contador++;

    }
    std::cout<<"|||||||||||||||||||||||||||||||\n";

    /*
        Si la accion no era la misma que la anterior (si lo era la va a ejecutar pase lo que pase)
        pero estaba dentro del rango de tozudez (es lo suficientemente tozudo como para no querer cambiar)
        entonces ejecuto la misma que estaba ejecutado 

        TOZUDEZ: maxUtility = 0.19, utilidadNodoActual = 0.7
        0.19-0.7 = 0.5
        Si mi tozudez es de 0.2 esto difiere mucho, entonces no va a cambiar. Entonces no entra en el if. 0.5 es < que 0.2 y no entra. 
        De este modo 1 es MUY TOZUDO porque siempre hara la misma accion y 0 es poco tozudo porque siempre que pueda cambiara a la mas optima
    */
    if(iacomponentVariables.nodoActual != bestAction->getNodoClass() && abs(maxUtility-iacomponentVariables.utilidadNodoActual) < iacomponentVariables.tozudez){
        switch(iacomponentVariables.nodoActual){
            case NodoClass::ATACAR:
                bestAction = iacomponentVariables.Atacar;
            case NodoClass::CAMINO:
                bestAction = iacomponentVariables.Camino;
            case NodoClass::HUIR:
                bestAction = iacomponentVariables.Huir;
            case NodoClass::POWERUP:
                bestAction = iacomponentVariables.RecogerPowerup;
            case NodoClass::WAIT:
                bestAction = iacomponentVariables.Wait;
        }
    }

    iacomponentVariables.nodoActual = bestAction->getNodoClass();
    iacomponentVariables.utilidadNodoActual = maxUtility;

    if (bestAction) {
        bestAction->invoke(mapa, em, e, iaSystem, bombsystem, mapsystem, end);
    }
}