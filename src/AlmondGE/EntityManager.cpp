#include "EntityManager.h"
#include <algorithm>
#include <iostream>
#include <cmath>

/**
 * @brief Constructor de la clase EntityManager.
 *
 * Inicializa la lista de entidades y reserva espacio para evitar múltiples realocaciones.
 *
 * @param defaultSize Tamaño inicial para la reserva de la lista de entidades.
 */
EntityManager::EntityManager(std::size_t defaultSize) : nextId(0)
{
    entities_.reserve(defaultSize);
}

/**
 * @brief Crea una nueva entidad.
 *
 * Crea y configura una entidad asignándole un identificador único y el tipo especificado.
 *
 * @param type Tipo de la entidad.
 * @return Referencia a la entidad recién creada.
 */
Entity &EntityManager::createEntity(EntityType type)
{
    auto &entity = entities_.emplace_back();
    entity.id = nextId++;
    entity.type = type;
    return entity;
}

/**
 * @brief Asocia componentes a una entidad.
 *
 * Vincula los componentes de física, renderizado, power-up, sonido, bomba e IA a la entidad,
 * asignando claves únicas para cada componente.
 *
 * @param entity Referencia a la entidad a la que se asignarán los componentes.
 * @param fisica Componente de física.
 * @param render Componente de renderizado.
 * @param powerUp Componente de power-up.
 * @param sound Componente de sonido.
 * @param bomba Componente de bomba.
 * @param bt Componente de IA.
 */
void EntityManager::createEntityComponents(Entity &entity, const fisicaComponent &fisica, const renderComponent &render, const powerUpComponent &powerUp, const soundComponent &sound, const bombaComponent &bomba, const iaComponent &bt, const buttonComponent &button)
{
    entity.fisica_key = fisicas.push_back(fisica);
    entity.render_key = renders.push_back(render);
    entity.powerUp_key = powerUps.push_back(powerUp);
    entity.sound_key = sounds.push_back(sound);
    entity.bomb_key = bombs.push_back(bomba);
    entity.ia_key = ia.push_back(bt);
    entity.button_key = buttons.push_back(button);
}

/**
 * @brief Elimina una entidad y sus componentes asociados.
 *
 * Busca la entidad por su identificador único y, si se encuentra, elimina todos sus componentes válidos
 * (física, renderizado, power-up, sonido, bomba, IA) y la remueve del vector de entidades.
 *
 * @param entityId Identificador único de la entidad a eliminar.
 */
void EntityManager::eraseEntity(int entityId)
{
    auto it = std::find_if(entities_.begin(), entities_.end(),
                           [entityId](const Entity &e)
                           { return e.id == entityId; });

    if (it != entities_.end())
    {
        // Si es una bomba, decrementar el contador de su dueño
        if (it->type == EntityType::BOMBA)
        {
            auto &bombFisica = bombs.get(it->bomb_key);

            Entity &owner = getEntity(bombFisica.ownerId);
            auto &ownerFisica = bombs.get(owner.bomb_key);

            if (ownerFisica.bombsPlaced > 0)
            {
                ownerFisica.bombsPlaced--;
            }
        }

        // Borrar los componentes asociados, verificando su validez
        if (fisicas.is_valid(it->fisica_key))
        {
            fisicas.erase(it->fisica_key);
        }

        if (renders.is_valid(it->render_key))
        {
            renders.erase(it->render_key);
        }

        if (powerUps.is_valid(it->powerUp_key))
        {
            powerUps.erase(it->powerUp_key);
        }

        if (sounds.is_valid(it->sound_key))
        {
            sounds.erase(it->sound_key);
        }
        if (bombs.is_valid(it->bomb_key))
        {
            bombs.erase(it->bomb_key);
        }
        if (ia.is_valid(it->ia_key))
        {
            ia.erase(it->ia_key);
        }
        if (buttons.is_valid(it->button_key))
        {
            buttons.erase(it->button_key);
        }

        // Elimina la entidad del vector
        entities_.erase(it);
    }
}

/**
 * @brief Devuelve todas las entidades.
 *
 * @return Un vector con todas las entidades almacenadas.
 */
std::vector<Entity> EntityManager::getEntities()
{
    return entities_;
}

/**
 * @brief Aplica una función a cada entidad de un tipo específico.
 *
 * Itera sobre todas las entidades y, si coinciden con el tipo especificado, aplica la función dada.
 *
 * @param tipo Tipo de entidad a filtrar.
 * @param func Función a aplicar a cada entidad filtrada.
 */
void EntityManager::forEach(EntityType tipo, std::function<void(Entity &)> func)
{
    for (auto &e : entities_)
    {
        if (e.type == tipo)
        {
            func(e);
        }
    }
}

/**
 * @brief Obtiene la primera entidad de un tipo específico.
 *
 * @param tipo Tipo de entidad a buscar.
 * @return Referencia a la entidad encontrada.
 * @throws std::runtime_error si no se encuentra ninguna entidad del tipo especificado.
 */
Entity &EntityManager::getEntityOfType(EntityType tipo)
{
    auto it = std::find_if(entities_.begin(), entities_.end(),
                           [tipo](const Entity &e)
                           { return e.type == tipo; });

    if (it != entities_.end())
    {
        return *it;
    }
    else
    {
        throw std::runtime_error("Entity of type not found!");
    }
}

/**
 * @brief Obtiene una entidad basada en su identificador único.
 *
 * Busca y devuelve la entidad que coincida con el identificador dado.
 *
 * @param entityId Identificador único de la entidad.
 * @return Referencia a la entidad encontrada.
 * @throws std::runtime_error si no se encuentra la entidad.
 */
Entity &EntityManager::getEntity(int entityId)
{
    auto it = std::find_if(entities_.begin(), entities_.end(),
                           [entityId](const Entity &e)
                           { return e.id == entityId; });
    if (it != entities_.end())
    {
        return *it;
    }
    else
    {
        throw std::runtime_error("Entity with specified ID not found!");
    }
}

/**
 * @brief Obtiene todas las entidades de un tipo específico.
 *
 * Filtra y devuelve un vector con todas las entidades que tengan el tipo especificado.
 *
 * @param tipo Tipo de entidad a buscar.
 * @return Vector con todas las entidades del tipo especificado.
 */
std::vector<Entity> EntityManager::getEntitiesByType(EntityType tipo)
{
    std::vector<Entity> result;
    for (const auto &entity : entities_)
    {
        if (entity.type == tipo)
        {
            result.push_back(entity);
        }
    }
    return result;
}

/**
 * @brief Obtiene punteros a todas las entidades de un tipo específico.
 *
 * @param tipo Tipo de entidad a buscar.
 * @return Vector con punteros a las entidades del tipo especificado.
 */
std::vector<Entity *> EntityManager::getEntitiesByTypePunteros(EntityType tipo)
{
    std::vector<Entity *> result;
    for (auto &entity : entities_)
    {
        if (entity.type == tipo)
        {
            result.push_back(&entity); // guardas punteros reales
        }
    }
    return result;
}

/**
 * @brief Calcula la posición en el mapa a partir de una posición 3D.
 *
 * A partir de una posición en 3D, calcula la posición en la cuadrícula (tile) correspondiente.
 *
 * @param position Posición 3D.
 * @return Posición en 2D (tile).
 */
MiVector2 EntityManager::getTilePosition(MiVector3 position)
{
    MiVector2 tilePos;
    tilePos.x = (position.x / TILE_SIZE);
    tilePos.y = (position.z / TILE_SIZE);
    return tilePos;
}

/**
 * @brief Elimina todas las entidades y sus componentes asociados.
 *
 * Borra todas las entidades y reinicia el contador de IDs para nuevas entidades.
 */
void EntityManager::clear()
{
    for (auto &e : entities_)
    {
        if (fisicas.is_valid(e.fisica_key))
        {
            fisicas.erase(e.fisica_key);
        }

        if (renders.is_valid(e.render_key))
        {
            renders.erase(e.render_key);
        }

        if (powerUps.is_valid(e.powerUp_key))
        {
            powerUps.erase(e.powerUp_key);
        }

        if (sounds.is_valid(e.sound_key))
        {
            sounds.erase(e.sound_key);
        }

        if (bombs.is_valid(e.bomb_key))
        {
            bombs.erase(e.bomb_key);
        }

        if (ia.is_valid(e.ia_key))
        {
            ia.erase(e.ia_key);
        }
        if (buttons.is_valid(e.button_key))
        {
            buttons.erase(e.button_key);
        }
    }

    entities_.clear();
    nextId = 0;
}

std::vector<Entity> EntityManager::getEnemies(Entity &entidad)
{
    std::vector<Entity> enemigos;
    for (auto &e : getEntitiesByType(EntityType::NPC))
    {
        if (e.getId() != entidad.getId())
        {
            enemigos.push_back(e);
        }
    }

    for (auto &e : getEntitiesByType(EntityType::PLAYER))
    {
        if (e.getId() != entidad.getId())
        {
            enemigos.push_back(e);
        }
    }

    return enemigos;
}

const std::vector<Entity> EntityManager::getBombs()
{
    std::vector<Entity> bombas;
    for (auto &e : getEntitiesByType(EntityType::BOMBA))
    {
        bombas.push_back(e);
    }
    return bombas;
}

/**
 * @brief Obtiene el ID de pintura asociado a una entidad.
 *
 * Devuelve el número de la entidad asociado a la pintura en el modo pintura.
 *
 * @param entityId ID de la entidad.
 * @return Número de la entidad asociado a la pintura.
 */
int EntityManager::getPinturaId(int entityId)
{
    auto Entidad = getEntity(entityId);

    auto &bombFisica = bombs.get(Entidad.bomb_key);

    return bombFisica.pinturaId;
}

/**
 * @brief Aplica una función a cada entidad de un tipo específico y las elimina.
 *
 * Itera sobre todas las entidades y, si coinciden con el tipo especificado, aplica la función dada
 * y luego elimina la entidad.
 *
 * @param tipo Tipo de entidad a filtrar.
 * @param func Función a aplicar a cada entidad filtrada.
 */
void EntityManager::forEachErase(EntityType tipo)
{
    for (auto it = entities_.begin(); it != entities_.end();)
    {
        if (it->type == tipo)
        {
            eraseEntity(it->id);
        }
        else
        {
            ++it;
        }
    }
}

/**
 * @brief Devuelve todas las entidades de la partida.
 *
 * @return Vector con todas las entidades activas en el juego.
 */
std::vector<Entity> EntityManager::getAllEntitiesInGame()
{
    std::vector<Entity> aux;
    for (auto &e : entities_)
    {
        if (e.type == EntityType::PLAYER || e.type == EntityType::NPC)
        {
            aux.push_back(e);
        }
    }
    return aux;
}