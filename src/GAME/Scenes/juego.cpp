#include "juego.h"
#include "../gameplay/mecanicas.h"
#include "../../ENGINES/IAEngine/graph.h"
#include "../../ENGINES/IAEngine/astar.h"

/* ===================== CONSTRUCTOR Y DESTRUCTOR ===================== */

/*
    Juego::Juego
    -------------
    Constructor que inicializa el motor gráfico y configura el estado del juego como activo.
    Utiliza una resolución de 1280x720 con una relación de aspecto 16:9.
*/
Juego::Juego() : motorRaylib(ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia")), jugando(true) {}

/*
    Juego::~Juego
    --------------
    Destructor que cierra el motor gráfico y libera los recursos asociados.
*/
Juego::~Juego()
{
    motorRaylib.closeMotor();
}

/* ===================== MÉTODO DE INICIALIZACIÓN ===================== */

/*
    Juego::iniciar
    ---------------
    Inicializa el juego creando entidades, configurando el motor gráfico y
    generando un grafo para la IA, con ejemplo de búsqueda de camino utilizando A*.
*/
void Juego::iniciar()
{
    // Creación del jugador
    Entity &player = em.createEntity(EntityType::PLAYER);
    fisicaComponent fisicaJugador{-12.0f, 0.0f, -10.0f}; // Posición inicial
    renderComponent renderJugador{2.0f, BLUE};           // Tamaño y color
    powerUpComponent powerBloque{};                     // Componente de power-up vacío

    em.createEntityComponents(player, fisicaJugador, renderJugador, powerBloque);

    // Inicialización del grafo
    Grafo grafo;
    grafo.inicializar(); // Crea nodos y conexiones del grafo

    // Definición de nodos de inicio y objetivo
    Nodo *start = grafo.getNodoById(0); // Nodo de inicio (ID: 0)
    Nodo *goal = grafo.getNodoById(93); // Nodo objetivo (ID: 93)

    // Heurística simple para A*
    class SimpleHeuristic : public Heuristics
    {
    public:
        double estimate(Nodo *current, Nodo *goal) const override
        {
            return 0; // Heurística trivial (equivalente a Dijkstra)
        }
    };

    SimpleHeuristic heuristic;
    auto path = AStar::pathfindAStar(grafo, start, goal, heuristic);

    // Mostrar el camino encontrado en consola
    if (path.empty())
    {
        std::cout << "No se encontró un camino." << std::endl;
    }
    else
    {
        std::cout << "Camino encontrado: " << std::endl;
        for (auto connection : path)
        {
            std::cout << connection->getFrom()->getId() << " -> "
                      << connection->getTo()->getId() << " (Cost: "
                      << connection->getCoste() << ")" << std::endl;
        }
    }

    // Iniciar el motor gráfico
    motorRaylib.iniciarMotor();
    motorRaylib.dibujaBloquesDestruibles(em);
}

/* ===================== BUCLE PRINCIPAL DEL JUEGO ===================== */

/*
    Juego::game
    -----------
    Bucle principal del juego. Gestiona las mecánicas de gameplay, actualiza las físicas,
    y renderiza el contenido en pantalla.
    Secuencia del bucle:
        1. Revisar entradas y mecánicas del jugador (gameplay).
        2. Actualizar físicas del jugador.
        3. Actualizar IA si es necesario.
        4. Renderizar todos los elementos en pantalla.
*/
void Juego::game()
{
    while (motorRaylib.run() && jugando)
    {
        // Obtiene al jugador y gestiona las mecánicas
        Entity &player = em.getEntityOfType(EntityType::PLAYER);
        gameplay(em, seleccionActual, player); // Procesa inputs y menú

        // Comienza una nueva escena para renderizar
        motorRaylib.empezarEscena();
        

        // Actualiza las físicas de las entidades
        physics.update(em);

        // Renderiza el contenido en pantalla
        motorRaylib.gameRender(em, seleccionActual);

        // Finaliza la escena
        motorRaylib.acabarEscena();
    }
}

/* ===================== CÓDIGO DE EJEMPLO COMENTADO ===================== */

// Ejemplo de grafo y búsqueda de caminos con A*:
// Este código crea un grafo con nodos conectados y utiliza A* para encontrar un camino.
// 
// Graph graph;
// Node* nodeA = graph.createNode(1);
// Node* nodeB = graph.createNode(2);
// Node* nodeC = graph.createNode(3);
// Node* nodeD = graph.createNode(4);

// // Conexiones entre nodos
// nodeA->addConnection(nodeB, 1.0);
// nodeB->addConnection(nodeC, 2.0);
// nodeA->addConnection(nodeC, 2.5);
// nodeC->addConnection(nodeD, 1.0);

// // Heurística trivial para A*
// class SimpleHeuristic : public Heuristic
// {
// public:
//     double estimate(Node* current, Node* goal) const override
//     {
//         return 0; // Heurística trivial (equivalente a Dijkstra)
//     }
// };

// SimpleHeuristic heuristic;
// auto path = AStar::pathfindAStar(graph, nodeA, nodeD, heuristic);

// // Imprimir el resultado
// if (path.empty())
// {
//     std::cout << "No se encontró un camino." << std::endl;
// }
// else
// {
//     std::cout << "Camino encontrado: " << std::endl;
//     for (auto connection : path)
//     {
//         std::cout << connection->getFromNode()->getId() << " -> "
//                   << connection->getToNode()->getId() << " (Cost: "
//                   << connection->getCost() << ")" << std::endl;
//     }
// }
