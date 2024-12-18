#ifndef MECANICAS_H
#define MECANICAS_H

#include "../../ENGINES/ECS/EntityManager.h"
#include "../../ENGINES/musicEngine/audioManager.h" // Motor de audio

extern bool npcMovementEnabled;

/*
    InputsKeyboared
    ----------------
    Detecta las entradas del teclado y realiza las acciones correspondientes para el jugador.
    INPUTS:
        - EntityManager& em: Referencia al gestor de entidades.
        - Entity& jugador: Referencia a la entidad controlada por el jugador.
    OUTPUTS: Ninguno.
*/
void InputsKeyboared(EntityManager &em, Entity &jugador);

/*
    manejarInputsJugador
    ---------------------
    Maneja los inputs específicos del jugador y las acciones relacionadas, como la gestión
    del menú de power-ups.
    INPUTS:
        - EntityManager& em: Referencia al gestor de entidades.
        - int& seleccionActual: Índice del elemento seleccionado en el menú de power-ups.
        - Entity& jugador: Referencia al jugador.
    OUTPUTS: Ninguno.
*/
void manejarInputsJugador(EntityManager &em, int &seleccionActual, Entity &jugador);

/*
    alternarMovimientoNPC
    ----------------------
    Alterna el estado de movimiento de los NPCs con la tecla P.
    INPUTS:
        - bool& npcMovementEnabled: Referencia al estado de movimiento de los NPCs.
    OUTPUTS: Ninguno.
*/
void alternarMovimientoNPC(bool &npcMovementEnabled);

/*
    moverNPCs
    ---------
    Mueve los NPCs habilitados hacia un objetivo específico.
    INPUTS:
        - EntityManager& em: Referencia al gestor de entidades.
        - bool npcMovementEnabled: Estado del movimiento de los NPCs.
        - Entity& jugador: Referencia al jugador como objetivo.
    OUTPUTS: Ninguno.
*/
void moverNPCs(EntityManager &em, bool npcMovementEnabled, Entity &jugador);

/*
    actualizarBombas
    -----------------
    Actualiza el estado de las bombas, incluyendo la propagación de explosiones.
    INPUTS:
        - EntityManager& em: Referencia al gestor de entidades.
        - AudioSystem& audioSystem: Sistema de audio para reproducir sonidos.
        - float deltaTime: Tiempo transcurrido desde el último frame.
        - std::vector<int>& entitiesToRemove: Lista de IDs de entidades a eliminar.
    OUTPUTS: Ninguno.
*/
void actualizarBombas(EntityManager &em, AudioSystem &audioSystem, float deltaTime, std::vector<int> &entitiesToRemove);

/*
    eliminarEntidades
    ------------------
    Elimina entidades del EntityManager basándose en una lista de IDs.
    INPUTS:
        - EntityManager& em: Referencia al gestor de entidades.
        - const std::vector<int>& entitiesToRemove: Lista de IDs de entidades a eliminar.
    OUTPUTS: Ninguno.
*/
void eliminarEntidades(EntityManager &em, const std::vector<int> &entitiesToRemove);

/*
    propagarExplosiones
    --------------------
    Propaga las explosiones de una bomba a otras bombas cercanas.
    INPUTS:
        - EntityManager& em: Referencia al gestor de entidades.
        - const Entity& e: Referencia a la entidad de la bomba en explosión.
        - FisicaComponent& fisica: Componente físico de la bomba en explosión.
    OUTPUTS: Ninguno.
*/
void propagarExplosiones(EntityManager &em, const Entity &e);


/*
    calcularMovimientoNPC
    ----------------------
    Calcula el vector de movimiento para un NPC hacia un objetivo.
    INPUTS:
        - const Entity& npc: Referencia al NPC.
        - const Entity& objetivo: Referencia al objetivo.
        - EntityManager& em: Referencia al gestor de entidades.
    OUTPUTS:
        - Vector3: Vector de dirección calculado.
*/
Vector3 calcularMovimientoNPC(const Entity &npc, const Entity &objetivo, EntityManager &em);

/*
    moverNPC
    --------
    Mueve un NPC basado en un vector de dirección.
    INPUTS:
        - Entity& npc: Referencia al NPC.
        - Vector3 direccion: Vector de movimiento.
        - EntityManager& em: Referencia al gestor de entidades.
    OUTPUTS: Ninguno.
*/
void moverNPC(Entity &npc, Vector3 direccion, EntityManager &em);

/*
    ControlDeAcceleraccion
    ------------------------
    Controla la aceleración y velocidad del jugador, asegurándose de que se mantengan dentro de un rango válido.
    INPUTS:
        - fisicaComponent& fisica: Referencia al componente físico del jugador.
    OUTPUTS:
        - Vector3: Vector con las velocidades actualizadas en los ejes X, Y y Z.
*/
Vector3 ControlDeAcceleraccion(fisicaComponent &fisica);

/*
    move
    ----
    Actualiza la posición de una entidad en función de un vector de movimiento (delta).
    INPUTS:
        - Vector3 delta: Vector que indica el desplazamiento en los ejes X, Y y Z.
        - Entity& jugador: Referencia a la entidad a mover.
        - EntityManager& em: Referencia al gestor de entidades.
    OUTPUTS: Ninguno.
*/
void move(Vector3 delta, Entity &jugador, EntityManager &em);

/*
    creaBomba
    ---------
    Crea una bomba si el jugador no ha alcanzado su límite máximo de bombas activas.
    INPUTS:
        - const Entity& jugador: Referencia constante a la entidad del jugador.
        - EntityManager& em: Referencia al gestor de entidades.
    OUTPUTS: Ninguno.
*/
void creaBomba(const Entity &jugador, EntityManager &em);

/*
    gameplay
    ---------
    Gestiona todas las mecánicas principales del juego, incluyendo la entrada del jugador,
    actualización de bombas y menú de power-ups.
    INPUTS:
        - EntityManager& em: Referencia al gestor de entidades.
        - int& seleccionActual: Índice del elemento seleccionado en el menú de power-ups.
        - Entity& jugador: Referencia al jugador.
        - AudioSystem& audioSystem: Sistema de audio.
    OUTPUTS: Ninguno.
*/
void gameplay(EntityManager &em, int &seleccionActual, Entity &jugador, AudioSystem &audioSystem);

/*
    countActiveBombs
    -----------------
    Cuenta el número de bombas activas colocadas por una entidad específica.
    INPUTS:
        - const Entity& entity: Referencia constante a la entidad.
        - EntityManager& em: Referencia al gestor de entidades.
    OUTPUTS:
        - int: Número de bombas activas colocadas por la entidad.
*/
int countActiveBombs(const Entity &entity, EntityManager &em);

/*
    MoveOrDie
    ----------
    Reduce la vida del jugador si no se mueve o la aumenta si se mueve,
    con un límite máximo de vida.
    INPUTS:
        - EntityManager& em: Referencia al gestor de entidades.
    OUTPUTS: Ninguno.
*/
void MoveOrDie(EntityManager &em);

/*
    tocaBomba
    ---------
    Verifica si una bomba en explosión está dentro del rango de otra bomba.
    INPUTS:
        - const fisicaComponent& explodingBomb: Componente físico de la bomba en explosión.
        - const fisicaComponent& otherBomb: Componente físico de otra bomba.
    OUTPUTS:
        - bool: True si están dentro del rango de explosión, False en caso contrario.
*/
bool tocaBomba(const fisicaComponent &explodingBomb, const fisicaComponent &otherBomb);

/*
    aplicarPowerUp
    ---------------
    Aplica un power-up específico al jugador, modificando sus atributos.
    INPUTS:
        - Entity& jugador: Referencia a la entidad del jugador.
        - PowerUpType tipo: Tipo de power-up a aplicar.
        - EntityManager& em: Referencia al gestor de entidades.
    OUTPUTS: Ninguno.
*/
void aplicarPowerUp(Entity &jugador, PowerUpType tipo, EntityManager &em);

/*
    gestionarMenuPowerUps
    ----------------------
    Gestiona la navegación y selección del menú de power-ups.
    INPUTS:
        - int& seleccionActual: Índice del elemento seleccionado en el menú.
        - Entity& jugador: Referencia a la entidad del jugador.
        - EntityManager& em: Referencia al gestor de entidades.
    OUTPUTS: Ninguno.
*/
void gestionarMenuPowerUps(int &seleccionActual, Entity &jugador, EntityManager &em);

#endif // MECANICAS_H
