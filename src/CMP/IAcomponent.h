#pragma once

// #include "../utils/bt.h"
#include "../utils/utility.h"
#include "../utils/graph.h"

struct iaComponent {
    bool tieneBT{};

    // std::shared_ptr<Sequence> root;
    // std::shared_ptr<Selector> selector;
    // std::shared_ptr<Sequence> sequence;
    // std::shared_ptr<Condition> condition;
    // std::shared_ptr<Act> act1;
    // std::shared_ptr<Act> act2;
    // std::shared_ptr<Act> act3;
    // std::shared_ptr<Act> act4;

    float elapsedTime{0.0f};
    float tiempoEntreBombas{0.3f};   // Duración en segundos de la explosión

    float waitedTime{0.0f};
    float tiempoEsperando{5.0f};   // Duración en segundos de la explosión

    /*
        ===================> COSAS DEL UTILITY <===================
    */
    // Variables dinámicas del juego (pueden cambiar en tiempo real)
    float dangerLevel{0.8f};        // Nivel de peligro actual (0.0 a 1.0)
    float distanceToBomb{5.0f};     // Distancia a la bomba más cercana
    float distanceToTarget{10.0f};  // Distancia al objetivo
    //float distanceToNextNode{2.0f}; // Distancia al siguiente nodo del camino
    float distanceTraveled{0.0f};    // Distancia caminada
    float totalPathDistance{0.0f};  // Distancia total del camino
    bool hasPath{false};            // Indica si ya hay un camino calculado
    bool inPositionToPlaceBomb{false};  // Si el NPC está en posición para poner bomba
    bool canEscapeAfterBomb{true};  // Si puede escapar después de poner una bomba
    bool hasHuidaPath{false};       // Indica si ya hay un camino de huida calculado

    // Crear el nodo raíz de la izquierda (gestión del A*)
    UtilitySelector astarSelector;

    // Crear hijos del nodo izquierdo
    std::shared_ptr<Action> crearCaminoHuida; 
    std::shared_ptr<Action> crearCaminoIda;     
    std::shared_ptr<Action> waitLeft;           

    // Agregar hijos al selector del A*
    //astarSelector.addAction(crearCaminoHuida);
    //astarSelector.addAction(crearCaminoIda);
    //astarSelector.addAction(waitLeft);

    // Crear el nodo raíz de la derecha (gestión de acciones)
    UtilitySelector actionsSelector;

    // Crear hijos del nodo derecho
    std::shared_ptr<Action> moverNPC;
    std::shared_ptr<Action> colocarBomba;
    std::shared_ptr<Action> waitRight;


    std::vector<Conexion*>  camino;
    std::vector<Conexion*>  caminoHuida;
    std::vector<std::vector<int>> casillaVisitada;

    //debuggerIA
    int estadoDebugger{0};
    float dondeVoyX{0};
    float dondeVoyZ{0};
    float buscoCaminoX{0};
    float buscoCaminoZ{0};
    float siguienteCaminoX{0};
    float siguienteCaminoZ{0};

    std::vector<float> camx;
    std::vector<float> camz;
   
    float waitsUsados{0}; 

    //Variable para el scheduler
    int sliceStep{0};
};




