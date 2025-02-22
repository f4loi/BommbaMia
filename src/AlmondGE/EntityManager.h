#pragma once

#include "../CMP/Entity.h"
#include "../utils/slotmap.hpp"  // Incluye la estructura de Slotmap para gestionar componentes
#include <vector>
#include <functional>   // Permite usar std::function para aplicar funciones a entidades
#include "../utils/miVector2.h"
#include "../utils/miVector3.h"

/*
 * Clase EntityManager
 * --------------------
 * Esta clase actúa como un gestor centralizado para las entidades del juego y sus componentes.
 * Es responsable de crear, gestionar y eliminar entidades, así como de asociarles componentes.
 */
class EntityManager
{
public:
    /*
     * Constructor: EntityManager
     * ---------------------------
     * Inicializa el gestor de entidades con un tamaño inicial predeterminado.
     * INPUTS:
     *   - defaultSize: Tamaño inicial para la reserva de espacio en el vector de entidades.
     *                  Por defecto, 100.
     * OUTPUTS: Ninguno.
     */
    EntityManager(std::size_t defaultSize = 100);
    /*
     * Método: createEntity
     * ---------------------
     * Crea una nueva entidad con un tipo especificado y un identificador único.
     * INPUTS:
     *   - type: Tipo de entidad (EntityType) a crear.
     * OUTPUTS:
     *   - Referencia a la entidad recién creada.
     */
    Entity &createEntity(EntityType type);
    /*
     * Método: createEntityComponents
     * -------------------------------
     * Asocia componentes de física, renderizado y power-up a una entidad existente.
     * INPUTS:
     *   - entity: Referencia a la entidad a la que se asignarán los componentes.
     *   - fisica: Componente de física (fisicaComponent).
     *   - render: Componente de renderizado (renderComponent).
     *   - powerUp: Componente de power-up (powerUpComponent).
     * OUTPUTS: Ninguno.
     */
    void createEntityComponents(Entity &entity, const fisicaComponent &fisica, const renderComponent &render, const powerUpComponent &powerUp, const soundComponent &sound, const bombaComponent &bomba, const iaComponent&);
    /*
     * Método: drawAll
     * ----------------
     * Dibuja todas las entidades que tienen componentes válidos de física y renderizado.
     * INPUTS: Ninguno.
     * OUTPUTS: Ninguno.
     */
    void drawAll();
    /*
     * Método: eraseEntity
     * --------------------
     * Elimina una entidad específica junto con todos sus componentes asociados.
     * INPUTS:
     *   - entityId: Identificador único de la entidad a eliminar.
     * OUTPUTS: Ninguno.
     */
    void eraseEntity(int entityId);
    /*
     * Método: getEntities
     * --------------------
     * Devuelve una lista de todas las entidades almacenadas.
     * INPUTS: Ninguno.
     * OUTPUTS:
     *   - Vector que contiene todas las entidades.
     */
    std::vector<Entity> getEntities();
    /*
     * Método: forEach
     * ----------------
     * Aplica una función a todas las entidades de un tipo específico.
     * INPUTS:
     *   - tipo: Tipo de entidad (EntityType) a filtrar.
     *   - func: Función (std::function<void(Entity&)>) a aplicar a cada entidad del tipo especificado.
     * OUTPUTS: Ninguno.
     */
    void forEach(EntityType tipo, std::function<void(Entity &)> func);
    /*
     * Método: getEntityOfType
     * ------------------------
     * Devuelve la primera entidad encontrada de un tipo específico.
     * INPUTS:
     *   - tipo: Tipo de entidad (EntityType) a buscar.
     * OUTPUTS:
     *   - Referencia a la entidad encontrada.
     * EXCEPCIÓN: Lanza std::runtime_error si no se encuentra ninguna entidad del tipo especificado.
     */
    Entity &getEntityOfType(EntityType tipo);
    std::vector<Entity> getEntitiesByType(EntityType tipo);
    /*
     * Método: getEntity
     * ------------------
     * Devuelve una entidad basada en su identificador único.
     * INPUTS:
     *   - entityId: Identificador único de la entidad a buscar.
     * OUTPUTS:
     *   - Referencia a la entidad encontrada.
     * EXCEPCIÓN: Lanza std::runtime_error si no se encuentra ninguna entidad con el ID especificado.
     */
    Entity &getEntity(int entityId);
    /*
     * Slotmaps para la gestión de componentes
     * ----------------------------------------
     * Slotmaps son estructuras que permiten almacenar componentes de manera eficiente
     * y acceder a ellos utilizando claves únicas. Aquí se gestionan:
     *   - Componentes de física (`fisicas`): Incluyen posición, movimiento, etc.
     *   - Componentes de renderizado (`renders`): Definen la apariencia de las entidades.
     *   - Componentes de power-ups (`powerUps`): Representan ventajas recolectables.
     */

    MiVector2 getTilePosition(MiVector3 position);

    void clear();

    Slotmap<fisicaComponent, 100> fisicas;   // Gestor de componentes físicos
    Slotmap<renderComponent, 100> renders;   // Gestor de componentes de renderizado
    Slotmap<powerUpComponent, 100> powerUps; // Gestor de componentes de power-ups
    Slotmap<soundComponent, 100> sounds;     // Gestor de componentes de power-ups
    Slotmap<bombaComponent, 100> bombs;     // Gestor de componentes de power-ups
    Slotmap<iaComponent, 100> ia;          // Gestor de componenetes de IA

private:
    /*
     * Vector de entidades
     * --------------------
     * Almacena todas las entidades activas en el juego.
     */
    std::vector<Entity> entities_;

    int TILE_SIZE = 2.0f;

    /*
     * ID único para cada entidad
     * ---------------------------
     * Se incrementa automáticamente con cada nueva entidad creada para garantizar
     * que cada entidad tenga un identificador único.
     */
    int nextId;
};


