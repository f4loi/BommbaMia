#include "juego.h"
#include "../../utils/miColor.h"
#include <cmath>
#include "../../utils/Const.h"

/*====================== HEURISTICS ====================================*/
//---------------// Heurística simple
//---------------class SimpleHeuristic : public Heuristics
//---------------{
//---------------public:
//---------------    double estimate(Nodo *current, Nodo *goal) const override
//---------------    {
//---------------        return 0;
//---------------    }
//---------------};
//---------------
//---------------SimpleHeuristic heuristic;

/* ===================== CONSTRUCTOR Y DESTRUCTOR ===================== */
Juego::Juego(ElMotorRaylib &motorRaylib, std::shared_ptr<AlmondSE> soundEngine)
    : motorRaylib(motorRaylib),
      soundEngine(std::move(soundEngine)), // Asignar el shared_ptr
      renderSys(motorRaylib, em),
      jugando(true),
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
    soundEngine->shutdown();
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    motorRaylib.closeMotor();
}
/* ===================== MÉTODOS DE INICIALIZACIÓN ===================== */

void Juego::iniciarEntidades()
{
    Entity &player = em.createEntity(EntityType::PLAYER);
    fisicaComponent fisicaJugador{
        2.0f,
        0,
        2.0f,
    };
    MiColor colorPersonalizado(0, 121, 241, 255);
    renderComponent renderJugador{size, colorPersonalizado};
    powerUpComponent powerBloque{};
    soundComponent soundJugador{};
    bombaComponent bombaJugador{};
    iaComponent playertieneBT{false};

    em.createEntityComponents(player, fisicaJugador, renderJugador, powerBloque, soundJugador, bombaJugador, playertieneBT);

    Entity &npc = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc{26.0f, 0, 22.0f};
    MiColor colorPersonalizado2(230, 41, 55, 255);
    renderComponent renderNpc{size, colorPersonalizado2};
    soundComponent soundNpc{};
    powerUpComponent powerBloqueNpc{};
    bombaComponent bombaNpc{};
    iaComponent npctieneBT{true};

    em.createEntityComponents(npc, fisicaNpc, renderNpc, powerBloqueNpc, soundNpc, bombaNpc, npctieneBT);
    auto &fisica = em.fisicas.get(npc.fisica_key);

    Entity &musicaPartida = em.createEntity(EntityType::SOUND);
    fisicaComponent fisicaMusica{};
    MiColor colorPersonalizado3(0, 0, 0, 0);
    renderComponent renderMusica{0, colorPersonalizado3};
    soundComponent soundMusica{
        "event:/Musica/TemaPropio", // Ruta del evento
        false,                      // Reproducir inmediatamente
        false,                      // En bucle
        false,                      // Está reproduciendo
        1.0f                        // Volumen predeterminado
    };
    powerUpComponent powerBloqueMusica{};
    bombaComponent bombaMusica{};
    iaComponent musicatieneBT{false};

    em.createEntityComponents(musicaPartida, fisicaMusica, renderMusica, powerBloqueMusica, soundMusica, bombaMusica, musicatieneBT);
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
    mapSystem.setTile(1, 1, 9); // Esquina superior izquierda
    mapSystem.setTile(2, 1, 9);
    mapSystem.setTile(1, 2, 9);

    mapSystem.setTile(13, 1, 9); // Esquina superior derecha
    mapSystem.setTile(12, 1, 9);
    mapSystem.setTile(13, 2, 9);

    mapSystem.setTile(1, 11, 9); // Esquina inferior izquierda
    mapSystem.setTile(2, 11, 9);
    mapSystem.setTile(1, 10, 9);

    mapSystem.setTile(13, 11, 9); // Esquina inferior derecha
    mapSystem.setTile(12, 11, 9);
    mapSystem.setTile(13, 10, 9);

    // Llama al método para rellenar bloques destruibles, dejando un 75% aproximadamente
    // gameplay.rellenarBloquesDestruibles(mapSystem, 0.75f);
}

void Juego::iniciarIA()
{
    // Inicializa IA (esto crea el grafo)

    iaSystem.init(mapSystem.getMap());
    physics.saveIaSystem(iaSystem);

    // Calcula una sola vez la ruta A* (ejemplo: de nodo ID=112 a ID=0)

    auto npc = em.getEntityOfType(EntityType::NPC);
    auto &fisica = em.fisicas.get(npc.fisica_key);

    // Asignamos el camino a Enemy (sólo una vez)
    // enemy.actualizarCamino(npcPath, em);

    for (Entity &entidad : em.getEntities())
    {

        if (entidad.type == EntityType::NPC)
        {
            auto &iacomponent = em.ia.get(entidad.ia_key);
            if (iacomponent.tieneBT == true)
            {
                iaSystem.crearBT(em, entidad);
            }
        }
    }
}

void Juego::iniciarTodo()
{
    compruebaJuego = true;
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(screenW, screenH, "BommbaMia");

    iniciarEntidades();

    iniciarMap();
    iniciarIA();
    motorRaylib.iniciarMotor();

    soundEngine->init("src/utils/audioConfig.json"); // Inicializar soundEngine con un archivo JSON

    const auto &mapMatrix = mapSystem.getMap(); // Obtiene el mapa
    motorRaylib.dibujaBloquesDestruibles(em, mapMatrix);

    mapSystem.printMap();
}

void Juego::reset()
{
    Entity &musicaPartida = em.getEntityOfType(EntityType::SOUND);
    soundEngine->stopSound(em, musicaPartida);

    auto entities = em.getEntities();

    for (auto &e : entities)
    {
        em.eraseEntity(e.getId());
    }

    this->iniciarEntidades();
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(screenW, screenH, "BommbaMia");
    const auto &mapMatrix = mapSystem.getMap(); // Obtiene el mapa
    iniciarMap();
    // limpiamos los nodos antes de iniciar la ia

    iniciarIA();
    npcPath.clear(); // Limpia el vector
    motorRaylib.dibujaBloquesDestruibles(em, mapMatrix);
    motorRaylib.ReiniciaMAtrizDibujado();

    minutosDeJuego = 3;
    contadorCuadrosJuego = 0;
    segundosIniciales = true;
    contadorCuadrosSegundosIniciales = 0;
}

/* ===================== BUCLES DEL JUEGO ===================== */

void Juego::bucleJuegoUpdate()
{

    if (IsKeyPressed(KEY_O))
    {
        this->getESM()->SetAnterior(1);
        this->getESM()->cambiarEstado("Ajustes");
    }

    // Obtenemos la entidad del jugador
    Entity &player = em.getEntityOfType(EntityType::PLAYER);

    //------------if (npcPath.empty()){
    //------------    std::cout << "No se encontró un camino." << std::endl;
    //------------    npcPath = iaSystem.encontrarCamino(11,13, 1,1, heuristic);
    //------------}else{
    //------------    std::cout << "Camino encontrado: " << std::endl;
    //------------    for (auto connection : npcPath)
    //------------    {
    //------------        std::cout << connection->getFrom()->getId() << " -> "
    //------------                  << connection->getTo()->getId()
    //------------                  << " (Cost: " << connection->getCoste() << ")" << std::endl;
    //------------    }
    //------------}
            Entity &npc = em.getEntityOfType(EntityType::NPC);
        auto &fisica = em.fisicas.get(npc.fisica_key);
    if (!segundosIniciales)
    {
        Entity &musicaPartida = em.getEntityOfType(EntityType::SOUND);
        soundEngine->playSound(em, musicaPartida);
        if (this->getESM()->estado == 3)
        {
            soundEngine->pauseSound(em, musicaPartida, true);
        }
        else
        {
            soundEngine->pauseSound(em, musicaPartida, false);
        }
        // 1) Actualizar input del jugador
        inputSystem.actualizarInputMap();
        const auto &inputMap = inputSystem.getInputMap();

        // 2) Actualizar físicas
        float deltaTime = GetFrameTime();
        physics.update(em, inputMap, mapSystem, gameplay);

        // 3) Manejar bombas
        if (inputMap.at("placeBomb"))
        {
            bombSystem.crearBomba(player, em, mapSystem);
        }
        bombSystem.updateBombs(em, soundEngine.get(), deltaTime, mapSystem);

        // 4) Movimiento del NPC

        // Actualiza el camino del NPC y ajusta su velocidad



        //---------------enemy.actualizarCamino(npcPath, em, npc);

        // Mueve al NPC en la dirección calculada




        //---------------enemy.toMove(em, npc);
        //---------------enemy.update(em);



        // 5) Ejecuta el árbol de comportamiento (si lo tienes configurado)
        iaSystem.ejecutarBT(em, npc, mapSystem.getMap());
        gameplay.moveOrDie();
    }

    // 6) Actualizar sistema de audio
    soundEngine->update();

    // 7) Comprobar condiciones del juego
    comprobarEscena(em, player);
}

void Juego::bucleJuegoRender()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(screenW, screenH, "BommbaMia");
    const auto &mapMatrix = mapSystem.getMap(); // Obtiene el mapa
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
        if (segundosIniciales == false)
        {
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
// EN CONSTRUCCION
void Juego::comprobarEscena(EntityManager &em, Entity &p)
{
    int contadorEnemigosVivos = 0;
    auto &fisica = em.fisicas.get(p.fisica_key);
    auto &pw = em.powerUps.get(p.powerUp_key);
    if (fisica.vida <= 0.0f) // Si el jugador está muerto
    {
        // Eliminar bombas asociadas al jugador
        auto bombs = em.getEntitiesByType(EntityType::BOMBA);
        std::vector<int> bombsToRemove;
        for (auto &bomb : bombs)
        {
            auto &bombData = em.bombs.get(bomb.bomb_key);
            if (bombData.ownerId == p.id) // Bombas asociadas al jugador
            {
                bombsToRemove.push_back(bomb.id);
            }
        }

        // Remover las bombas antes de eliminar al jugador
        for (int id : bombsToRemove)
        {
            em.eraseEntity(id);
        }

        // Eliminar al jugador
        em.eraseEntity(p.id);

        reset();
        this->getESM()->SetAnterior(1);
        getESM()->cambiarEstado("Menu");
        return;
    }

    if (getTiempo() == false)
    {
        this->reset();
        this->getESM()->SetAnterior(1);
        this->getESM()->cambiarEstado("Menu");
    }

    std::vector<Entity> NPCs = em.getEntitiesByType(EntityType::NPC);
    for (auto &e : NPCs)
    {
        auto &fisica = em.fisicas.get(e.fisica_key);
        auto &pw = em.powerUps.get(e.powerUp_key);
        if (fisica.vida != 0)
        {
            contadorEnemigosVivos++;
        }
        if (fisica.vida == 0.0f)
        {
            if (pw.collectedPowerUps.size() > 0)
            {
                gameplay.recolocarPowerUps(mapSystem, pw.collectedPowerUps);
            }
        }
    }

    if (contadorEnemigosVivos == 0)
    {
        this->reset();
        this->getESM()->SetAnterior(1);
        this->getESM()->cambiarEstado("Menu");
    }
    if (segundosIniciales == true)
    {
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
    if (IsKeyPressed(KEY_P))
    {
        gameplay.aplicarPowerUp(em.getEntityOfType(EntityType::PLAYER), PowerUpType::BOMB_UP);
    }
}