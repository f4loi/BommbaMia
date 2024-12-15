#include "juego.h"
#include "../gameplay/mecanicas.h"
#include "../../ENGINES/IAEngine/graph.h"
#include "../../ENGINES/IAEngine/astar.h"





/* 
    Constructor. Crea el motor tambien y pone la variable de juego a true. Relacion de aspecto 16:9
    */
Juego::Juego() : motorRaylib(ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia")), jugando(true) {}

/*
    Destructor
    */
Juego::~Juego() {
    motorRaylib.closeMotor(); 
}

/*
    Inicializador del juego. En este momento crea dos entidades e inicializa el motor grafico.
    */
void Juego::iniciar() {
    // Inicialización del juego, carga de entidades, etc.
    // Si se requiere, crea algunas entidades y asigna sus componentes
    Entity &player = em.createEntity(EntityType::PLAYER);
    fisicaComponent fisicaJugador{0.0f, 0.0f, 0.0f}; // Posición inicial
    renderComponent renderJugador{2.0f, BLUE};           // Tamaño y color
    em.createEntityComponents(player, fisicaJugador, renderJugador);

    // Puedes crear más entidades (NPCs, obstáculos, etc.) aquí
    Entity &npc = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc{5.0f, 0.0f, 5.0f}; // Posición del NPC
    renderComponent renderNpc{1.5f, RED};        // Tamaño y color
    em.createEntityComponents(npc, fisicaNpc, renderNpc);


    Grafo grafo;
    grafo.inicializar(); // Aquí creas el grafo con nodos y conexiones
    
    // Suponiendo que grafo ya se ha inicializado
    Nodo* start = grafo.getNodoById(0);    // nodo con ID 0, por ejemplo
    Nodo* goal = grafo.getNodoById(93);   // otro nodo que sepas que existe

    // Usar una heurística simple (distancia estimada)
    class SimpleHeuristic : public Heuristics {
    public:
        double estimate(Nodo* current, Nodo* goal) const override {
            return 0;  // Heurística trivial, equivalente a Dijkstra.
        }
    };

    SimpleHeuristic heuristic;
    auto path = AStar::pathfindAStar(grafo, start, goal, heuristic);

    // Mostrar el resultado en consola
    if (path.empty()) {
        std::cout << "No se encontró un camino." << std::endl;
    } else {
        std::cout << "Camino encontrado: " << std::endl;
        for (auto connection : path) {
            std::cout << connection->getFrom()->getId() << " -> "
                    << connection->getTo()->getId() << " (Cost: "
                    << connection->getCoste() << ")" << std::endl;
        }
    }




    motorRaylib.iniciarMotor();
}

/*
    BUCLE DE JUEGO. 
    El orden del bucle tiene que ser:
                            -> REVISAR INPUTS       (gameplay)
                            -> UPDATE PLAYER        (gameplay) [ambos se pueden unir en una sola llamada para simplificar]
                            -> REVISA FISICAS PJ    (fisicas)
                            -> UPDATE IA            (ia)
                            -> REVISA FISICAS NPC   (fisicas)
                            -> RENDER               (motorGrafico)
    */
void Juego::game() {   
    while (motorRaylib.run() && jugando)
    {
        gameplay(em);
        motorRaylib.empezarEscena(); 
        motorRaylib.gameRender(em);
        motorRaylib.acabarEscena(); 
    }
}

// // Crear el grafo
//     Graph graph;
//     Node* nodeA = graph.createNode(1);
//     Node* nodeB = graph.createNode(2);
//     Node* nodeC = graph.createNode(3);
//     Node* nodeD = graph.createNode(4);

//     nodeA->addConnection(nodeB, 1.0);
//     nodeB->addConnection(nodeC, 2.0);
//     nodeA->addConnection(nodeC, 2.5);
//     nodeC->addConnection(nodeD, 1.0);

//     // Usar una heurística simple (distancia estimada)
//     class SimpleHeuristic : public Heuristic {
//     public:
//         double estimate(Node* current, Node* goal) const override {
//             return 0;  // Heurística trivial, equivalente a Dijkstra.
//         }
//     };

//     SimpleHeuristic heuristic;
//     auto path = AStar::pathfindAStar(graph, nodeA, nodeD, heuristic);

//     // Mostrar el resultado en consola
//     if (path.empty()) {
//         std::cout << "No se encontró un camino." << std::endl;
//     } else {
//         std::cout << "Camino encontrado: " << std::endl;
//         for (auto connection : path) {
//             std::cout << connection->getFromNode()->getId() << " -> "
//                       << connection->getToNode()->getId() << " (Cost: "
//                       << connection->getCost() << ")" << std::endl;
//         }
//     }