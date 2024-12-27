#include "juego.h"
#include "../../utils/miColor.h"

/*====================== HEURISTICS ====================================*/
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

/* ===================== CONSTRUCTOR Y DESTRUCTOR ===================== */

Juego::Juego(ElMotorRaylib &motorRaylib)
    : motorRaylib(motorRaylib),
      renderSys(motorRaylib, em),
      jugando(true),
      audioSystem(em),
      physics(),
      iaSystem(),
      bombSystem(),
      gameplay(em),
      inputSystem(), // Instancia del sistema de entrada
      seleccionActual(0),
      tiempoRestante(0.0f),
      minutosDeJuego(3),
      contadorCuadrosJuego(0),
      compruebaJuego(true),
      mapSystem(13, 11)
{
}

Juego::~Juego()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    motorRaylib.closeMotor();
    audioSystem.shutdown();
}

/* ===================== MÉTODOS DE INICIALIZACIÓN ===================== */

void Juego::reset()
{
    auto entities = em.getEntities();

    for (auto &e : entities)
    {
        em.eraseEntity(e.getId());
    }

    this->iniciarEntidades();
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    motorRaylib.dibujaBloquesDestruibles(em);

    minutosDeJuego = 3;
    contadorCuadrosJuego = 0;
}

void Juego::iniciarEntidades()
{
    Entity &player = em.createEntity(EntityType::PLAYER);
    fisicaComponent fisicaJugador{0.0f, 0.0f, 0.0f};
    MiColor colorPersonalizado(0, 121, 241, 255);
    renderComponent renderJugador{2.0f, colorPersonalizado};
    powerUpComponent powerBloque{};
    soundComponent soundJugador{};
    bombaComponent bombaJugador{};

    em.createEntityComponents(player, fisicaJugador, renderJugador, powerBloque, soundJugador, bombaJugador);

    Entity &npc = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc{24.0f, 0.0f, 20.0f};
    MiColor colorPersonalizado2(230, 41, 55, 255);
    renderComponent renderNpc{2.0f, colorPersonalizado2};
    soundComponent soundNpc{};
    powerUpComponent powerBloqueNpc{};
    bombaComponent bombaNpc{};

    em.createEntityComponents(npc, fisicaNpc, renderNpc, powerBloqueNpc, soundNpc, bombaNpc);
}

void Juego::iniciarMap()
{
    for (int i = 0; i < 11; i++) // Recorremos las filas del mapa (11 filas)
    {
        for (int j = 0; j < 13; j++) // Recorremos las columnas del mapa (13 columnas)
        {
            if (i % 2 == 0 && j % 2 == 0) // Bloques no destruibles (intersecciones de pares)
            {
                mapSystem.setTile(j, i, 1); // 1 indica bloque no destruible
            }
            else if (i == 0 || i == 10 || j == 0 || j == 12) // Bordes del mapa
            {
                mapSystem.setTile(j, i, 1); // Borde como bloque no destruible
            }
            else // Bloques destruibles o espacios vacíos
            {
                if (rand() % 4 == 0) // Aproximadamente el 25% de las celdas serán bloques destruibles
                {
                    mapSystem.setTile(j, i, 2); // 2 indica bloque destruible
                }
                else
                {
                    mapSystem.setTile(j, i, 0); // 0 indica espacio vacío
                }
            }
        }
    }

    // Opcional: Limpiar las posiciones iniciales del jugador y NPC para garantizar espacios transitables
    mapSystem.setTile(1, 1, 0);  // Espacio para el jugador
    mapSystem.setTile(11, 9, 0); // Espacio para el NPC
}

void Juego::iniciarIA()
{
    iaSystem.init();

    Nodo *start = iaSystem.obtenerNodoPorId(0);
    Nodo *goal = iaSystem.obtenerNodoPorId(112);

    auto path = iaSystem.encontrarCamino(0, 112, heuristic);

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

void Juego::iniciarTodo()
{
    compruebaJuego = true;
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");

    iniciarEntidades();
    iniciarIA();
    iniciarMap();
    motorRaylib.iniciarMotor();

    audioSystem.init();
    audioSystem.loadBank("../assets/music/prueba/Build/Desktop/Gameplay.strings.bank");
    audioSystem.loadBank("../assets/music/prueba/Build/Desktop/Gameplay.bank");
    motorRaylib.dibujaBloquesDestruibles(em);

    mapSystem.printMap();
}

/* ===================== BUCLES DEL JUEGO ===================== */

void Juego::bucleJuegoUpdate()
{
    Entity &player = em.getEntityOfType(EntityType::PLAYER);
    const auto &inputMap = inputSystem.getInputMap();
    inputSystem.actualizarInputMap();

    physics.update(em, inputMap); // Física

    // Lógica para colocar una bomba
    if (inputMap.at("placeBomb"))
    {
        bombSystem.crearBomba(player, em);
    }

    float deltaTime = GetFrameTime();
    bombSystem.updateBombs(em, audioSystem, deltaTime);

    Entity &npc = em.getEntityOfType(EntityType::NPC);
    auto &fisicaNPC = em.fisicas.get(npc.fisica_key);
    auto &fisicaPlayer = em.fisicas.get(player.fisica_key);

    Nodo *npcNodo = iaSystem.obtenerNodoPorId((int)round(fisicaNPC.x / 2.0) + (int)round(fisicaNPC.z / 2.0) * 13);
    Nodo *playerNodo = iaSystem.obtenerNodoPorId((int)round(fisicaPlayer.x / 2.0) + (int)round(fisicaPlayer.z / 2.0) * 13);

    if (npcNodo && playerNodo)
    {
        SimpleHeuristic heuristic;
        auto path = iaSystem.encontrarCamino(npcNodo->getId(), playerNodo->getId(), heuristic);

        if (!path.empty())
        {
            Conexion *primeraConexion = path.front();
            Nodo *siguienteNodo = primeraConexion->getTo();
            fisicaNPC.x = siguienteNodo->getPosX() * 2.0f;
            fisicaNPC.z = siguienteNodo->getPosY() * 2.0f;
        }
    }

    gameplay.moveOrDie();
    audioSystem.update();

    comprobarEscena(em, player);
}

void Juego::bucleJuegoRender()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");

    motorRaylib.empezarEscena();
    motorRaylib.gameRender(em, seleccionActual, tiempoRestante);
    motorRaylib.acabarEscena();
}

/* ===================== MÉTODOS AUXILIARES ===================== */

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
        this->reset();
        this->getESM()->cambiarEstado("Menu");
    }

    if (getTiempo() == false)
    {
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

void Juego::init()
{
    iniciarTodo();
}
