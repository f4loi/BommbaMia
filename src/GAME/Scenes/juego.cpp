// ================================================================
//                           INCLUDES
// ================================================================
#include "juego.h"
#include "../../utils/miColor.h"
#include <cmath>
#include "../../utils/Const.h"
#include "../../utils/levelLoader.h"
#include "selecPersonajes.h"


// ================================================================
//                CONSTRUCTOR Y DESTRUCTOR
// ================================================================
Juego::Juego(ElMotorRaylib &motorRaylib)
    : motorRaylib(motorRaylib),

      renderSys(motorRaylib, em),
      jugando(true),
      physics(),
      scheduler(),
      iaSystem(),
      bombSystem(),
      gameplay(em),
      inputSystem(&eventSystem),
      seleccionActual(0),
      tiempoRestante(0.0f),
      minutosDeJuego(1),
      contadorCuadrosJuego(0),
      compruebaJuego(true),
      mapSystem(15, 13),
      perdido(false),
      animacion(true)
{
    configurarEventos();
}

Juego::~Juego()
{
    // if (soundEngine)
    // {
    //     soundEngine->shutdown();
    // }
    eventSystem.clear();
    em.clear();
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    motorRaylib.closeMotor();
}

// ================================================================
//                     CONFIGURAR EVENTOS
// ================================================================
void Juego::configurarEventos()
{
    // Suscribirse a los eventos de movimiento.
    eventSystem.subscribe(EventType::MOVE_RIGHT, [this](Entity &entity) {});

    eventSystem.subscribe(EventType::MOVE_LEFT, [this](Entity &entity) {});

    eventSystem.subscribe(EventType::MOVE_UP, [this](Entity &entity) {});

    eventSystem.subscribe(EventType::MOVE_DOWN, [this](Entity &entity) {});

    eventSystem.subscribe(EventType::ENTER, [this](Entity &entity) {});

    // Suscribirse al evento de colocar bomba.
    // eventSystem.subscribe(EventType::PLACE_BOMB, [this](Entity &entity)
    //                       { bombSystem.crearBomba(entity, em, mapSystem); });

    // Suscribirse al evento de pausa.
    eventSystem.subscribe(EventType::PAUSE, [this](Entity &entity)
                          { jugando = !jugando; });
}

// ================================================================
//                 MÉTODOS DE INICIALIZACIÓN
// ================================================================

void Juego::init1player()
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
    buttonComponent buttonJugador{};

    em.createEntityComponents(player, fisicaJugador, renderJugador, powerBloque, soundJugador, bombaJugador, playertieneBT, buttonJugador);

    Entity &npc = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc{26.0f, 0, 22.0f};
    MiColor colorPersonalizado2(230, 41, 55, 255);
    renderComponent renderNpc{size, colorPersonalizado2};
    soundComponent soundNpc{};
    powerUpComponent powerBloqueNpc{};
    bombaComponent bombaNpc{};
    iaComponent npctieneBT{true};

    em.createEntityComponents(npc, fisicaNpc, renderNpc, powerBloqueNpc, soundNpc, bombaNpc, npctieneBT, buttonJugador);

    Entity &npc2 = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc2{2.0f, 0, 22.0f};
    MiColor colorPersonalizadoNPC(230, 41, 55, 255);
    renderComponent renderNpc2{size, colorPersonalizado2};
    soundComponent soundNpc2{};
    powerUpComponent powerBloqueNpc2{};
    bombaComponent bombaNpc2{};
    iaComponent npctieneBT2{true};

    em.createEntityComponents(npc2, fisicaNpc2, renderNpc2, powerBloqueNpc2, soundNpc2, bombaNpc2, npctieneBT2, buttonJugador);

    Entity &npc3 = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc3{26.0f, 0, 2.0f};
    MiColor colorPersonalizadoNPC2(230, 41, 55, 255);
    renderComponent renderNpc3{size, colorPersonalizado2};
    soundComponent soundNpc3{};
    powerUpComponent powerBloqueNpc3{};
    bombaComponent bombaNpc3{};
    iaComponent npctieneBT3{true};

    em.createEntityComponents(npc3, fisicaNpc3, renderNpc3, powerBloqueNpc3, soundNpc3, bombaNpc3, npctieneBT3, buttonJugador);
}

void Juego::init2players()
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
    buttonComponent buttonJugador{};

    em.createEntityComponents(player, fisicaJugador, renderJugador, powerBloque, soundJugador, bombaJugador, playertieneBT, buttonJugador);

    Entity &player2 = em.createEntity(EntityType::PLAYER);
    fisicaComponent fisicaNpc{26.0f, 0, 22.0f};
    MiColor colorPersonalizado2(230, 41, 55, 255);
    renderComponent renderNpc{size, colorPersonalizado2};
    soundComponent soundNpc{};
    powerUpComponent powerBloqueNpc{};
    bombaComponent bombaNpc{};
    iaComponent npctieneBT{false};

    em.createEntityComponents(player2, fisicaNpc, renderNpc, powerBloqueNpc, soundNpc, bombaNpc, npctieneBT, buttonJugador);

    Entity &npc2 = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc2{2.0f, 0, 22.0f};
    MiColor colorPersonalizadoNPC(230, 41, 55, 255);
    renderComponent renderNpc2{size, colorPersonalizado2};
    soundComponent soundNpc2{};
    powerUpComponent powerBloqueNpc2{};
    bombaComponent bombaNpc2{};
    iaComponent npctieneBT2{true};

    em.createEntityComponents(npc2, fisicaNpc2, renderNpc2, powerBloqueNpc2, soundNpc2, bombaNpc2, npctieneBT2, buttonJugador);

    Entity &npc3 = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc3{26.0f, 0, 2.0f};
    MiColor colorPersonalizadoNPC2(230, 41, 55, 255);
    renderComponent renderNpc3{size, colorPersonalizado2};
    soundComponent soundNpc3{};
    powerUpComponent powerBloqueNpc3{};
    bombaComponent bombaNpc3{};
    iaComponent npctieneBT3{true};

    em.createEntityComponents(npc3, fisicaNpc3, renderNpc3, powerBloqueNpc3, soundNpc3, bombaNpc3, npctieneBT3, buttonJugador);
}

void Juego::init3players()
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
    buttonComponent buttonJugador{};

    em.createEntityComponents(player, fisicaJugador, renderJugador, powerBloque, soundJugador, bombaJugador, playertieneBT, buttonJugador);

    Entity &player2 = em.createEntity(EntityType::PLAYER);
    fisicaComponent fisicaNpc{26.0f, 0, 22.0f};
    MiColor colorPersonalizado2(230, 41, 55, 255);
    renderComponent renderNpc{size, colorPersonalizado2};
    soundComponent soundNpc{};
    powerUpComponent powerBloqueNpc{};
    bombaComponent bombaNpc{};
    iaComponent npctieneBT{false};

    em.createEntityComponents(player2, fisicaNpc, renderNpc, powerBloqueNpc, soundNpc, bombaNpc, npctieneBT, buttonJugador);

    Entity &player3 = em.createEntity(EntityType::PLAYER);
    fisicaComponent fisicaNpc2{2.0f, 0, 22.0f};
    MiColor colorPersonalizadoNPC(230, 41, 55, 255);
    renderComponent renderNpc2{size, colorPersonalizado2};
    soundComponent soundNpc2{};
    powerUpComponent powerBloqueNpc2{};
    bombaComponent bombaNpc2{};
    iaComponent npctieneBT2{false};

    em.createEntityComponents(player3, fisicaNpc2, renderNpc2, powerBloqueNpc2, soundNpc2, bombaNpc2, npctieneBT2, buttonJugador);

    Entity &npc3 = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc3{26.0f, 0, 2.0f};
    MiColor colorPersonalizadoNPC2(230, 41, 55, 255);
    renderComponent renderNpc3{size, colorPersonalizado2};
    soundComponent soundNpc3{};
    powerUpComponent powerBloqueNpc3{};
    bombaComponent bombaNpc3{};
    iaComponent npctieneBT3{true};

    em.createEntityComponents(npc3, fisicaNpc3, renderNpc3, powerBloqueNpc3, soundNpc3, bombaNpc3, npctieneBT3, buttonJugador);
}

void Juego::init4players()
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
    buttonComponent buttonJugador{};

    em.createEntityComponents(player, fisicaJugador, renderJugador, powerBloque, soundJugador, bombaJugador, playertieneBT, buttonJugador);

    Entity &player2 = em.createEntity(EntityType::PLAYER);
    fisicaComponent fisicaNpc{26.0f, 0, 22.0f};
    MiColor colorPersonalizado2(230, 41, 55, 255);
    renderComponent renderNpc{size, colorPersonalizado2};
    soundComponent soundNpc{};
    powerUpComponent powerBloqueNpc{};
    bombaComponent bombaNpc{};
    iaComponent npctieneBT{false};

    em.createEntityComponents(player2, fisicaNpc, renderNpc, powerBloqueNpc, soundNpc, bombaNpc, npctieneBT, buttonJugador);

    Entity &player3 = em.createEntity(EntityType::PLAYER);
    fisicaComponent fisicaNpc2{2.0f, 0, 22.0f};
    MiColor colorPersonalizadoNPC(230, 41, 55, 255);
    renderComponent renderNpc2{size, colorPersonalizado2};
    soundComponent soundNpc2{};
    powerUpComponent powerBloqueNpc2{};
    bombaComponent bombaNpc2{};
    iaComponent npctieneBT2{false};

    em.createEntityComponents(player3, fisicaNpc2, renderNpc2, powerBloqueNpc2, soundNpc2, bombaNpc2, npctieneBT2, buttonJugador);

    Entity &player4 = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc3{26.0f, 0, 2.0f};
    MiColor colorPersonalizadoNPC2(230, 41, 55, 255);
    renderComponent renderNpc3{size, colorPersonalizado2};
    soundComponent soundNpc3{};
    powerUpComponent powerBloqueNpc3{};
    bombaComponent bombaNpc3{};
    iaComponent npctieneBT3{false};

    em.createEntityComponents(player4, fisicaNpc3, renderNpc3, powerBloqueNpc3, soundNpc3, bombaNpc3, npctieneBT3, buttonJugador);
}

void Juego::initNPCs()
{
    Entity &npc0 = em.createEntity(EntityType::PLAYER);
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
    iaComponent playertieneBT{true};
    buttonComponent buttonJugador{};

    em.createEntityComponents(npc0, fisicaJugador, renderJugador, powerBloque, soundJugador, bombaJugador, playertieneBT, buttonJugador);

    Entity &npc = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc{26.0f, 0, 22.0f};
    MiColor colorPersonalizado2(230, 41, 55, 255);
    renderComponent renderNpc{size, colorPersonalizado2};
    soundComponent soundNpc{};
    powerUpComponent powerBloqueNpc{};
    bombaComponent bombaNpc{};
    iaComponent npctieneBT{true};

    em.createEntityComponents(npc, fisicaNpc, renderNpc, powerBloqueNpc, soundNpc, bombaNpc, npctieneBT, buttonJugador);

    Entity &npc2 = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc2{2.0f, 0, 22.0f};
    MiColor colorPersonalizadoNPC(230, 41, 55, 255);
    renderComponent renderNpc2{size, colorPersonalizado2};
    soundComponent soundNpc2{};
    powerUpComponent powerBloqueNpc2{};
    bombaComponent bombaNpc2{};
    iaComponent npctieneBT2{true};

    em.createEntityComponents(npc2, fisicaNpc2, renderNpc2, powerBloqueNpc2, soundNpc2, bombaNpc2, npctieneBT2, buttonJugador);

    Entity &npc3 = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc3{26.0f, 0, 2.0f};
    MiColor colorPersonalizadoNPC2(230, 41, 55, 255);
    renderComponent renderNpc3{size, colorPersonalizado2};
    soundComponent soundNpc3{};
    powerUpComponent powerBloqueNpc3{};
    bombaComponent bombaNpc3{};
    iaComponent npctieneBT3{true};

    em.createEntityComponents(npc3, fisicaNpc3, renderNpc3, powerBloqueNpc3, soundNpc3, bombaNpc3, npctieneBT3, buttonJugador);
}

void Juego::iniciarEntidades()
{

    switch (numPlayers)
    {
    case 1:
        init1player();
        break;
    case 2:
        init2players();
        break;
    case 3:
        init3players();
        break;
    case 4:
        init4players();
        break;
    default:
        initNPCs();
        break;
    }
    
}

void Juego::iniciarMap()
{
    // Cargar el mapa desde un archivo JSON
    LevelLoader::cargarNivel("src/utils/niveles/nivel1.json", mapSystem);
    // Llama al método para rellenar bloques destruibles, dejando un 75% aproximadamente
    gameplay.rellenarBloquesDestruibles(mapSystem, 0.75f);
}

void Juego::iniciarIA()
{
    // Inicializa IA (esto crea el grafo)
    iaSystem.init(mapSystem.getMap());
    physics.saveIaSystem(iaSystem);

    // Calcula una sola vez la ruta A* (ejemplo: de nodo ID=112 a ID=0)
    auto &npc = em.getEntityOfType(EntityType::NPC);
    auto &fisica = em.fisicas.get(npc.fisica_key);
    fisica.vx = 0.0f;
    fisica.vz = 0.0f;

    // Asignamos el camino a Enemy (sólo una vez)
    // enemy.actualizarCamino(npcPath, em);

    for (Entity &entidad : em.getEntities())
    {
        if (entidad.type == EntityType::NPC)
        {
            auto &iacomponent = em.ia.get(entidad.ia_key);
            if (iacomponent.tieneBT == true)
            {
                iaSystem.crearUtility(em, entidad);
            }
            int id = entidad.getId();
            scheduler.addTaskIA(Task([this, id]()
                                     {
            // Buscar la entidad en el EntityManager usando su id
            Entity &ent = em.getEntity(id);
            iaSystem.ejecutarIASlice(em, ent, mapSystem.getMap(), bombSystem, mapSystem, 0.032f); }, 2, 0));
        }
        if (entidad.type == EntityType::PLAYER)
        {
            int id = entidad.getId();
            scheduler.addTaskFisica(Task([this, id]()
                                         {
            // Buscar la entidad en el EntityManager usando su id
            Entity &ent = em.getEntity(id);
            physics.update(em, inputSystem.getInputMap(), mapSystem, gameplay); }, 1, 0));
        }
    }
}
void Juego::iniciarTodo()
{
    animacion = true;
    perdido = false;
    compruebaJuego = true;
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(screenW, screenH, "BommbaMia");

    iniciarMap();
    //iniciarIA();
    physics.init(em);

    motorRaylib.iniciarMotor();

    // soundEngine->init("src/utils/audioConfig.json"); // Inicializar soundEngine con un archivo JSON

    const auto &mapMatrix = mapSystem.getMap(); // Obtiene el mapa
    motorRaylib.dibujaBloquesDestruibles(em, mapMatrix);
    mapSystem.printMap();
}

void Juego::reset()
{
    // Detener la música de la partida.

    eventSystem.clear();
    // Eliminar todas las entidades existentes.
    em.clear();

    // Reiniciar contadores y banderas del estado de la partida.
    minutosDeJuego = 1;
    contadorCuadrosJuego = 0;
    segundosIniciales = true;
    contadorCuadrosSegundosIniciales = 0;
    perdido = false;
    animacion = true;

    configurarEventos();
    // Re-inicializar la escena:
    animacion = true;
    perdido = false;
    compruebaJuego = true;
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(screenW, screenH, "BommbaMia");

    iniciarEntidades();
    iniciarMap();
    iniciarIA();
    motorRaylib.getMotorDeJuego().Reset();
    motorRaylib.ResetDibujadoDeMapa();
    motorRaylib.iniciarMotor();
    motorRaylib.resetAnimacion();

    const auto &mapMatrix = mapSystem.getMap(); // Obtiene el mapa
    motorRaylib.dibujaBloquesDestruibles(em, mapMatrix);
    mapSystem.printMap();
}

// ================================================================
//                      BUCLES DEL JUEGO
// ================================================================

void Juego::bucleJuegoUpdate()
{
    if (IsKeyPressed(KEY_O))
    {
        this->getESM()->SetAnterior(1);
        this->getESM()->cambiarEstado("Ajustes");
    }
    if (boolEntidades == false)
    {
        iniciarEntidades();
        iniciarIA();
        boolEntidades = true;
    }

    // Obtenemos la entidad del jugador
    Entity &player = em.getEntityOfType(EntityType::PLAYER);
    auto &fisicaPlayer = em.fisicas.get(player.fisica_key);
    // Entity &npc = em.getEntityOfType(EntityType::NPC);
    // auto &fisica = em.fisicas.get(npc.fisica_key);
    if (!PausarJuego)
    {
        if (!segundosIniciales && !perdido && !animacion)
        {
            // 1) Actualizar input del jugador
            inputSystem.actualizarInputMap(player);
            const auto &inputMap = inputSystem.getInputMap();

            // 2) Actualizar físicas
            // float deltaTime = GetFrameTime();
            ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(screenW, screenH, "BommbaMia");
            // float deltaTime = motorRaylib.getMotorDeJuego().getTiempoAcumulado();
            float deltaTime = 0.016f;
            // physics.update(em, inputMap, mapSystem, gameplay);
            scheduler.updateFisica();

            if (fisicaPlayer.vida <= 0)
            {
                fisicaPlayer.esFantasma = true;
            }
            auto NPCs = em.getEntitiesByType(EntityType::NPC);
            for (auto &npc : NPCs)
            {
                auto &fisica = em.fisicas.get(npc.fisica_key);
                if (fisica.vida <= 0)
                {
                    fisica.esFantasma = true;
                }
            }

            if (inputMap.at("placeBomb") && fisicaPlayer.esFantasma == false)
            {
                bombSystem.crearBomba(player, em, mapSystem);
            }
            else if (inputMap.at("placeBomb") && fisicaPlayer.esFantasma == true)
            {
                fisicaPlayer.estuneo = true;
            }
            // 3 Actualizar bombas
            bombSystem.updateBombs(em, deltaTime, mapSystem);

            // 4) Actualizar IA:
            scheduler.updateIA();

            if (enableMoveOrDie)
            {
                gameplay.moveOrDie();
            }
        }
    }

    // 5) Actualizar sistema de audio
    // soundEngine->update();

    // 6) Comprobar condiciones del juego
    comprobarJugadores();
    comprobarEscena(em, player);
}

void Juego::bucleJuegoRender()
{
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(screenW, screenH, "BommbaMia");
    const auto &mapMatrix = mapSystem.getMap(); // Obtiene el mapa
    motorRaylib.empezarEscena();
    motorRaylib.gameRender(em, seleccionActual, tiempoRestante, mapSystem, contadorCuadrosSegundosIniciales, physics, perdido, animacion, pintura);
    motorRaylib.acabarEscena();
}

// ================================================================
//                    MÉTODOS AUXILIARES
// ================================================================

void Juego::iniciarRonda()
{
    reset();
}

void Juego::finalizarRonda(bool ganaJugador, int id)
{
    auto &entidad = em.getEntity(id);
    auto &fisica = em.fisicas.get(entidad.fisica_key);
    if (ganaJugador)
    {
        contPlayer++;
    }
    else
    {
        if (id == 1)
        {
            contNPC++;
        }
        if (id == 2)
        {
            contNPC2++;
        }
        if (id == 3)
        {
            contNPC3++;
        }
    }
}

bool Juego::getTiempo()
{
    int segundosTotalesJuego = minutosDeJuego * 60;
    tiempoRestante = segundosTotalesJuego - (float)contadorCuadrosJuego / 60.0f;

    if (tiempoRestante < 0.0f)
        tiempoRestante = 0.0f;

    if (compruebaJuego)
    {
        if (segundosIniciales == false && perdido == false && animacion == false && PausarJuego == false)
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

void Juego::comprobarJugadores()
{
    auto &player = em.getEntityOfType(EntityType::PLAYER);
    auto &fisicaPlayer = em.fisicas.get(player.fisica_key);

    auto NPCs = em.getEntitiesByType(EntityType::NPC);

    if (fisicaPlayer.vida <= 0)
    {
        gameplay.aplicarModoFantasma(em, player);
    }

    for (auto &npc : NPCs)
    {
        auto &fisica = em.fisicas.get(npc.fisica_key);
        if (fisica.vida <= 0)
        {
            gameplay.aplicarModoFantasma(em, npc);
        }
    }
}

void Juego::comprobarEscena(EntityManager &em, Entity &p)
{
    int rondasTotales = gameplay.getRondasTotales();
    auto &fisica = em.fisicas.get(p.fisica_key);
    auto NPCs = em.getEntitiesByType(EntityType::NPC);

    //--------caso 3: Jugador muere------------
    if (fisica.vida <= 0.0f)
    {
        if (NPCs.size() == 1)
        {
            finalizarRonda(false, NPCs[0].getId());
        }
    }

    if (contPlayer == rondasTotales)
    {
        contPlayer = 0;
        contNPC = 0;
        contNPC2 = 0;
        contNPC3 = 0;
        this->getESM()->SetAnterior(1);
        this->getESM()->cambiarEstado("Win");
    }

    for (auto &npc : NPCs)
    {
        auto &fisicaNPC = em.fisicas.get(npc.fisica_key);
        if (contNPC == rondasTotales)
        {
            auto ganador = gameplay.determinarGanadorNPC(npc.getId());
            contPlayer = 0;
            contNPC = 0;
            contNPC2 = 0;
            contNPC3 = 0;
            this->getESM()->SetAnterior(1);
            this->getESM()->cambiarEstado("GameOver");
            break;
        }
        if (contNPC2 == rondasTotales)
        {
            auto ganador = gameplay.determinarGanadorNPC(npc.getId());
            contPlayer = 0;
            contNPC = 0;
            contNPC2 = 0;
            contNPC3 = 0;
            this->getESM()->SetAnterior(1);
            this->getESM()->cambiarEstado("GameOver");
            break;
        }
        if (contNPC3 == rondasTotales)
        {
            auto ganador = gameplay.determinarGanadorNPC(npc.getId());
            contPlayer = 0;
            contNPC = 0;
            contNPC2 = 0;
            contNPC3 = 0;
            this->getESM()->SetAnterior(1);
            this->getESM()->cambiarEstado("GameOver");
            break;
        }
    }
    //--------caso 2: Jugador mata NPCS------------
    auto &fisicaNPC1 = em.fisicas.get(NPCs[0].fisica_key);
    auto &fisicaNPC2 = em.fisicas.get(NPCs[1].fisica_key);
    auto &fisicaNPC3 = em.fisicas.get(NPCs[2].fisica_key);
    if (fisicaNPC1.vida <= 0.0f && fisicaNPC2.vida <= 0.0f && fisicaNPC3.vida <= 0.0f)
    {
        finalizarRonda(true, p.getId());
        reset();
    }
    //--------caso 1: Finaliza tiempo------------
    if (getTiempo() == false)
    {
        reset();
    }

    // this->getESM()->SetAnterior(1);
    // this->getESM()->cambiarEstado("Menu");

    if (segundosIniciales == true && animacion == false && PausarJuego == false)
    {
        contadorCuadrosSegundosIniciales++;
        if (contadorCuadrosSegundosIniciales >= cuadrosSegundosIniciales)
        {
            segundosIniciales = false;
        }
    }
    if (IsKeyPressed(KEY_ENTER))
    {
        finalizarRonda(true, p.getId());
        reset();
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
