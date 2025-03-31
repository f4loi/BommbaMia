// ================================================================
//                           INCLUDES
// ================================================================
#include "pintura.h"
#include "../../utils/miColor.h"
#include <cmath>
#include "../../utils/Const.h"
#include "../../utils/levelLoader.h"

// ================================================================
//                CONSTRUCTOR Y DESTRUCTOR
// ================================================================
Pintura::Pintura(ElMotorRaylib &motorRaylib, std::shared_ptr<AlmondSE> soundEngine)
    : motorRaylib(motorRaylib),
      soundEngine(std::move(soundEngine)), // Asignar el shared_ptr
      renderSys(motorRaylib, em),
      jugando(true),
      physics(),
      iaSystem(),
      bombSystem(),
      gameplay(em),
      inputSystem(&eventSystem),
      seleccionActual(0),
      tiempoRestante(0.0f),
      minutosDePintura(1),
      contadorCuadrosPintura(0),
      compruebaPintura(true),
      mapSystem(15, 13),
      perdido(false),
      animacion(true)
{
    configurarEventos();
}

Pintura::~Pintura()
{
    soundEngine->shutdown();
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    motorRaylib.closeMotor();
}

// ================================================================
//                     CONFIGURAR EVENTOS
// ================================================================
void Pintura::configurarEventos()
{
    // Suscribirse a los eventos de movimiento.
    eventSystem.subscribe(EventType::MOVE_RIGHT, [this](Entity &entity) {});

    eventSystem.subscribe(EventType::MOVE_LEFT, [this](Entity &entity) {});

    eventSystem.subscribe(EventType::MOVE_UP, [this](Entity &entity) {});

    eventSystem.subscribe(EventType::MOVE_DOWN, [this](Entity &entity) {});

    // Suscribirse al evento de colocar bomba.
    eventSystem.subscribe(EventType::PLACE_BOMB, [this](Entity &entity)
                          { bombSystem.crearBomba(entity, em, mapSystem); });

    // Suscribirse al evento de pausa.
    eventSystem.subscribe(EventType::PAUSE, [this](Entity &entity)
                          { jugando = !jugando; });
}

// ================================================================
//                 MÉTODOS DE INICIALIZACIÓN
// ================================================================

void Pintura::iniciarEntidades()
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

    Entity &npc2 = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc2{2.0f, 0, 22.0f};
    MiColor colorPersonalizadoNPC(230, 41, 55, 255);
    renderComponent renderNpc2{size, colorPersonalizado2};
    soundComponent soundNpc2{};
    powerUpComponent powerBloqueNpc2{};
    bombaComponent bombaNpc2{};
    iaComponent npctieneBT2{true};

    em.createEntityComponents(npc2, fisicaNpc2, renderNpc2, powerBloqueNpc2, soundNpc2, bombaNpc2, npctieneBT2);

    Entity &npc3 = em.createEntity(EntityType::NPC);
    fisicaComponent fisicaNpc3{26.0f, 0, 2.0f};
    MiColor colorPersonalizadoNPC2(230, 41, 55, 255);
    renderComponent renderNpc3{size, colorPersonalizado2};
    soundComponent soundNpc3{};
    powerUpComponent powerBloqueNpc3{};
    bombaComponent bombaNpc3{};
    iaComponent npctieneBT3{true};

    em.createEntityComponents(npc3, fisicaNpc3, renderNpc3, powerBloqueNpc3, soundNpc3, bombaNpc3, npctieneBT3);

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

void Pintura::iniciarMap()
{
    // Cargar el mapa desde un archivo JSON
    LevelLoader::cargarNivel("src/utils/niveles/nivel1.json", mapSystem);
    // Llama al método para rellenar bloques destruibles, dejando un 75% aproximadamente
    gameplay.rellenarBloquesDestruibles(mapSystem, 0.75f);
}

void Pintura::iniciarIA()
{
    // Inicializa IA (esto crea el grafo)
    iaSystem.init(mapSystem.getMap());
    physics.saveIaSystem(iaSystem);
    bombSystem.saveIaSystem(iaSystem);


    // Calcula una sola vez la ruta A* (ejemplo: de nodo ID=112 a ID=0)
    auto npc = em.getEntityOfType(EntityType::NPC);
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
        }
    }
}

void Pintura::iniciarTodo()
{
    animacion = true;
    perdido = false;
    compruebaPintura = true;
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(screenW, screenH, "BommbaMia");

    iniciarEntidades();
    iniciarMap();
    iniciarIA();
    motorRaylib.iniciarMotor();

    soundEngine->init("src/utils/audioConfig.json"); // Inicializar soundEngine con un archivo JSON

    const auto &mapMatrix = mapSystem.getMap(); // Obtiene el mapa
    motorRaylib.dibujaBloquesDestruibles(em, mapMatrix);
    mapSystem.printColorMap();
}

void Pintura::reset()
{
    // Detener la música de la partida.

    Entity &musicaPartida = em.getEntityOfType(EntityType::SOUND);
    soundEngine->stopSound(em, musicaPartida);

    eventSystem.clear();
    // Eliminar todas las entidades existentes.
    em.clear();
    mapSystem.resetColorMap();

    // Reiniciar contadores y banderas del estado de la partida.
    minutosDePintura = 1;
    contadorCuadrosPintura = 0;
    segundosIniciales = true;
    contadorCuadrosSegundosIniciales = 0;
    perdido = false;
    animacion = true;

    configurarEventos();
    // Re-inicializar la escena:
    animacion = true;
    perdido = false;
    compruebaPintura = true;
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(screenW, screenH, "BommbaMia");

    iniciarEntidades();
    iniciarMap();
    iniciarIA();
    motorRaylib.iniciarMotor();

    const auto &mapMatrix = mapSystem.getMap(); // Obtiene el mapa
    motorRaylib.dibujaBloquesDestruibles(em, mapMatrix);
    mapSystem.printMap();
}

// ================================================================
//                      BUCLES DEL Pintura
// ================================================================

void Pintura::buclePinturaUpdate()
{
    if (IsKeyPressed(KEY_O))
    {
        this->getESM()->SetAnterior(1);
        this->getESM()->cambiarEstado("Ajustes");
    }

    // Obtenemos la entidad del jugador
    Entity &player = em.getEntityOfType(EntityType::PLAYER);
    auto &fisicaPLAYER = em.fisicas.get(player.fisica_key);
    auto NPCs = em.getEntitiesByType(EntityType::NPC);
    auto &fisicaNPC1 = em.fisicas.get(NPCs[0].fisica_key);
    auto &fisicaNPC2 = em.fisicas.get(NPCs[1].fisica_key);
    auto &fisicaNPC3 = em.fisicas.get(NPCs[2].fisica_key);

    if (!PausarJuego)
    {
        if (!segundosIniciales && !perdido && !animacion)
        {
            float deltaTime = 0.016f;
            if (fisicaPLAYER.vida <= 0)
            {
                fisicaPLAYER.estaMuerto = true;
            }
            if (fisicaPLAYER.estaMuerto)
            {
                fisicaPLAYER.respawn -= deltaTime;
                if (fisicaPLAYER.respawn <= 0.0f)
                {
                    fisicaPLAYER.estaMuerto = false;
                    fisicaPLAYER.vida = 200;
                    fisicaPLAYER.x = 2.0f;
                    fisicaPLAYER.y = 0.0f;
                    fisicaPLAYER.z = 2.0f;
                    fisicaPLAYER.respawn = 3.0f;
                }
            }
            if (fisicaNPC1.vida <= 0)
            {
                fisicaNPC1.estaMuerto = true;
            }
            if (fisicaNPC1.estaMuerto)
            {
                fisicaNPC1.respawn -= deltaTime;
                if (fisicaNPC1.respawn <= 0.0f)
                {
                    fisicaNPC1.estaMuerto = false;
                    fisicaNPC1.vida = 200;
                    fisicaNPC1.x = 26.0f;
                    fisicaNPC1.y = 0.0f;
                    fisicaNPC1.z = 22.0f;
                    fisicaNPC1.respawn = 3.0f;
                }
            }
            if (fisicaNPC2.vida <= 0)
            {
                fisicaNPC2.estaMuerto = true;
            }
            if (fisicaNPC2.estaMuerto)
            {
                fisicaNPC2.respawn -= deltaTime;
                if (fisicaNPC2.respawn <= 0.0f)
                {
                    fisicaNPC2.estaMuerto = false;
                    fisicaNPC2.vida = 200;
                    fisicaNPC2.x = 2.0f;
                    fisicaNPC2.y = 0.0f;
                    fisicaNPC2.z = 22.0f;
                    fisicaNPC2.respawn = 3.0f;
                }
            }
            if (fisicaNPC3.vida <= 0)
            {
                fisicaNPC3.estaMuerto = true;
            }
            if (fisicaNPC3.estaMuerto)
            {
                fisicaNPC3.respawn -= deltaTime;
                if (fisicaNPC3.respawn <= 0.0f)
                {
                    fisicaNPC3.estaMuerto = false;
                    fisicaNPC3.vida = 200;
                    fisicaNPC3.x = 26.0f;
                    fisicaNPC3.y = 0.0f;
                    fisicaNPC3.z = 2.0f;
                    fisicaNPC3.respawn = 3.0f;
                }
            }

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
            inputSystem.actualizarInputMap(player);
            const auto &inputMap = inputSystem.getInputMap();

            // 2) Actualizar físicas
            // float deltaTime = GetFrameTime();

            physics.update(em, inputMap, mapSystem, gameplay);

            // 3 Actualizar bombas
            bombSystem.updateBombs(em, soundEngine.get(), deltaTime, mapSystem);

            // 4) Actualizar IA:
            for (Entity &npc : em.getEntities())
            {
                if (npc.type == EntityType::NPC)
                {
                    iaSystem.ejecutarUtility(em, npc, mapSystem.getMap(), bombSystem, mapSystem);
                }
            }

            if (enableMoveOrDie)
            {
                gameplay.moveOrDie();
            }
        }
    }

    // 5) Actualizar sistema de audio
    soundEngine->update();

    // 6) Comprobar condiciones del Pintura
    comprobarEscena(em, player);
}

void Pintura::buclePinturaRender()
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

bool Pintura::getTiempo()
{
    int segundosTotalesPintura = minutosDePintura * 60;
    tiempoRestante = segundosTotalesPintura - (float)contadorCuadrosPintura / 60.0f;

    if (tiempoRestante < 0.0f)
        tiempoRestante = 0.0f;

    if (compruebaPintura)
    {
        if (segundosIniciales == false && perdido == false && animacion == false && PausarJuego == false)
        {
            contadorCuadrosPintura++;
            if (contadorCuadrosPintura >= cuadrosMaximosPintura)
            {
                compruebaPintura = false;
            }
        }
    }

    if (tiempoRestante == 0)
    {
        return false;
    }
    return true;
}

void Pintura::finalizarRonda(bool ganaJugador, int id)
{
    auto entidad = em.getEntity(id);
    auto &fisica = em.fisicas.get(entidad.fisica_key);
    if (ganaJugador)
    {
        // fisica.rondasGanadas++;
    }
    else
    {
        // fisica.rondasGanadasNPC++;
    }
}

void Pintura::comprobarEscena(EntityManager &em, Entity &p)
{
    int rondasTotales = gameplay.getRondasTotales();
    auto &fisica = em.fisicas.get(p.fisica_key);
    auto NPCs = em.getEntitiesByType(EntityType::NPC);

    //--------caso 1: Finaliza tiempo------------
    if (getTiempo() == false)
    {
        auto ganador = setGanador();
        if (ganador == 1)
        {
            int contPlayer = 0;
            int contNpc = 0;
            int contNpc2 = 0;
            int contNpc3 = 0;
            reset();
            this->getESM()->SetAnterior(1);
            this->getESM()->cambiarEstado("Win");
        }
        if (ganador == 2)
        {
            int contPlayer = 0;
            int contNpc = 0;
            int contNpc2 = 0;
            int contNpc3 = 0;
            reset();
            this->getESM()->SetAnterior(1);
            this->getESM()->cambiarEstado("GameOver");
        }
        if (ganador == 3)
        {
            int contPlayer = 0;
            int contNpc = 0;
            int contNpc2 = 0;
            int contNpc3 = 0;
            reset();
            this->getESM()->SetAnterior(1);
            this->getESM()->cambiarEstado("GameOver");
        }
        if (ganador == 4)
        {
            int contPlayer = 0;
            int contNpc = 0;
            int contNpc2 = 0;
            int contNpc3 = 0;
            reset();
            this->getESM()->SetAnterior(1);
            this->getESM()->cambiarEstado("GameOver");
        }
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
}

void Pintura::init()
{
    iniciarTodo();
}

void Pintura::probarPowerUp()
{
    if (IsKeyPressed(KEY_P))
    {
        gameplay.aplicarPowerUp(em.getEntityOfType(EntityType::PLAYER), PowerUpType::BOMB_UP);
    }
}

int Pintura::setGanador()
{
    auto matrizPintura = mapSystem.getColorMap();

    for (int i = 0; i < matrizPintura.size(); i++)
    {
        for (int j = 0; j < matrizPintura[i].size(); j++)
        {
            if (matrizPintura[i][j] == 1)
            {
                contPlayer++;
            }
            if (matrizPintura[i][j] == 2)
            {
                contNpc++;
            }
            if (matrizPintura[i][j] == 3)
            {
                contNpc2++;
            }
            if (matrizPintura[i][j] == 4)
            {
                contNpc3++;
            }
        }
    }

    if (contPlayer > contNpc && contPlayer > contNpc2 && contPlayer > contNpc3)
    {
        return 1;
    }
    if (contNpc > contPlayer && contNpc > contNpc2 && contNpc > contNpc3)
    {
        return 2;
    }
    if (contNpc2 > contPlayer && contNpc2 > contNpc && contNpc2 > contNpc3)
    {
        return 3;
    }
    if (contNpc3 > contPlayer && contNpc3 > contNpc && contNpc3 > contNpc2)
    {
        return 4;
    }
}