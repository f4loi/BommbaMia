#include "IAsystem.h"
#include <iostream>
#include "../utils/bt.h"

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

void IASystem::crearBT(EntityManager& em, Entity& entidad) {

    auto &iacomponent = em.ia.get(entidad.ia_key);

    iacomponent.root = std::make_shared<Sequence>();
    iacomponent.selector  = std::make_shared<Selector>();
    iacomponent.sequence  = std::make_shared<Sequence>();
    iacomponent.condition = std::make_shared<Condition>(ConditionType::EstoyASalvo);
    iacomponent.act1      = std::make_shared<Act>(ActionType::PonerseACubierto);
    iacomponent.act2      = std::make_shared<Act>(ActionType::IrAlDestino);
    iacomponent.act3      = std::make_shared<Act>(ActionType::PonerBomba);
    iacomponent.act4      = std::make_shared<Act>(ActionType::CrearCamino);

    // Construir el árbol
    iacomponent.root->children.push_back(iacomponent.selector);
    iacomponent.root->children.push_back(iacomponent.sequence);

    iacomponent.selector->children.push_back(iacomponent.condition);
    iacomponent.selector->children.push_back(iacomponent.act1);

    iacomponent.sequence->children.push_back(iacomponent.act4);
    iacomponent.sequence->children.push_back(iacomponent.act2);
    iacomponent.sequence->children.push_back(iacomponent.act3);
}

void IASystem::ejecutarBT(EntityManager& em, Entity& entidad, std::vector<std::vector<int>> mapa, MapSystem& mapsys, BombSystem& bombsys) {
    auto &iacomponent = em.ia.get(entidad.ia_key);
    iacomponent.root->run(mapa, em, entidad, *this, mapsys, bombsys);
}