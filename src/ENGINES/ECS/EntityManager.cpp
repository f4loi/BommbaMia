#include "EntityManager.h"
#include <iostream>
#include "raylib.h"
#include <algorithm>

EntityManager::EntityManager(std::size_t defaultSize) : nextId(0)
{
    entities_.reserve(defaultSize);
}

Entity &EntityManager::createEntity(EntityType type)
{
    auto &entity = entities_.emplace_back();
    entity.id = nextId++;
    entity.type = type;
    return entity;
}

void EntityManager::createEntityComponents(Entity &entity, const fisicaComponent &fisica, const renderComponent &render)
{
    entity.fisica_key = fisicas.push_back(fisica);
    entity.render_key = renders.push_back(render);
}

void EntityManager::drawAll()
{
    for (auto &e : entities_)
    {
        if (fisicas.is_valid(e.fisica_key) && renders.is_valid(e.render_key))
        {
            auto &fisica = fisicas.get(e.fisica_key);
            auto &render = renders.get(e.render_key);
            DrawCube({fisica.x, fisica.y, fisica.z}, render.size, render.size, render.size, render.color);
        }
    }
}




void EntityManager::eraseEntity(int entityId)
{
    auto it = std::find_if(entities_.begin(), entities_.end(),
                           [entityId](const Entity &e)
                           { return e.id == entityId; });
    if (it != entities_.end())
    {
        fisicas.erase(it->fisica_key);
        renders.erase(it->render_key);
        entities_.erase(it);
    }
}


std::vector<Entity> EntityManager::getEntities(){
    return entities_;
}



void EntityManager::forEach(EntityType tipo, std::function<void(const Entity&)> func)
{
    for (const auto &e : entities_)
    {
        if (e.type == tipo)  // Filtra por tipo de entidad
        {
            func(e);  // Aplica la función a la entidad si coincide con el tipo
        }
    }
}