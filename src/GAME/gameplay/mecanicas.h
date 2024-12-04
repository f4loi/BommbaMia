#ifndef MECANICAS_H
#define MECANICAS_H

#include "../../ENGINES/ECS/EntityManager.h"

void InputsKeyboared(EntityManager& , Entity& );
Vector3 ControlDeAcceleraccion(fisicaComponent& );
void move(Vector3 ,Entity&, EntityManager& );
void creaBomba(const Entity& , EntityManager& );
void gameplay(EntityManager& );

#endif  // MECANICAS_H