#ifndef ENTITY_H
#define ENTITY_H

#include "slotmap.hpp"     // Definición de Slotmap
#include "Components.h"    // Definición de fisicaComponent y renderComponent

// Enumeración para el tipo de entidad
enum class EntityType
{
    PLAYER,
    NPC
};

// Estructura que representa una entidad
struct Entity
{
    int id;                                                     // ID único
    EntityType type;                                            // Tipo de la entidad
    typename Slotmap<fisicaComponent, 100>::key_type fisica_key; // Clave para el componente físico
    typename Slotmap<renderComponent, 100>::key_type render_key; // Clave para el componente de renderizado
};

#endif // ENTITY_H
