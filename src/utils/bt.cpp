#include "bt.h"
#include "../Sys/IAsystem.h"            // ahora sí puedes incluir IASystem
#include "../Sys/Enemy.h"
#include "../AlmondGE/EntityManager.h"   // y EntityManager
#include "../CMP/Entity.h"
#include "../Sys/MapSystem.h"
#include "../Sys/BombSystem.h"
#include <cmath>



/*====================== HEURISTICS ====================================*/
// Heurística simple
class SimpleHeuristic : public Heuristics
{
public:
    double estimate(Nodo *current, Nodo *goal) const override
    {
        return 0;
    }
};

SimpleHeuristic heuristic;
std::vector<std::vector<int>> casillasDisponibles;



// Implementación de Sequence
bool Sequence::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e, IASystem& iaSystem, MapSystem& mapsystem, BombSystem& bombsystem) {
    // std::cout << "EJECUTO NODO SECUENCIA\n";
    for (const auto& child : children) {
        if (!child->run(mapa, em, e, iaSystem, mapsystem, bombsystem)) {
            return false; // Fracaso si uno de los hijos falla
        }
    }
    return true; // Éxito si todos los hijos tienen éxito
}

// Implementación de Selector
bool Selector::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e, IASystem& iaSystem, MapSystem& mapsystem, BombSystem& bombsystem) {
    // std::cout << "EJECUTO NODO SELECTOR\n";
    for (const auto& child : children) {
        if (child->run(mapa, em, e, iaSystem, mapsystem, bombsystem)) {
            return true; // Éxito si uno de los hijos tiene éxito
        }
    }
    return false; // Fracaso si ninguno tiene éxito
}

bool casillaEsSalva(std::vector<std::vector<int>> mapa, EntityManager& em, int miposx, int miposz){
    if(mapa[miposz][miposx] != 0 && mapa[miposz][miposx] != 9 && !(mapa[miposz][miposx] > 9 && mapa[miposz][miposx] < 18)){
        return false;
    }
    bool r = true;
    int nComprobaciones = 3;
    for(Entity e : em.getEntities()) {
        if(e.type == EntityType::BOMBA) {
            auto &bombapos = em.fisicas.get(e.fisica_key);

            //SI LA BOMBA ESTA EN LA MISMA FILA QUE EL NPC
            if(bombapos.tileX == miposx && abs(bombapos.tileZ - miposz) <= nComprobaciones) {
                // std::cout<<"TENGO UNA BOMBA ARRIBA O ABAJO\n";
                r = false;
                for(int i=1; i<nComprobaciones; i++) {
                    if(miposz+i < mapa.size() && miposz-i >= 0 && miposx < mapa[0].size() && miposx >= 0) {
                        if(mapa[miposz+i][miposx] == 7) {
                            // std::cout<<"TENGO UNA BOMBA ABAJO\n";
                            break;
                        }
                        if(mapa[miposz-i][miposx] == 7) {
                            // std::cout<<"TENGO UNA BOMBA ARRIBA\n";
                            break;
                        }
                        if(bombapos.tileZ > miposz && mapa[miposz+i][miposx] == 1) {
                            // std::cout<<"TENGO UN MURO ABAJO\n";
                            r = true;
                            break;
                        }
                        if(bombapos.tileZ < miposz && mapa[miposz-i][miposx] == 1) {
                            // std::cout<<"TENGO UN MURO ARRIBA\n";
                            r = true;
                            break;
                        }
                    }
                }
            }
            if(bombapos.tileZ == miposz && abs(bombapos.tileX - miposx) <= nComprobaciones) {
                // std::cout<<"TENGO UNA BOMBA IZQUIERDA O DERECHA\n";
                r = false;
                for(int i=1; i<nComprobaciones; i++) {
                    if(mapa[miposz][miposx+i] == 7) {
                        // std::cout<<"TENGO UNA BOMBA DERECHA\n";
                        break;
                    }
                    if(mapa[miposz][miposx-i] == 7) {
                        // std::cout<<"TENGO UNA BOMBA IZQUIERDA\n";
                        break;
                    }
                    if(bombapos.tileX > miposx && mapa[miposz][miposx+i] == 1) {
                        // std::cout<<"TENGO UN MURO DERECHA\n";
                        r = true;
                        break;
                    }
                    if(bombapos.tileX < miposx && mapa[miposz][miposx-i] == 1) {
                        // std::cout<<"TENGO UN MURO IZQUIERDA\n";
                        r = true;
                        break;
                    }
                }
            }
        }
    }
    // std::cout<<"El estado de la condicion es: "<<r<<"\n";

    return r;
}

// Implementación de Condition
Condition::Condition(ConditionType ctype) : conditionType(ctype) {}

bool Condition::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e, IASystem& iaSystem, MapSystem& mapsystem, BombSystem& bombsystem) {
    // std::cout<<"Ejecuto condicion\n";
    auto &fisicamia = em.fisicas.get(e.fisica_key);
    int miposx = fisicamia.tileX;
    int miposz = fisicamia.tileZ;

    return casillaEsSalva(mapa, em, miposx, miposz);
}
std::vector<Conexion*> npcPath;
std::vector<std::vector<int>> casillaVisitada;

void bt::limpiarNpcPath(){
    npcPath.clear();
}
// Implementación de Act
Act::Act(ActionType type) : actionType(type) {}


double euclideanDistance(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

MiVector2 aDondeHuyo(std::vector<std::vector<int>> mapa, int estoyx, int estoyz, EntityManager& em){
    // double distance = 100;
    // double distanceNueva = 100;
    float rx = 0;
    float rz = 0;
    bool r = false;
    int rondo = 5;
    bool casillaNoAccesible = true;

    for(int w=0;w<rondo;w++){
        for(int i=estoyz-w;i<=estoyz+w;i++){
            for(int j=estoyx-w;j<=estoyx+w;j++){

                for(int h=0;h<casillaVisitada.size();h++){
                    if(casillaVisitada[h] == std::vector<int>{i,j}){
                        casillaNoAccesible = false;
                    }else{
                        casillaNoAccesible = true;
                    }
                }
                if(casillaNoAccesible) {
                    if(i < mapa.size() && i >= 0 && j < mapa[0].size() && j >= 0 ){
                        if(i==estoyz-w || i==estoyz+w){
                            r = casillaEsSalva(mapa, em, j,i);
                            if(r == true){
                                rx = i;
                                rz = j;
                                break;
                            }
                        }else if(j==estoyx-w || j==estoyx+w){
                            r = casillaEsSalva(mapa, em, j,i);
                            if(r == true){
                                rx = i;
                                rz = j;
                                break;
                            }
                        }
                    }
                }   

                    
                
            }
            if(r == true){
                break;
            }
        }
        if(r == true){
            break;
        }
    }
    return {rx, rz};
}

std::vector<std::vector<Conexion*>> caminosPosibles;

int mirarCasillaRodeada(int estoyx, int estoyz, std::vector<std::vector<int>> mapa){
    int cantidadDeBloques = 0;
    for(int i=1; i<=3; i++){
        if(estoyx+i < mapa.size() && estoyx-i >= 0){
            if(mapa[estoyx+i][estoyz] == 2 || (mapa[estoyx+i][estoyz] > 109 && mapa[estoyx+i][estoyz] <118)){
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
            if(mapa[estoyx-i][estoyz] == 2 || (mapa[estoyx-i][estoyz] > 109 && mapa[estoyx-i][estoyz] <118)){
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
        }
        if(estoyz+i < mapa[0].size() && estoyz-i >= 0){
            
            if(mapa[estoyx][estoyz+i] == 2 || (mapa[estoyx][estoyz+i] > 109 && mapa[estoyx][estoyz+i] <118)){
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
            if(mapa[estoyx][estoyz-i] == 2 || (mapa[estoyx][estoyz-i] > 109 && mapa[estoyx][estoyz-i] <118)){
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
        }
    }
    return cantidadDeBloques;
}

std::vector<Conexion*> aDondeVoy(std::vector<std::vector<int>> mapa, int estoyx, int estoyz, EntityManager& em, IASystem& iasystem){
    std::vector<Conexion*> camino;
    casillasDisponibles.clear();
    caminosPosibles.clear();
    float rx = 0;
    float rz = 0;
    bool r = false;
    int rondo = 7;

    

    for(int w=rondo;w>0;w--){
        for(int i=estoyz-w;i<=estoyz+w;i++){
            for(int j=estoyx-w;j<=estoyx+w;j++){
                if(i < mapa.size() && i >= 0 && j < mapa[0].size() && j >= 0 ){
                    if(i==estoyz-w || i==estoyz+w){
                        if(casillaEsSalva(mapa, em, j,i)){
                            rx = i;
                            rz = j;

                            camino = iasystem.encontrarCamino(estoyz, estoyx, rx, rz, heuristic);
                            //SI ASTAR FUNCIONA
                            if(!camino.empty()){
                                r = true;
                                casillasDisponibles.push_back({static_cast<int>(rx), static_cast<int>(rz)});
                                caminosPosibles.push_back(camino);
                            }
                                
                            //break;
                        }
                    }else if(j==estoyx-w || j==estoyx+w){
                        if(casillaEsSalva(mapa, em, j,i)){
                            rx = i;
                            rz = j;

                            camino = iasystem.encontrarCamino(estoyz, estoyx, rx, rz, heuristic);
                            //SI ASTAR FUNCIONA
                            if(!camino.empty()){
                                r = true;
                                casillasDisponibles.push_back({static_cast<int>(rx), static_cast<int>(rz)});
                                caminosPosibles.push_back(camino);
                            }

                            //break;
                        }
                    }
                }
            }
        }
        if(r == true){ break; }
    }
    std::vector<int> puntuacionesDeCasillas;
    //SIGUIENTE PASO
    for(int i=0; i<casillasDisponibles.size(); i++){
        puntuacionesDeCasillas.push_back(mirarCasillaRodeada(casillasDisponibles[i][0], casillasDisponibles[i][1], mapa));        
    }
    int cualAux = 0;
    int masPuntuacion = 0;
    //HACER -> SI ES UNA SOLA CASILLA HACER UN BRAKE PAHORRAR
    for(int i=0; i<puntuacionesDeCasillas.size(); i++){
        if(puntuacionesDeCasillas[i] > masPuntuacion){
            cualAux = i;
            masPuntuacion = puntuacionesDeCasillas[i];
        }
    }
    // if(casillasDisponibles[cualAux][0] == estoyz && casillasDisponibles[cualAux][1] == estoyx){
    //     camino.clear();
    //     return camino;
    // }
    return caminosPosibles[cualAux];
}

bool Act::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e, IASystem& iaSystem, MapSystem& mapsystem, BombSystem& bombsystem) {
    // Manejo de acciones con un switch
    Enemy enemy;
    switch (actionType) {
        case ActionType::PonerseACubierto:{
            // std::cout << "ACCIÓN: Ponerse a cubierto\n";

            auto &fisicamia = em.fisicas.get(e.fisica_key);
            int miposx = fisicamia.tileX;
            int miposz = fisicamia.tileZ;

            //DECIDO DONDE ME PONGO A CUBIERTO
            

            if (npcPath.empty()){
                MiVector2 destino = aDondeHuyo(mapa, miposx, miposz, em);
                // std::cout << "Buscando Camino" << std::endl;
                npcPath = iaSystem.encontrarCamino(miposz,miposx, destino.x,destino.y, heuristic);
                if(npcPath.empty()){
                    casillaVisitada.push_back({static_cast<int>(destino.x), static_cast<int>(destino.y)});
                }else{
                    casillaVisitada.clear();
                }
            } else {
                enemy.actualizarCamino(npcPath, em, e);
                enemy.toMove(em, e);
                enemy.update(em);
                // std::cout << "Camino encontrado: " << std::endl;
                // for (auto connection : npcPath)
                // {
                //     std::cout << connection->getFrom()->getId() << " -> "
                //               << connection->getTo()->getId()
                //               << " (Cost: " << connection->getCoste() << ")" << std::endl;
                // }
                return false;
            }
            return true;
        }
        case ActionType::CrearCamino: {
            // std::cout << "ACCIÓN: Ir al destino\n";
            auto &fisicamia = em.fisicas.get(e.fisica_key);
            int miposx = fisicamia.tileX;
            int miposz = fisicamia.tileZ;
            //DECIDO A DONDE VOY 
            if(npcPath.empty()){
                std::cout << "Buscando Camino" << std::endl;
                npcPath = aDondeVoy(mapa, miposx, miposz, em, iaSystem);

                // auto &iaCmp = em.ia.get(e.ia_key);
                // iaCmp.waitedTime += GetFrameTime(); // GetFrameTime() retorna el tiempo entre frames en segundos
                // // Verificar si ha pasado el tiempo de explosión
                // if (iaCmp.waitedTime >= iaCmp.tiempoEsperando){
                //     enemy.setSpeed({0.0f, 0.0f});
                //     iaCmp.waitedTime = 0;
                // }
            }
            return true;
        }
        case ActionType::IrAlDestino: {
            //DECIDO A DONDE VOY 
            //npcPath = aDondeVoy(mapa, miposx, miposz, em, iaSystem);
            if(!npcPath.empty()){
                // std::cout << "Actualizando Camino " << std::endl;
                enemy.actualizarCamino(npcPath, em, e);
                enemy.toMove(em, e);
                enemy.update(em);
                if(!npcPath.empty()){
                    return false;
                }else{
                    return true;
                }
            }
            return false;
        }
        case ActionType::PonerBomba: {
            // std::cout << "ACCIÓN: Poner bomba\n";
            auto &iaCmp = em.ia.get(e.ia_key);
            // iaCmp.elapsedTime += GetTime();
            iaCmp.elapsedTime += GetFrameTime(); // GetFrameTime() retorna el tiempo entre frames en segundos

            // Verificar si ha pasado el tiempo de explosión
            if (iaCmp.elapsedTime >= iaCmp.tiempoEntreBombas){
                bombsystem.crearBomba(e, em, mapsystem);
                iaCmp.elapsedTime = 0;
            }
            
            return true;
        }
        default: {
            // std::cout << "ACCIÓN: Desconocida\n";
            return false;
        }
    }
}



/*

void encontrarDestino(EntityManager& em, Entity& e, std::vector<std::vector<int>> mapa){
    auto &fisica = em.fisicas.get(e.fisica_key);
    double r = 100.0f;
    int rX = fisica.tileX;
    int rZ = fisica.tileZ;
    for(int i=0; i<mapa.size(); i++){
        for(int j=0; j<mapa[0].size(); j++){
            if(i == fisica.tileX && j == fisica.tileZ){
                //Este nodo no cuenta pq es donde estoy yo
            }
            else {
                //Miro la distancia con este nodo
                //r = euclideanDistance(fisica.tileX, fisica.tileZ, i, j);
                if(r > euclideanDistance(fisica.tileX, fisica.tileZ, i, j)){
                    if(mapa[i][j] == 0 || mapa[i][j] == 9){
                        r = euclideanDistance(fisica.tileX, fisica.tileZ, i, j);
                        rX = i;
                        rZ = j;
                    }
                }
            }
        }
    }

    std::cout<<"La distancia mas cercana es\n";
}*/