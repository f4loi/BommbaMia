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
    float peligrosidad{0.0f};
    float distanciaPW{0.0f};
    float pwObtenidos{0.0f};
    float areaNidos{0.0f};
    float bloquesTotales{0.0f};
    float distanciaNPC{0.0f};
    float bombaCercana{0.0f};
    bool  puedePW{false}; // Indica si el NPC puede recoger un powerup
    int idFocoTarget{999};
    bool inPositionToFlash{false};
    float fuegoCercano{0.0f};

    float rasgo1{0.0f};
    float rasgo2{0.0f};
    float rasgo3{0.0f};

     // Crear hijos del nodo primero
    std::shared_ptr<NodoPrimerNivel> Huir; 
    std::shared_ptr<NodoPrimerNivel> Camino;     
    std::shared_ptr<NodoPrimerNivel> Wait;    
    std::shared_ptr<NodoPrimerNivel> Atacar;
    std::shared_ptr<NodoPrimerNivel> RecogerPowerup;           
    std::shared_ptr<Root> root;
    
    // Crear hijos nodo basico tal y cual
    std::shared_ptr<NodoUB> moverNPCAtacar;
    std::shared_ptr<NodoUB> colocarBombaAtacar;
    std::shared_ptr<NodoUB> crearCaminoAtacar;

    std::shared_ptr<NodoUB> moverNPCCamino;
    std::shared_ptr<NodoUB> colocarBombaCamino;
    std::shared_ptr<NodoUB> crearCaminoCamino;

    std::shared_ptr<NodoUB> moverNPCHuir;
    std::shared_ptr<NodoUB> crearCaminoHuir;

    std::shared_ptr<NodoUB> moverNPCPw;
    std::shared_ptr<NodoUB> crearCaminoPw;


    //Solo para el nodo wait
    std::shared_ptr<NodoUB> pararNPC;

    //Pintura

    std::shared_ptr<NodoUB> moverNPC;
    std::shared_ptr<NodoUB> colocarBomba;
    std::shared_ptr<NodoUB> crearCamino;

    std::shared_ptr<Root> RootPintura;
    std::shared_ptr<NodoPrimerNivel> HuirPintura;
    std::shared_ptr<NodoPrimerNivel> CaminoPintura;
    std::shared_ptr<NodoPrimerNivel> WaitPintura;
    std::shared_ptr<NodoPrimerNivel> AtacarPintura;
    std::shared_ptr<NodoPrimerNivel> RecogerPowerupPintura;

    //Foco
    std::shared_ptr<NodoPrimerNivel> rootModoFoco;

    std::shared_ptr<NodoUB> escogerFoco;
    std::shared_ptr<NodoUB> moverFoco;
    std::shared_ptr<NodoUB> moverFoco2;
    std::shared_ptr<NodoUB> atacarFoco;

    NodoClass nodoActual;
    float utilidadNodoActual{0.0f};

    float tozudez{0.0f};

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

    //debugger nuevo
    int caminoi{0};
    int caminoj{0};
    float caminolargo{0.0f};

    int huiri{0};
    int huirj{0};
    float huirlargo{0.0f};

    int poweri{0};
    int powerj{0};
    float powerlargo{0.0f};

    int atacari{0};
    int atacarj{0};
    float atacarlargo{0.0f};

    int defaulti{0};
    int defaultj{0};
    float defaultlargo{0.0f};
    std::vector<std::vector<float>> mapaProbabilidades;
    std::vector<std::vector<float>> mapaProbabilidades1;
    std::vector<std::vector<float>> mapaProbabilidades2;
    std::vector<std::vector<float>> mapaProbabilidades3;
    std::vector<std::vector<float>> mapaProbabilidades4;
};




