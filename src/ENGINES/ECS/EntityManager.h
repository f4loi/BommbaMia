#ifndef ENTITYMANAGER_H
#define ENTITYMANAGER_H

#include <vector>
#include "Components.h"
#include "entity.h"
#include "slotmap.hpp"

class EntityManager
{
public:
    EntityManager(std::size_t defaultSize = 100);
    Entity &createEntity(EntityType type);
    void createEntityComponents(Entity &entity, const fisicaComponent &fisica, const renderComponent &render);
    void drawAll();
    void eraseEntity(int entityId);

    Slotmap<fisicaComponent, 100> fisicas;
    Slotmap<renderComponent, 100> renders;

private:
    std::vector<Entity> entities_;
    int nextId;
};

#endif // ENTITYMANAGER_H
