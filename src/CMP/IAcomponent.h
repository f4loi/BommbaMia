#pragma once

#include "../utils/utility.h"
#include "../utils/graph.h"

/**
 * @brief Componente de IA.
 *
 * Define los parámetros y variables necesarios para la inteligencia artificial de una entidad.
 * Incluye información relacionada con el comportamiento, tiempo, distancias y estrategias (como
 * la planificación de caminos y acciones) mediante selectores y acciones para el A* y otras lógicas.
 */
struct iaComponent {
    bool tieneBT{};  ///< Indica si la entidad dispone de un árbol de comportamiento (BT).

    // Comentarios de ejemplo para la lógica basada en BT (actualmente comentada):
    // std::shared_ptr<Sequence> root;      ///< Nodo raíz del árbol de comportamiento.
    // std::shared_ptr<Selector> selector;    ///< Selector del árbol de comportamiento.
    // std::shared_ptr<Sequence> sequence;    ///< Secuencia de acciones.
    // std::shared_ptr<Condition> condition;  ///< Condición para evaluar en el árbol.
    // std::shared_ptr<Act> act1;             ///< Primera acción.
    // std::shared_ptr<Act> act2;             ///< Segunda acción.
    // std::shared_ptr<Act> act3;             ///< Tercera acción.
    // std::shared_ptr<Act> act4;             ///< Cuarta acción.

    float elapsedTime{0.0f};        ///< Tiempo transcurrido desde la última acción.
    float tiempoEntreBombas{0.3f};    ///< Tiempo mínimo en segundos entre colocación de bombas.

    float waitedTime{0.0f};         ///< Tiempo que ha esperado la IA.
    float tiempoEsperando{5.0f};      ///< Tiempo máximo de espera en segundos.

    // Variables dinámicas del juego (utility):
    float dangerLevel{0.8f};        ///< Nivel de peligro actual (0.0 a 1.0).
    float distanceToBomb{5.0f};     ///< Distancia a la bomba más cercana.
    float distanceToTarget{10.0f};  ///< Distancia al objetivo.
    float distanceTraveled{0.0f};   ///< Distancia total recorrida.
    float totalPathDistance{0.0f};  ///< Distancia total del camino calculado.
    bool hasPath{false};            ///< Indica si ya existe un camino calculado.
    bool inPositionToPlaceBomb{false};  ///< Indica si la entidad está en posición para colocar una bomba.
    bool canEscapeAfterBomb{true};  ///< Indica si la entidad puede escapar después de colocar una bomba.
    bool hasHuidaPath{false};       ///< Indica si ya se ha calculado un camino de huida.

    // Gestión del A* y planificación de caminos:
    UtilitySelector astarSelector;  ///< Selector utilizado para la planificación de caminos con A*.

    // Hijos para el selector del A*:
    std::shared_ptr<Action> crearCaminoHuida;  ///< Acción para crear un camino de huida.
    std::shared_ptr<Action> crearCaminoIda;     ///< Acción para crear un camino hacia el objetivo.
    std::shared_ptr<Action> waitLeft;           ///< Acción de espera para la rama izquierda.

    // Selector de acciones (gestión de comportamientos):
    UtilitySelector actionsSelector;  ///< Selector para las acciones de la entidad.

    // Hijos del selector de acciones:
    std::shared_ptr<Action> moverNPC;       ///< Acción para mover al NPC.
    std::shared_ptr<Action> colocarBomba;     ///< Acción para colocar una bomba.
    std::shared_ptr<Action> waitRight;        ///< Acción de espera para la rama derecha.

    // Variables para la planificación de caminos:
    std::vector<Conexion*> camino;      ///< Camino calculado para alcanzar el objetivo.
    std::vector<Conexion*> caminoHuida; ///< Camino calculado para escapar.
    std::vector<std::vector<int>> casillaVisitada; ///< Matriz que indica las casillas visitadas en el camino.

    // Variables de depuración de la IA:
    int estadoDebugger{0};     ///< Estado actual del depurador de IA.
    float dondeVoyX{0};        ///< Posición X a la que se dirige la IA.
    float dondeVoyZ{0};        ///< Posición Z a la que se dirige la IA.
    float buscoCaminoX{0};     ///< Coordenada X al buscar un camino.
    float buscoCaminoZ{0};     ///< Coordenada Z al buscar un camino.
    float siguienteCaminoX{0}; ///< Coordenada X del siguiente nodo del camino.
    float siguienteCaminoZ{0}; ///< Coordenada Z del siguiente nodo del camino.
    std::vector<float> camx;   ///< Historial de coordenadas X durante el camino.
    std::vector<float> camz;   ///< Historial de coordenadas Z durante el camino.
   
    float waitsUsados{0};      ///< Cantidad de tiempos de espera utilizados.

    // Variable para el scheduler:
    int sliceStep{0};          ///< Paso actual en la ejecución programada (scheduler).
};
