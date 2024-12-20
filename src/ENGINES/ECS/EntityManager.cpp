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
void EntityManager::createEntityComponents(Entity &entity, const fisicaComponent &fisica, const renderComponent &render, const powerUpComponent &powerUp, const soundComponent &sound)
{
    // Asocia los componentes con claves únicas generadas por el Slotmap
    entity.fisica_key = fisicas.push_back(fisica);
    entity.render_key = renders.push_back(render);
    entity.powerUp_key = powerUps.push_back(powerUp);
    entity.sound_key = sounds.push_back(sound);

}

/*
EntityManager::drawAll
Dibuja todas las entidades con componentes válidos de física y renderizado.
INPUTS: Ninguno.
OUTPUTS: Ninguno.
*/
void EntityManager::drawAll()
{
    for (auto &e : entities_)
    {
        if (fisicas.is_valid(e.fisica_key) && renders.is_valid(e.render_key))
        {
            auto &fisica = fisicas.get(e.fisica_key); // Obtiene el componente físico
            auto &render = renders.get(e.render_key); // Obtiene el componente de renderizado
            // Dibuja la entidad como un cubo con las propiedades de render y física
            DrawCube({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, render.color);
        }
    }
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
    std::cout << "Intentando borrar entidad con ID: " << entityId << std::endl;

    auto it = std::find_if(entities_.begin(), entities_.end(),
                           [entityId](const Entity &e)
                           { return e.id == entityId; });

    if (it != entities_.end())
    {
        std::cout << "Entidad encontrada. Tipo: " << static_cast<int>(it->type) << std::endl;

        // Si es una bomba, decrementar el contador de su dueño
        if (it->type == EntityType::BOMBA)
        {
            auto &bombFisica = fisicas.get(it->fisica_key);
            std::cout << "La entidad es una bomba. Propietario ID: " << bombFisica.ownerId << std::endl;

            try
            {
                Entity &owner = getEntity(bombFisica.ownerId);
                auto &ownerFisica = fisicas.get(owner.fisica_key);

                if (ownerFisica.bombsPlaced > 0)
                {
                    ownerFisica.bombsPlaced--;
                    std::cout << "Reduciendo bombas colocadas por el propietario. Bombas restantes: " << ownerFisica.bombsPlaced << std::endl;
                }
            }
            catch (const std::runtime_error &e)
            {
                std::cerr << "Error: Propietario de la bomba no encontrado. Detalle: " << e.what() << std::endl;
            }
        }

        // Borrar los componentes de la entidad
        if (fisicas.is_valid(it->fisica_key))
        {
            std::cout << "Borrando componente físico de la entidad." << std::endl;
            fisicas.erase(it->fisica_key);
        }
        else
        {
            std::cerr << "Advertencia: Componente físico no válido al intentar borrar." << std::endl;
        }

        if (renders.is_valid(it->render_key))
        {
            std::cout << "Borrando componente de render de la entidad." << std::endl;
            renders.erase(it->render_key);
        }
        else
        {
            std::cerr << "Advertencia: Componente de render no válido al intentar borrar." << std::endl;
        }

        if (powerUps.is_valid(it->powerUp_key))
        {
            std::cout << "Borrando componente de power-up de la entidad." << std::endl;
            powerUps.erase(it->powerUp_key);
        }
        if (sounds.is_valid(it->sound_key))
        {
            std::cout << "Borrando componente de power-up de la entidad." << std::endl;
            sounds.erase(it->sound_key);
        }
        else
        {
            std::cerr << "Advertencia: Componente de power-up no válido al intentar borrar." << std::endl;
        }

        // Borrar la entidad del vector
        entities_.erase(it);
        std::cout << "Entidad con ID " << entityId << " borrada correctamente." << std::endl;
    }
    else
    {
        std::cerr << "Error: Entidad con ID " << entityId << " no encontrada para borrar." << std::endl;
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


Vector2 EntityManager::getTilePosition(Vector3 position)
{
    Vector2 tilePos;
    tilePos.x = std::round(position.x / TILE_SIZE);
    tilePos.y = std::round(position.z / TILE_SIZE);
    return tilePos;
}