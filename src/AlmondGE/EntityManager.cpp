#include "EntityManager.h"
#include "raylib.h"
#include <algorithm>
#include <iostream>
#include <cmath>

/*
EntityManager::EntityManager
Constructor de la clase EntityManager que inicializa la lista de entidades con un tamaño inicial predeterminado.
INPUTS:
  - defaultSize: Tamaño inicial para la reserva de la lista de entidades (std::size_t).
OUTPUTS: Ninguno.
*/
EntityManager::EntityManager(std::size_t defaultSize) : nextId(0)
{
    entities_.reserve(defaultSize); // Reserva espacio para evitar múltiples realocaciones
}

/*
EntityManager::createEntity
Crea una nueva entidad con un tipo especificado y un identificador único.
INPUTS:
  - type: Tipo de la entidad (EntityType).
OUTPUTS: Referencia a la entidad recién creada (Entity&).
*/
Entity &EntityManager::createEntity(EntityType type)
{
    auto &entity = entities_.emplace_back(); // Añade una nueva entidad al vector
    entity.id = nextId++;                    // Asigna un ID único a la entidad
    entity.type = type;                      // Establece el tipo de la entidad
    return entity;                           // Devuelve la referencia a la entidad creada
}

/*
EntityManager::createEntityComponents
Asocia componentes específicos a una entidad existente.
INPUTS:
  - entity: Referencia a la entidad a la que se asignarán los componentes (Entity&).
  - fisica: Componente de física (fisicaComponent).
  - render: Componente de renderizado (renderComponent).
  - powerUp: Componente de Power-Up (powerUpComponent).
OUTPUTS: Ninguno.
*/
void EntityManager::createEntityComponents(Entity &entity, const fisicaComponent &fisica, const renderComponent &render, const powerUpComponent &powerUp, const soundComponent &sound, const bombaComponent &bomba, const iaComponent &bt)
{
    // Asocia los componentes con claves únicas generadas por el Slotmap
    entity.fisica_key   = fisicas.push_back(fisica);
    entity.render_key   = renders.push_back(render);
    entity.powerUp_key  = powerUps.push_back(powerUp);
    entity.sound_key    = sounds.push_back(sound);
    entity.bomb_key     = bombs.push_back(bomba);
    entity.ia_key       = ia.push_back(bt);
}


/*
EntityManager::eraseEntity
Elimina una entidad específica basada en su identificador único, junto con sus componentes.
INPUTS:
  - entityId: Identificador único de la entidad a eliminar (int).
OUTPUTS: Ninguno.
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

        // Borrar los componentes de la entidad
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
        if(ia.is_valid(it->ia_key))
        {
            ia.erase(it->ia_key);
        }

        // Borrar la entidad del vector
        entities_.erase(it);
    }
}

/*
EntityManager::getEntities
Devuelve una lista de todas las entidades almacenadas.
INPUTS: Ninguno.
OUTPUTS: Vector con todas las entidades (std::vector<Entity>).
*/
std::vector<Entity> EntityManager::getEntities()
{
    return entities_; // Devuelve el vector que contiene todas las entidades
}

/*
EntityManager::forEach
Aplica una función a todas las entidades de un tipo específico.
INPUTS:
  - tipo: Tipo de entidad a filtrar (EntityType).
  - func: Función a aplicar a cada entidad filtrada (std::function<void(const Entity&)>).
OUTPUTS: Ninguno.
*/
void EntityManager::forEach(EntityType tipo, std::function<void(Entity &)> func)
{
    for (auto &e : entities_)
    {
        if (e.type == tipo) // Filtra por el tipo de entidad
        {
            func(e); // Aplica la función pasada como argumento
        }
    }
}

/*
EntityManager::getEntityOfType
Obtiene la primera entidad de un tipo específico.
INPUTS:
  - tipo: Tipo de entidad a buscar (EntityType).
OUTPUTS: Referencia a la entidad encontrada (Entity&).
EXCEPCIÓN: Lanza std::runtime_error si no se encuentra ninguna entidad del tipo especificado.
*/
Entity &EntityManager::getEntityOfType(EntityType tipo)
{
    auto it = std::find_if(entities_.begin(), entities_.end(),
                           [tipo](const Entity &e)
                           { return e.type == tipo; });

    if (it != entities_.end())
    {
        return *it; // Devuelve la entidad si se encuentra
    }
    else
    {
        throw std::runtime_error("Entity of type not found!"); // Lanza una excepción si no se encuentra
    }
}

/*
EntityManager::getEntitiesByType
--------------------------------
Devuelve todas las entidades de un tipo específico.
INPUTS:

tipo: Tipo de entidad a buscar (EntityType).
OUTPUTS:

std::vector<Entity>: Vector con todas las entidades del tipo especificado.
*/
std::vector<Entity> EntityManager::getEntitiesByType(EntityType tipo)
{
    std::vector<Entity> result; // Vector para almacenar las entidades encontradas

    // Iterar sobre todas las entidades y filtrar por tipo
    for (const auto &entity : entities_)
    {
        if (entity.type == tipo)
        {
            result.push_back(entity);
        }
    }

    return result; // Devuelve el vector con las entidades encontradas
}

/*
EntityManager::getEntity
Obtiene una entidad basada en su identificador único.
INPUTS:
  - entityId: Identificador único de la entidad a buscar (int).
OUTPUTS: Referencia a la entidad encontrada (Entity&).
EXCEPCIÓN: Lanza std::runtime_error si no se encuentra ninguna entidad con el ID especificado.
*/
Entity &EntityManager::getEntity(int entityId)
{
    auto it = std::find_if(entities_.begin(), entities_.end(),
                           [entityId](const Entity &e)
                           { return e.id == entityId; });

    if (it != entities_.end())
    {
        return *it; // Devuelve la entidad que coincide con el ID
    }
    else
    {
        throw std::runtime_error("Entity with specified ID not found!"); // Lanza una excepción si no se encuentra
    }
}

MiVector2 EntityManager::getTilePosition(MiVector3 position)
{
    MiVector2 tilePos;
    tilePos.x = (position.x / TILE_SIZE);
    tilePos.y = (position.z / TILE_SIZE);
    return tilePos;
}

void EntityManager::clear()
{
    // Elimina todas las entidades y sus componentes asociados.
    for (auto &e : entities_)
    {
        // Elimina los componentes asociados a la entidad si son válidos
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
    }

    // Borra el vector de entidades
    entities_.clear(); 

    // Reinicia cualquier otro estado que se deba restablecer
    nextId = 0; // Reinicia el contador de IDs para nuevas entidades
}