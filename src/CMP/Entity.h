#ifndef ENTITY_H
#define ENTITY_H

#include "../../utils/slotmap.hpp"     // Incluye la definición de Slotmap para gestionar componentes
#include "BombaComponent.h"            // Incluye la definición de bombaComponent
#include "FisicaComponent.h"           // Incluye la definición de fisicaComponent
#include "PowerupComponent.h"          // Incluye la definición de powerUpComponent
#include "SoundComponent.h"            // Incluye la definición de soundComponent
#include "RenderComponent.h"           // Incluye la definición de renderComponent
#include "IAcomponent.h"               // Incluye la definición de iaComponent
#include "ButtonComponent.h"           // Incluye la definición de buttonComponent

/**
 * @brief Enumeración de tipos de entidad.
 *
 * Define los diferentes tipos de entidades que pueden existir en el juego,
 * lo que permite clasificar las entidades y determinar su comportamiento o propiedades específicas.
 */
enum class EntityType
{
    PLAYER,       ///< Entidad controlada por el jugador.
    NPC,          ///< Entidad controlada por IA (enemigos o aliados).
    BOMBA,        ///< Bomba colocada por un jugador o NPC.
    POWERUP,      ///< Objeto recolectable que otorga beneficios.
    DESTRUIBLE,   ///< Objeto que puede ser destruido, como bloques o muros.
    SOUND,         ///< Entidad utilizada para gestionar sonidos.
    BUTTON,       ///< Entidad utilizada para gestionar botones.
    PARTICULA   ///< Entidad utilizada para gestionar partículas.
};

/**
 * @brief Estructura que representa una entidad en el juego.
 *
 * Una entidad actúa como un contenedor que vincula componentes específicos a un identificador único,
 * permitiendo asociar comportamientos y datos de forma modular.
 */
struct Entity
{
    int id; ///< Identificador único de la entidad.

    EntityType type; ///< Tipo de entidad, basado en la enumeración @ref EntityType.

    /**
     * @brief Obtiene el identificador de la entidad.
     *
     * @return El ID de la entidad.
     */
    int getId(){
        return id;
    };

    // Claves para acceder a los componentes asociados a la entidad.
    // Estas claves son generadas por el Slotmap y permiten acceder a los datos
    // almacenados en las estructuras de componentes correspondientes.

    typename Slotmap<fisicaComponent, 100>::key_type fisica_key;   ///< Clave para el componente físico (posición, movimiento, etc.).
    typename Slotmap<renderComponent, 100>::key_type render_key;     ///< Clave para el componente de renderizado (apariencia de la entidad).
    typename Slotmap<powerUpComponent, 100>::key_type powerUp_key;   ///< Clave para el componente de power-up (ventajas temporales).
    typename Slotmap<soundComponent, 100>::key_type sound_key;       ///< Clave para el componente de sonido.
    typename Slotmap<bombaComponent, 100>::key_type bomb_key;        ///< Clave para el componente de bomba.
    typename Slotmap<iaComponent, 100>::key_type ia_key;             ///< Clave para el componente de IA.
    typename Slotmap<buttonComponent, 100>::key_type button_key;     ///< Clave para el componente de botón.
};

#endif // ENTITY_H
