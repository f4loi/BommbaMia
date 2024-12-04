#ifndef MECANICAS_H
#define MECANICAS_H

#include "../../ENGINES/ECS/EntityManager.h"

void InputsKeyboared(EntityManager& , Entity& );
void move(Vector3 ,Entity&, EntityManager& );
void gameplay(EntityManager& );

#endif  // MECANICAS_H