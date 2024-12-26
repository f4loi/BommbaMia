#include "juego.h"
#include "../../Sys/GameplaySystem.h" // Mecánicas de juego
#include "../../Sys/RenderSystem.h"   // Motor gráfico
#include "../../Sys/IAsystem.h"       // Sistema de IA
#include "../../Sys/FisicaSystem.h"   // Sistema de físicas
#include "escena.h"
#include "sceneManager.h"

/* ===================== CONSTRUCTOR Y DESTRUCTOR ===================== */

/*
    Juego::Juego
    -------------
    Constructor que inicializa el motor gráfico y configura el estado del juego como activo.
    Utiliza una resolución de 1280x720 con una relación de aspecto 16:9.
*/
Juego::Juego(ElMotorRaylib &motorRaylib)
    : motorRaylib(motorRaylib),
      renderSys(motorRaylib, em),
      jugando(true),
      audioSystem(em),
      // Aquí se inicializan los sistemas
      physics(),
      iaSystem(),
      bombSystem(),
      gameplay(em),
      seleccionActual(0),
      tiempoRestante(0.0f),
      minutosDeJuego(3),
      contadorCuadrosJuego(0),
      compruebaJuego(true)
{
}

/*
    Juego::~Juego
    --------------
    Destructor que cierra el motor gráfico y libera los recursos asociados.
*/
Juego::~Juego()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia"); // coge la instancia unica del motor
    motorRaylib.closeMotor();
    audioSystem.shutdown(); // Liberar recursos del sistema de sonido
}

void Juego::reset()
{
    auto entities = em.getEntities();

    for (auto &e : entities)
    {
        em.eraseEntity(e.getId());
    }

    this->iniciarEntidades();
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia"); // coge la instancia unica del motor
    motorRaylib.dibujaBloquesDestruibles(em);

    minutosDeJuego = 3;
    contadorCuadrosJuego = 0;
}

/* ===================== MÉTODO DE INICIALIZACIÓN ===================== */

/*
    Juego::iniciarEntidades
    ------------------------
    Inicializa las entidades principales del juego, como el jugador.
*/

// Heurística simple
class SimpleHeuristic : public Heuristics
{
public:
    double estimate(Nodo *current, Nodo *goal) const override
    {
        double dx = current->getPosX() - goal->getPosX();
        double dy = current->getPosY() - goal->getPosY();
        return sqrt(dx * dx + dy * dy); // Distancia euclidiana
    }
};

SimpleHeuristic heuristic;

void Juego::iniciarEntidades()
{

    // contadorEnemigosVivos = 0;
    //  Creación del jugador
    Entity &player = em.createEntity(EntityType::PLAYER);
    fisicaComponent fisicaJugador{0.0f, 0.0f, 0.0f}; // Posición inicial
    renderComponent renderJugador{2.0f, BLUE};       // Tamaño y color
    powerUpComponent powerBloque{};                  // Componente de power-up vacío
    soundComponent soundJugador{};                   // Componente de sonido vacío

    Entity &npc = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc{24.0f, 0.0f, 20.0f}; // Posición inicial
    renderComponent renderNpc{2.0f, RED};          // Tamaño y color
    soundComponent soundNpc{};                     // Componente de sonido vacío

    em.createEntityComponents(player, fisicaJugador, renderJugador, powerBloque, soundJugador);
    em.createEntityComponents(npc, fisicaNpc, renderNpc, powerBloque, soundNpc);
}

/*
    Juego::iniciarIA
    -----------------
    Inicializa el grafo para la IA y ejecuta un ejemplo de búsqueda de caminos con A*.
*/
void Juego::iniciarIA()
{
    // Inicializa el sistema de IA (esto configura el grafo y las conexiones)
    iaSystem.init();

    // Definición de nodos de inicio y objetivo
    Nodo *start = iaSystem.obtenerNodoPorId(0);  // Nodo de inicio
    Nodo *goal = iaSystem.obtenerNodoPorId(112); // Nodo objetivo

    // Encuentra el camino usando el sistema de IA
    auto path = iaSystem.encontrarCamino(0, 112, heuristic);

    // Mostrar el camino encontrado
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
                      << connection->getTo()->getId()
                      << " (Cost: " << connection->getCoste() << ")" << std::endl;
        }
    }
}

/*
    Juego::iniciarTodo
    -------------------
    Coordina la inicialización de todos los subsistemas y elementos del juego.
    Incluye la inicialización de entidades, IA, motor gráfico y otros subsistemas.
*/
void Juego::iniciarTodo()
{
    compruebaJuego = true;
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia"); // coge la instancia unica del motor
    // Inicializar entidades principales
    iniciarEntidades();

    // Inicializar el sistema de IA
    iniciarIA();

    // Inicializar el motor gráfico
    motorRaylib.iniciarMotor();

    audioSystem.init();

    // Cargar el banco de cadenas
    audioSystem.loadBank("../assets/music/prueba/Build/Desktop/Gameplay.strings.bank");

    // Cargar el banco principal
    audioSystem.loadBank("../assets/music/prueba/Build/Desktop/Gameplay.bank");

    // Dibujar bloques destruibles al inicio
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
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia"); // coge la instancia unica del motor
    // Obtiene al jugador y gestiona las mecánicas
    Entity &player = em.getEntityOfType(EntityType::PLAYER);

    // Comienza una nueva escena para renderizar
    motorRaylib.empezarEscena();

    // Actualiza las físicas de las entidades
    physics.update(em);
    audioSystem.update();

    // Renderiza el contenido en pantalla
    renderSys.RenderUpdate(seleccionActual, tiempoRestante);

    // Finaliza la escena
    motorRaylib.acabarEscena();
}

void Juego::bucleJuegoUpdate()
{
    // Input
    Entity &player = em.getEntityOfType(EntityType::PLAYER);
    manejarInputsJugador(em, player);

    // Actualiza las físicas
    physics.update(em);

    // Actualizo bombas
    float deltaTime = GetFrameTime();
    bombSystem.updateBombs(em, audioSystem, deltaTime);

    // ======================Actualiza IA======================
    Entity &npc = em.getEntityOfType(EntityType::NPC);
    auto &fisicaNPC = em.fisicas.get(npc.fisica_key);
    auto &fisicaPlayer = em.fisicas.get(player.fisica_key);

    // Encuentra los nodos más cercanos al NPC y al jugador
    Nodo *npcNodo = iaSystem.obtenerNodoPorId((int)round(fisicaNPC.x / 2.0) + (int)round(fisicaNPC.z / 2.0) * 13);
    Nodo *playerNodo = iaSystem.obtenerNodoPorId((int)round(fisicaPlayer.x / 2.0) + (int)round(fisicaPlayer.z / 2.0) * 13);

    if (npcNodo && playerNodo)
    {
        SimpleHeuristic heuristic;
        auto path = iaSystem.encontrarCamino(npcNodo->getId(), playerNodo->getId(), heuristic);

        if (!path.empty())
        {
            // Mover el NPC al primer nodo del camino
            Conexion *primeraConexion = path.front();
            Nodo *siguienteNodo = primeraConexion->getTo();
            fisicaNPC.x = siguienteNodo->getPosX() * 2.0f;
            fisicaNPC.z = siguienteNodo->getPosY() * 2.0f;
        }
    }
    //=============================================================

    // Actualiza las mecánicas de juego
    gameplay.moveOrDie();

    // Actualiza el sistema de audio
    audioSystem.update();

    comprobarEscena(em, player);
}

bool Juego::getTiempo()
{

    int segundosTotalesJuego = minutosDeJuego * 60;
    tiempoRestante = segundosTotalesJuego - (float)contadorCuadrosJuego / 60.0f;

    if (tiempoRestante < 0.0f)
        tiempoRestante = 0.0f;

    if (compruebaJuego)
    {
        contadorCuadrosJuego++;
        if (contadorCuadrosJuego >= cuadrosMaximosJuego)
        {
            compruebaJuego = false;
        }
    }

    if (tiempoRestante == 0)
    {
        return false;
    }
    return true;
}

void Juego::comprobarEscena(EntityManager &em, Entity &p)
{
    int contadorEnemigosVivos = 0;
    auto &fisica = em.fisicas.get(p.fisica_key);
    if (fisica.vida == 0.0f)
    {
        // SALTAR A ANIMACION FIN DE NIVEL
        this->reset();
        this->getESM()->cambiarEstado("Menu");
    }

    if (getTiempo() == false)
    {
        // SALTAR A ANIMACION FIN DE NIVEL
        this->reset();
        this->getESM()->cambiarEstado("Menu");
    }

    std::vector<Entity> NPCs = em.getEntitiesByType(EntityType::NPC);
    for (auto &e : NPCs)
    {
        auto &fisica = em.fisicas.get(e.fisica_key);
        if (fisica.vida != 0)
        {
            contadorEnemigosVivos++;
        }
    }

    if (contadorEnemigosVivos == 0)
    {
        this->reset();
        this->getESM()->cambiarEstado("Menu");
    }
}

void Juego::bucleJuegoRender()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia"); // coge la instancia unica del motor
    // Comienza una nueva escena para renderizar
    motorRaylib.empezarEscena();

    // Renderiza el contenido en pantalla
    motorRaylib.gameRender(em, seleccionActual, tiempoRestante);

    // Finaliza la escena
    motorRaylib.acabarEscena();
}

// Implementación de init
void Juego::init()
{
    iniciarTodo(); // Inicializa todos los subsistemas
}




void Juego::update() {
    bucleJuegoUpdate(); // Reutiliza tu método para actualizar el estado del juego
}

void Juego::render() {
    bucleJuegoRender(); // Reutiliza tu método para renderizar el estado del juego
}