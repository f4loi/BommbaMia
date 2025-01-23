#include "IAsystem.h"
#include <iostream>
// #include "../utils/bt.h"
#include "../utils/utility.h"

constexpr int K_rondas = 5;

// Inicializa el grafo con nodos y conexiones
void IASystem::init(const std::vector<std::vector<int>> mapSystem)
{
    //limpio los nodos siempre antes de inicializar, para que no haya nada en el reser etc...
    grafo.limpiarNodos(); // Limpia el grafo, incluso si ya está vacío
    grafo.inicializar(mapSystem); // Llama al método `inicializar` del grafo para crear nodos y conexiones
    
}

// Agrega un nodo al grafo
Nodo *IASystem::agregarNodo(int x, int y)
{
    auto nodo = grafo.crearNodo(grafo.getLastNodoId() + 1, x, y);
    grafo.instalarNodo(x,y);
    return nodo;
}

// Agrega una conexión entre dos nodos en el grafo
void IASystem::agregarConexion(int idDesde, int idHacia, double coste)
{
    Nodo *nodoDesde = grafo.getNodoById(idDesde);
    Nodo *nodoHacia = grafo.getNodoById(idHacia);

    if (!nodoDesde || !nodoHacia)
    {
        throw std::runtime_error("Los nodos especificados no existen.");
    }

    nodoDesde->addConexion(nodoHacia, coste);
}

// Encuentra un camino utilizando el algoritmo A*
std::vector<Conexion *> IASystem::encontrarCamino(int posX1, int posY1, int posX2, int posY2, const Heuristics &heuristica)
{
    Nodo *inicio = grafo.getNodoByPos(posX1, posY1);
    Nodo *objetivo = grafo.getNodoByPos(posX2, posY2);

    if (!inicio || !objetivo)
    {
        std::cerr << "Error: Nodos de inicio o objetivo no válidos.\n";
        return {};
    }

    return AStar::pathfindAStar(grafo, inicio, objetivo, heuristica);
}

// Obtiene un nodo por su ID
Nodo *IASystem::obtenerNodoPorId(int id) const
{
    return grafo.getNodoById(id);
}

// void IASystem::crearBT(EntityManager& em, Entity& entidad) {
// 
//     auto &iaComponent = em.ia.get(entidad.ia_key);
// 
//     iaComponent.root        = std::make_shared<Sequence>();
//     iaComponent.selector    = std::make_shared<Selector>();
//     iaComponent.sequence    = std::make_shared<Sequence>();
//     iaComponent.condition   = std::make_shared<Condition>(ConditionType::EstoyASalvo);
//     iaComponent.act1        = std::make_shared<Act>(ActionType::PonerseACubierto);
//     iaComponent.act2        = std::make_shared<Act>(ActionType::IrAlDestino);
//     iaComponent.act3        = std::make_shared<Act>(ActionType::PonerBomba);
//     iaComponent.act4        = std::make_shared<Act>(ActionType::CrearCamino);
// 
//     // Construir el árbol
//     iaComponent.root->children.push_back(iaComponent.selector);
//     iaComponent.root->children.push_back(iaComponent.sequence);
// 
//     iaComponent.selector->children.push_back(iaComponent.condition);
//     iaComponent.selector->children.push_back(iaComponent.act1);
// 
//     iaComponent.sequence->children.push_back(iaComponent.act4);
//     iaComponent.sequence->children.push_back(iaComponent.act2);
//     iaComponent.sequence->children.push_back(iaComponent.act3);
// }
// 
// void IASystem::ejecutarBT(EntityManager& em, Entity& entidad, std::vector<std::vector<int>> mapa, MapSystem& mapsys, BombSystem& bombsys) {
//     auto &iaComponent = em.ia.get(entidad.ia_key);
//     iaComponent.root->run(mapa, em, entidad, *this, mapsys, bombsys);
// }

/*
    Inicializa los componenetes de la IA respectivos a los nodos del Utility Behavior
    INPUTS -> EntityManager y la entidad
    OUTPUT -> Ninguno
*/
void IASystem::crearUtility(EntityManager& em, Entity& entidad){
    auto &iaComponent = em.ia.get(entidad.ia_key);

    iaComponent.crearCaminoHuida = std::make_shared<CrearCaminoHuida>(iaComponent.dangerLevel, iaComponent.distanceToBomb, iaComponent.hasPath, iaComponent.hasHuidaPath);
    iaComponent.crearCaminoIda   = std::make_shared<CrearCaminoIda>(iaComponent.dangerLevel, iaComponent.distanceToBomb, iaComponent.hasPath);
    iaComponent.waitLeft         = std::make_shared<Wait>(Wait::LEFT, iaComponent.hasPath, iaComponent.dangerLevel, iaComponent.canEscapeAfterBomb);

    iaComponent.moverNPC         = std::make_shared<MoverNPC>(iaComponent.hasPath, iaComponent.distanceTraveled, iaComponent.totalPathDistance, iaComponent.inPositionToPlaceBomb);
    iaComponent.colocarBomba     = std::make_shared<ColocarBomba>(iaComponent.inPositionToPlaceBomb, iaComponent.canEscapeAfterBomb);
    iaComponent.waitRight        = std::make_shared<Wait>(Wait::RIGHT, iaComponent.hasPath, iaComponent.dangerLevel, iaComponent.canEscapeAfterBomb);

    iaComponent.astarSelector.addAction(iaComponent.waitLeft);
    iaComponent.astarSelector.addAction(iaComponent.crearCaminoHuida);
    iaComponent.astarSelector.addAction(iaComponent.crearCaminoIda);
    
    iaComponent.actionsSelector.addAction(iaComponent.waitRight);
    iaComponent.actionsSelector.addAction(iaComponent.moverNPC);
    iaComponent.actionsSelector.addAction(iaComponent.colocarBomba);
}

// ============================================================================================================0

/*
    Inicializa los componentes de la IA respectivos a las funciones de utilidad y ejecuta el nodo root(el UB) con esos valores
    INPUTS -> EntityManager, la entidad y el mapa
    OUTPUT -> Ninguno
*/
void IASystem::ejecutarUtility(EntityManager& em, Entity& entidad, std::vector<std::vector<int>> mapa, BombSystem& bombsystem, MapSystem& mapsystem) {

    auto &iaComponent = em.ia.get(entidad.ia_key);

    // Recalcular las variables para las funciones de utilidad
    iaComponent.dangerLevel             = calcularDanger(em, entidad, mapa);  // Nivel de peligro actual (0.0 a 1.0)
    iaComponent.distanceToBomb          = calcularBombaCercana(em, entidad);  // Distancia a la bomba más cercana
    iaComponent.distanceToTarget        = calcularDistanciaToTarget(em, entidad);  // Distancia al objetivo
    //iaComponent.distanceToNextNode      = 15.0f;  // Distancia al siguiente nodo del camino
    iaComponent.distanceTraveled        = calcularDistanceTraveled(em, entidad);
    // iaComponent.totalPathDistance       = iaComponent.camino.size();
    iaComponent.hasPath                 = !iaComponent.camino.empty();                      // Indica si ya hay un camino calculado                 (TRUE = 1 | FALSE = 0)
    //iaComponent.inPositionToPlaceBomb   = calcularPosToTarget(em, entidad);                 // Si el NPC está en posición para poner bomba      (TRUE = 1 | FALSE = 0)
    iaComponent.canEscapeAfterBomb      = calcularCanEscapeAfterBomb(em, entidad, mapa);    // Si puede escapar después de poner una bomba                                (TRUE = 1 | FALSE = 0)

    // Ejecutar el UB

    iaComponent.astarSelector.evaluateAndExecute(mapa, em, entidad, *this, bombsystem, mapsystem);

    iaComponent.actionsSelector.evaluateAndExecute(mapa, em, entidad, *this, bombsystem, mapsystem);

}

/*
    Calcula si el npc esta en peligro. 
    INPUTS -> EntityManager, la entidad y el mapa
    OUTPUT -> True si esta a salvo false si esta en peligro
*/
bool IASystem::calcularDanger(EntityManager& em, Entity& entidad, std::vector<std::vector<int>> mapa) const{

    auto &fisicaComponent = em.fisicas.get(entidad.fisica_key);
    int miposx = fisicaComponent.tileX;
    int miposz = fisicaComponent.tileZ;
    bool esSalva = casillaEsSalva(mapa, em, miposx, miposz);
    // Si la casilla no es ni 0, ni 9 (vacias) ni tampoco esta entre 10 y 17 (powerup) no es una casilla valida a la que ir
    // MENCIONAR MANUEL LOGICA DE MATRIZ
    // if((mapa[miposz][miposx] != 0 && mapa[miposz][miposx] != 9) && !(mapa[miposz][miposx] > 9 && mapa[miposz][miposx] < 18)){
    //     return true;
    // }

    // bool esSalva = false;
    // int nComprobaciones = 3;

    // // Por cada entidad
    // for(Entity entidad : em.getEntities()) {
    //     // De tipo bomba
    //     if(entidad.type == EntityType::BOMBA) {
    //         auto &bombapos = em.fisicas.get(entidad.fisica_key);

            // // Si esta en la misma file y en el otro eje esta a menos de 3
            // if((bombapos.tileX == miposx) && (abs(bombapos.tileZ - miposz) <= nComprobaciones)) {
            //     // En principio no esta a salvo pero
            //     esSalva = true;

            //     // Revisa que la casilla tenga bloques adyacentes nComprobaciones rango
            //     for(int i=1; i<nComprobaciones; i++) {

            //         // Comprueba que no se salga del mapa si se intenta comprobar una esquina
            //         if(miposz+i < mapa.size() && miposz-i >= 0 && miposx < mapa[0].size() && miposx >= 0) {

            //             // Si es bomba arriba o abajo
            //             if(mapa[miposz+i][miposx] == 7) {
            //                 break;
            //             }
            //             if(mapa[miposz-i][miposx] == 7) {
            //                 break;
            //             }

            //             // Si es bloque arriba o abajo (hace falta meter los bloques no destruibles tambien, no?)
            //             if(bombapos.tileZ > miposz && mapa[miposz+i][miposx] == 1) {
            //                 esSalva= false;
            //                 break;
            //             }
            //             if(bombapos.tileZ < miposz && mapa[miposz-i][miposx] == 1) {
            //                 esSalva= false;
            //                 break;
            //             }
            //         }
            //     }
            // }
            // // Si esta en la misma columna repite el proceso de arriba
            // if(bombapos.tileZ == miposz && abs(bombapos.tileX - miposx) <= nComprobaciones) {
            //     esSalva = true;
            //     for(int i=1; i<nComprobaciones; i++) {
            //         if(mapa[miposz][miposx+i] == 7) {
            //             break;
            //         }
            //         if(mapa[miposz][miposx-i] == 7) {
            //             break;
            //         }
            //         if(bombapos.tileX > miposx && mapa[miposz][miposx+i] == 1) {
            //             esSalva = false;
            //             break;
            //         }
            //         if(bombapos.tileX < miposx && mapa[miposz][miposx-i] == 1) {
            //             esSalva = false;
            //             break;
            //         }
            //     }
            // }

    




    //     }
    // }
    // if(!esSalva){
    //     std::cout<<"Estoy en peligro\n";
    // }else{
    //     std::cout<<"Estoy a salvo\n";
    // }
    

//     // True si esta a salvo, false si esta en peligro
    return !esSalva;
}

/*
    Calcula la distancia hacia la bomba mas cercana 
    INPUTS -> EntityManager y la entidad
    OUTPUT -> Float de la distancia mas cercana (max 244 -> 300)
*/
float IASystem::calcularBombaCercana(EntityManager& em, Entity& entidad) const{
    if(em.getEntitiesByType(EntityType::BOMBA).size() <= 0) return 300;

    auto &fisicaComponent = em.fisicas.get(entidad.fisica_key);
    int miposx = fisicaComponent.tileX;
    int miposz = fisicaComponent.tileZ;
    float distancia = 300;
    for(Entity bomba : em.getEntitiesByType(EntityType::BOMBA)) {
        int x = em.fisicas.get(bomba.fisica_key).tileX;
        int z = em.fisicas.get(bomba.fisica_key).tileZ;
        float res = ((x-miposx)*(x-miposx))+((z-miposz)*(z-miposz));
        if(distancia > res) distancia = res;
    }
    return distancia;
}

/*
    Calcula la distancia hacia la casilla a la que quiere ir
    INPUTS -> EntityManager, la entidad y el mapa
    OUTPUT -> Float de la distancia a la bomba mas cercana (max 244 -> 300)
*/
float IASystem::calcularDistanciaToTarget(EntityManager& em, Entity& entidad) const{
    auto &iaComponent = em.ia.get(entidad.ia_key);
    if(iaComponent.camino.empty()) return 300;
    auto &fisicaComponent = em.fisicas.get(entidad.fisica_key);

    int miposx = fisicaComponent.tileX;
    int miposz = fisicaComponent.tileZ;
    
    int x = iaComponent.camino.back()->getTo()->getPosX();
    int z = iaComponent.camino.back()->getTo()->getPosY();

    return ((x-miposx)*(x-miposx))+((z-miposz)*(z-miposz));
}

/*
    Calcula si ha llegado ya al tile objetivo
    INPUTS -> EntityManager, la entidad
    OUTPUT -> True si esta ha llegado false si no ha llegado
*/
bool IASystem::calcularPosToTarget(EntityManager& em, Entity& entidad) const{
    auto &iaComponent = em.ia.get(entidad.ia_key);
    // if(iaComponent.camino.empty()) return false;
    // auto &fisicaComponent = em.fisicas.get(entidad.fisica_key);
    bool ret = false;
    // if(iaComponent.camino.back()->getTo()->getPosX() == fisicaComponent.tileX && iaComponent.camino.back()->getTo()->getPosY() == fisicaComponent.tileZ) {
    if(iaComponent.distanceToTarget <= 0) {
        ret = true;
    }
    return ret;
}

/*
    METODO A COMENTAR
*/
bool IASystem::casillaEsSalva(std::vector<std::vector<int>> mapa, EntityManager& em, int miposx, int miposz) const{

    // Si la casilla no es ni 0, ni 9 (vacias) ni tampoco esta entre 10 y 17 (powerup) no es una casilla valida a la que ir
    // MENCIONAR MANUEL LOGICA DE MATRIZ
    if((mapa[miposz][miposx] != 0 && mapa[miposz][miposx] != 9) && !(mapa[miposz][miposx] > 9 && mapa[miposz][miposx] < 18)){
        return false;
    }

    bool esSalva = true;
    int nComprobaciones = 3;

    // Por cada entidad
    for(Entity entidad : em.getEntities()) {
        // De tipo bomba
        if(entidad.type == EntityType::BOMBA) {
            auto &bombapos = em.fisicas.get(entidad.fisica_key);

            // Si esta en la misma file y en el otro eje esta a menos de 3
            if(bombapos.tileX == miposx && abs(bombapos.tileZ - miposz) <= nComprobaciones) {
                // En principio no esta a salvo pero
                esSalva= false;

                // Revisa que la casilla tenga bloques adyacentes nComprobaciones rango
                for(int i=1; i<nComprobaciones; i++) {

                    // Comprueba que no se salga del mapa si se intenta comprobar una esquina
                    if(miposz+i < mapa.size() && miposz-i >= 0 && miposx < mapa[0].size() && miposx >= 0) {

                        // Si es bomba arriba o abajo
                        if(mapa[miposz+i][miposx] == 7) {
                            break;
                        }
                        if(mapa[miposz-i][miposx] == 7) {
                            break;
                        }

                        // Si es bloque arriba o abajo (hace falta meter los bloques no destruibles tambien, no?)
                        if(bombapos.tileZ > miposz && mapa[miposz+i][miposx] == 1) {
                            esSalva= true;
                            break;
                        }
                        if(bombapos.tileZ < miposz && mapa[miposz-i][miposx] == 1) {
                            esSalva= true;
                            break;
                        }
                    }
                }
            }
            // Si esta en la misma columna repite el proceso de arriba
            if(bombapos.tileZ == miposz && abs(bombapos.tileX - miposx) <= nComprobaciones) {
                esSalva= false;
                for(int i=1; i<nComprobaciones; i++) {
                    if(mapa[miposz][miposx+i] == 7) {
                        break;
                    }
                    if(mapa[miposz][miposx-i] == 7) {
                        break;
                    }
                    if(bombapos.tileX > miposx && mapa[miposz][miposx+i] == 1) {
                        esSalva= true;
                        break;
                    }
                    if(bombapos.tileX < miposx && mapa[miposz][miposx-i] == 1) {
                        esSalva= true;
                        break;
                    }
                }
            }
        }
    }

    // True si esta a salvo, false si esta en peligro
    return esSalva;
}

/*
    Calcula si tiene una casilla a la que ir en caso de poner una bomba en ese lugar en un rango de x
    INPUTS -> 
    OUTPUT -> 
*/
bool IASystem::calcularCanEscapeAfterBomb(EntityManager& em, Entity& entidad, std::vector<std::vector<int>> mapa){
    auto &iaComponent = em.ia.get(entidad.ia_key);
    auto &fisicaComponent = em.fisicas.get(entidad.fisica_key);
    int miposx = fisicaComponent.tileX;
    int miposz = fisicaComponent.tileZ;
    std::vector<std::vector<Conexion*>> caminosPosibles;
    std::vector<Conexion*> caminoAux;  
    SimpleHeuristic heuristic; 
    if(!iaComponent.hasHuidaPath){              //Si no estas huyendo busca mas caminos
        for(int w=1;w<K_rondas;w++){            //Desde cerca a lejos, sin contar tu porpio tile
            for(int i=miposz-w;i<=miposz+w;i++){
                for(int j=miposx-w;j<=miposx+w;j++){
                    
                    if(i < mapa.size() && i >= 0 && j < mapa[0].size() && j >= 0 ){// Compruebo que estoy en el mapa
                        if(i==miposz-w || i==miposz+w){                 //Si estoy en la fila arriba o abajo compruebo
                            if(w > 3 && casillaEsSalva(mapa, em, j,i)) {
                                caminoAux = encontrarCamino(miposz,miposx, i,j, heuristic);
                                if(caminoAux.size() > 0){
                                    caminosPosibles.push_back(caminoAux);
                                }
                                // caminosPosibles.push_back(encontrarCamino(miposz,miposx, i,j, heuristic));

                            } else if ( j!= miposx && casillaEsSalva(mapa, em, j,i)) {
                                caminoAux = encontrarCamino(miposz,miposx, i,j, heuristic);
                                if(caminoAux.size() > 0){
                                    caminosPosibles.push_back(caminoAux);
                                }
                                // caminosPosibles.push_back(encontrarCamino(miposz,miposx, i,j, heuristic));

                            }
                        }else if(j==miposx-w || j==miposx+w){           //Si estoy en la columna de izq o dcha compruebo
                            if(w > 3 && casillaEsSalva(mapa, em, j,i)) {
                                caminoAux = encontrarCamino(miposz,miposx, i,j, heuristic);
                                if(caminoAux.size() > 0){
                                    caminosPosibles.push_back(caminoAux);
                                }
                                // caminosPosibles.push_back(encontrarCamino(miposz,miposx, i,j, heuristic));   

                            } else if ( i!=miposz && casillaEsSalva(mapa, em, j,i)) {
                                caminoAux = encontrarCamino(miposz,miposx, i,j, heuristic);
                                if(caminoAux.size() > 0){
                                    caminosPosibles.push_back(caminoAux);
                                }
                                // caminosPosibles.push_back(encontrarCamino(miposz,miposx, i,j, heuristic));   
    
                            }
                        }
                    }                    
                }
            }
            if(!caminosPosibles.empty()){
                iaComponent.caminoHuida = caminosPosibles[generarNumeroAleatorio(0, caminosPosibles.size()-1)];
                break;
            }   
        }
    }    
    return !iaComponent.caminoHuida.empty();
}

/*

*/
float IASystem::calcularDistanceTraveled(EntityManager& em, Entity& entidad){
    auto &iaComponent = em.ia.get(entidad.ia_key);
    return iaComponent.totalPathDistance-iaComponent.camino.size();
}

// Actualiza el camino y calcula la velocidad hacia el próximo nodo
void IASystem::actualizarCamino(EntityManager &em, Entity &entidad)
{
    auto &iaComponent = em.ia.get(entidad.ia_key);

    // MiVector2 posicionNpc = posNpcByID(em);
    // int posNPCTileX = posicionNpc.x;
    // int posNPCTileY = posicionNpc.y;
    auto &fisica = em.fisicas.get(entidad.fisica_key);
    int posNPCTileX = fisica.tileZ;
    int posNPCTileY = fisica.tileX;

    if (iaComponent.camino.empty())
    {
        fisica.vx = 0;
        fisica.vz = 0; //velocidad = {0, 0}; // Sin camino, no se mueve
        return;
    }

    // Extraemos los nodos del camino
    MiVector2 nodoActual = {static_cast<float>(iaComponent.camino.at(0)->getFrom()->getPosX()),
                            static_cast<float>(iaComponent.camino.at(0)->getFrom()->getPosY())};
    MiVector2 nodoSiguiente = {static_cast<float>(iaComponent.camino.at(0)->getTo()->getPosX()),
                               static_cast<float>(iaComponent.camino.at(0)->getTo()->getPosY())};

    // Si estamos en el nodo actual, avanzamos al siguiente
    if (posNPCTileX == nodoSiguiente.x && posNPCTileY == nodoSiguiente.y)
    {
        std::cout << "Nodos restantes en el camino:\n";
        for (const auto& nodo : iaComponent.camino)
        {
            std::cout << "(" << nodo->getFrom()->getPosX() << ", " << nodo->getFrom()->getPosY() << ") -> "
                    << "(" << nodo->getTo()->getPosX() << ", " << nodo->getTo()->getPosY() << ")\n";
        }
        std::cout << "----------------------------\n";

        iaComponent.camino.erase(iaComponent.camino.begin()); // Eliminamos el nodo visitado

        if (iaComponent.camino.empty())
        {
            if(!iaComponent.hasHuidaPath){
                iaComponent.inPositionToPlaceBomb = true;
            }
            
            iaComponent.hasHuidaPath = false;
        }
    }

    // Calculamos la dirección del movimiento hacia el nodo siguiente
    MiVector2 direccion = {nodoSiguiente.x - posNPCTileX, nodoSiguiente.y - posNPCTileY};

    // Limitamos el movimiento a los ejes cardinales
    if (direccion.x != 0)
    {
        if (direccion.x > 0)
            direccion.x = 0.15;
        else
            direccion.x = -0.15;

        direccion.y = 0; // Forzar movimiento solo en X
    }
    else if (direccion.y != 0)
    {
        if (direccion.y > 0)
            direccion.y = 0.15;
        else
            direccion.y = -0.15;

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