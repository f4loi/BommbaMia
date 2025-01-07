#ifndef ENTITY_H
#define ENTITY_H

#include "../../utils/slotmap.hpp"     // Incluye la definición de Slotmap para gestionar componentes
#include "BombaComponent.h"    // Incluye las definiciones de fisicaComponent, renderComponent y powerUpComponent
#include "FisicaComponent.h"
#include "PowerupComponent.h"
#include "SoundComponent.h"
#include "RenderComponent.h"
#include "IAcomponent.h"


/* ------------------ ENUMERACIÓN: TIPOS DE ENTIDAD ------------------
 * Define los diferentes tipos de entidades que pueden existir en el juego.
 * Esto permite clasificar las entidades y determinar su comportamiento o
 * propiedades específicas en base al tipo.
 */

enum class EntityType
{
    PLAYER,       // Entidad controlada por el jugador
    NPC,          // Entidad controlada por IA (enemigos o aliados)
    BOMBA,        // Bomba colocada por un jugador o NPC
    POWERUP,      // Objeto recolectable que otorga beneficios
    DESTRUIBLE,    // Objeto que puede ser destruido, como bloques o muros
    SOUND
};

/* ------------------ ESTRUCTURA: ENTITY ------------------
 * Representa una entidad en el juego.
 * Una entidad actúa como un contenedor que vincula componentes específicos
 * a un identificador único, permitiendo asociar comportamientos y datos.
 */

struct Entity
{
    int id; // Identificador único de la entidad, necesario para distinguir entre entidades.

    EntityType type; // Tipo de entidad, basado en la enumeración `EntityType`.

    int getId(){
        return id;
    };

    // Claves para acceder a los diferentes componentes asociados a la entidad.
    // Estas claves son generadas por el `Slotmap` y permiten acceder a los datos 
    // almacenados en las estructuras de componentes correspondientes.

    typename Slotmap<fisicaComponent, 100>::key_type fisica_key; // Clave para el componente físico, que gestiona posición, movimiento, etc.

    typename Slotmap<renderComponent, 100>::key_type render_key; // Clave para el componente de renderizado, que define cómo se dibuja la entidad.

    typename Slotmap<powerUpComponent, 100>::key_type powerUp_key; // Clave para el componente de power-up, que gestiona ventajas temporales.

    typename Slotmap<soundComponent, 100>::key_type sound_key; // Clave para el componente de power-up, que gestiona ventajas temporales.

    typename Slotmap<bombaComponent, 100>::key_type bomb_key; // Clave para el componente de power-up, que gestiona ventajas temporales.

    typename Slotmap<iaComponent, 100>::key_type ia_key; // Clave para el componente de power-up, que gestiona ventajas temporales.

};


#endif // ENTITY_H
