#include "juego.h"
#include "../../utils/miColor.h"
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

/* ===================== CONSTRUCTOR Y DESTRUCTOR ===================== */

Juego::Juego(ElMotorRaylib &motorRaylib)
    : motorRaylib(motorRaylib),
      renderSys(motorRaylib, em),
      jugando(true),
      audioSystem(em),
      physics(),
      iaSystem(),
      bombSystem(),
      enemy(),
      gameplay(em),
      inputSystem(),
      seleccionActual(0),
      tiempoRestante(0.0f),
      minutosDeJuego(3),
      contadorCuadrosJuego(0),
      compruebaJuego(true),
      mapSystem(15, 13)
{
}

Juego::~Juego()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    motorRaylib.closeMotor();
    audioSystem.shutdown();
}

/* ===================== MÉTODOS DE INICIALIZACIÓN ===================== */

void Juego::iniciarEntidades()
{
    Entity &player = em.createEntity(EntityType::PLAYER);
    fisicaComponent fisicaJugador{2.0f, 0.0f, 2.0f};
    MiColor colorPersonalizado(0, 121, 241, 255);
    renderComponent renderJugador{2.0f, colorPersonalizado};
    powerUpComponent powerBloque{};
    soundComponent soundJugador{};
    bombaComponent bombaJugador{};

    em.createEntityComponents(player, fisicaJugador, renderJugador, powerBloque, soundJugador, bombaJugador);

    Entity &npc = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc{26.0f, 0.0f, 22.0f};
    MiColor colorPersonalizado2(230, 41, 55, 255);
    renderComponent renderNpc{2.0f, colorPersonalizado2};
    soundComponent soundNpc{};
    powerUpComponent powerBloqueNpc{};
    bombaComponent bombaNpc{};

    em.createEntityComponents(npc, fisicaNpc, renderNpc, powerBloqueNpc, soundNpc, bombaNpc);
}

void Juego::iniciarMap()
{
    for (int i = 0; i < 13; i++)
    {
        for (int j = 0; j < 15; j++)
        {
            if (i % 2 == 0 && j % 2 == 0)
            {
                mapSystem.setTile(j, i, 1); // Bloques sólidos
            }
            else if (i == 0 || i == 12 || j == 0 || j == 14)
            {
                mapSystem.setTile(j, i, 1); // Bordes del mapa
            }
            else
            {
                mapSystem.setTile(j, i, 0); // Espacios vacíos
            }
        }
    }

    // Marcar las esquinas y sus adyacentes inmediatos como protegidos (9)
    mapSystem.setTile(1, 1, 9);   // Esquina superior izquierda
    mapSystem.setTile(2, 1, 9);
    mapSystem.setTile(1, 2, 9);

    mapSystem.setTile(13, 1, 9);  // Esquina superior derecha
    mapSystem.setTile(12, 1, 9);
    mapSystem.setTile(13, 2, 9);

    mapSystem.setTile(1, 11, 9);  // Esquina inferior izquierda
    mapSystem.setTile(2, 11, 9);
    mapSystem.setTile(1, 10, 9);

    mapSystem.setTile(13, 11, 9); // Esquina inferior derecha
    mapSystem.setTile(12, 11, 9);
    mapSystem.setTile(13, 10, 9);

    // Llama al método para rellenar bloques destruibles, dejando un 75% aproximadamente
    //gameplay.rellenarBloquesDestruibles(mapSystem, 0.75f);
}


void Juego::iniciarIA()
{
    // Se encarga de crear automáticamente un mapa de nodos y conexiones
    iaSystem.init();

    // Ejemplo: Buscar un camino entre nodo con id=112 y nodo con id=0
    //  -> Saldrá un vector de Conexiones (npcPath)
    npcPath = iaSystem.encontrarCamino(112, 0, heuristic);

    if (npcPath.empty())
    {
        std::cout << "No se encontró un camino (112 -> 0)." << std::endl;
    }
    else
    {
        std::cout << "Camino encontrado (112 -> 0): " << std::endl;
        for (auto connection : npcPath)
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
    const auto& mapMatrix = mapSystem.getMap(); // Obtiene el mapa
    //motorRaylib.dibujaBloquesDestruibles(em, mapMatrix);

    mapSystem.printMap();
}

void Juego::reset()
{
    auto entities = em.getEntities();

    for (auto &e : entities)
    {
        em.eraseEntity(e.getId());
    }

    this->iniciarEntidades();
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    const auto& mapMatrix = mapSystem.getMap(); // Obtiene el mapa
    //motorRaylib.dibujaBloquesDestruibles(em, mapMatrix);

    minutosDeJuego = 3;
    contadorCuadrosJuego = 0;
    segundosIniciales = true;
    contadorCuadrosSegundosIniciales = 0;
}

/* ===================== BUCLES DEL JUEGO ===================== */

void Juego::bucleJuegoUpdate()
{
    // Obtenemos la entidad del jugador
    Entity &player = em.getEntityOfType(EntityType::PLAYER);

    // Si ya pasaron los segundos iniciales, empezamos la lógica normal
    if (!segundosIniciales)
    {
        // Actualizar el input del jugador
        inputSystem.actualizarInputMap();
        const auto &inputMap = inputSystem.getInputMap();
        const auto &mapMatrix = mapSystem.getMap();

        // Mover al jugador
        physics.update(em, inputMap, mapMatrix, mapSystem);

        // Posibilidad de colocar bomba
        if (inputMap.at("placeBomb"))
        {
            bombSystem.crearBomba(player, em);
        }

        // Actualizar las bombas
        float deltaTime = GetFrameTime();
        bombSystem.updateBombs(em, audioSystem, deltaTime);

        // ================================
        // === AQUI LA LÓGICA DEL NPC  ===
        // ================================

        // 1) Actualizamos el camino -> Esto ajusta Enemy::velocidad según
        //    la posición del NPC vs. la 'from' o 'to' de la conexión actual
        enemy.actualizarCamino(npcPath, em);

        // 2) Aplicamos esa velocidad como aceleración al NPC
        Entity &npc = em.getEntityOfType(EntityType::NPC);
        enemy.toMove(em, npc);

        // 3) Actualizamos su posición física en X,Z
        enemy.update(em);

        // Actualizar cualquier lógica de colisiones/powerups
        gameplay.moveOrDie();
    }

    // Actualizar el sistema de audio
    audioSystem.update();

    // Probar powerUps presionando 'P'
    probarPowerUp();

    // Validar si ha acabado el tiempo, o si el jugador muere, etc.
    comprobarEscena(em, player);
}


void Juego::bucleJuegoRender()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    const auto& mapMatrix = mapSystem.getMap(); // Obtiene el mapa
    motorRaylib.empezarEscena();
    motorRaylib.gameRender(em, seleccionActual, tiempoRestante, mapMatrix, contadorCuadrosSegundosIniciales);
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
        if(segundosIniciales == false){
        contadorCuadrosJuego++;
        if (contadorCuadrosJuego >= cuadrosMaximosJuego)
        {
            compruebaJuego = false;
        }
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
    if(segundosIniciales == true){
            contadorCuadrosSegundosIniciales++;
            if (contadorCuadrosSegundosIniciales >= cuadrosSegundosIniciales)
        {
            segundosIniciales = false;
        }
    }
}

void Juego::init()
{
    iniciarTodo();
}


void Juego::probarPowerUp()
{
    if(IsKeyPressed(KEY_P))
    {
        gameplay.aplicarPowerUp(em.getEntityOfType(EntityType::PLAYER), PowerUpType::BOMB_UP);
    }
}