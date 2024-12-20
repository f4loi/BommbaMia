#ifndef COMPONENTS_H
#define COMPONENTS_H

#include "raylib.h" // Para usar `Color`
#include <string>   // Para usar `std::string`

/*------------------ COMPONENTES DE FÍSICA ------------------
 * Este componente se utiliza para representar la posición, velocidad, aceleración,
 * y otros aspectos físicos de una entidad. También incluye información sobre bombas
 * y colisiones.
 */

struct BoundingBOX
{
    Vector3 min; // Coordenadas mínimas del BoundingBox
    Vector3 max; // Coordenadas máximas del BoundingBox
};

struct fisicaComponent
{
    // Posición actual en el espacio tridimensional
    float x{}, y{}, z{};

    // Posición anterior, útil para detectar cambios o aplicar lógica de movimiento
    float prev_x{}, prev_y{}, prev_z{};

    // Velocidad en los ejes X, Y y Z
    float vx{0.0f}, vy{}, vz{0.0f};

    // Aceleración en los ejes X y Z (Y suele ser constante o controlada por gravedad)
    float ax{0.0f}, az{0.0f};

    // Velocidad máxima permitida
    float maxSpeed{0.2f};

    // Tiempo de retraso entre ciertas acciones, como colocar bombas
    float delay{0.5f};

    // Vida de la entidad (puede decrecer con daño o tiempo)
    float vida{200};

    // Tamaño del objeto en el espacio tridimensional
    Vector3 size{2.0f, 2.0f, 2.0f};

    // Caja delimitadora para detectar colisiones
    BoundingBOX boundingBox;

    // Método para actualizar la caja delimitadora según la posición y tamaño de la entidad
    void updateBoundingBox()
    {
        float reduccion = 0.90f; // Escala para reducir el tamaño de la caja respecto a la entidad
        boundingBox.min = {x - (size.x * reduccion) / 2.0f,
                           y - (size.y * reduccion) / 2.0f,
                           z - (size.z * reduccion) / 2.0f};

        boundingBox.max = {x + (size.x * reduccion) / 2.0f,
                           y + (size.y * reduccion) / 2.0f,
                           z + (size.z * reduccion) / 2.0f};
    }

    // Propiedades relacionadas con bombas
    bool isExploding{false};       // Indica si la bomba está en proceso de explosión
    float explosionDuration{1.0f}; // Duración en segundos de la explosión
    int expRange{3};               // Rango de la explosión (en tiles)
    int maxBombs{3};               // Máximo de bombas que la entidad puede colocar simultáneamente
    int bombsPlaced{0};            // Bombas actualmente colocadas por la entidad
    int ownerId{-1};               // Identificador de la entidad que colocó la bomba
    float lifetime{-1.0f};         // Tiempo de vida restante de la bomba
    bool explosionPropagated{false};
};

/*------------------ COMPONENTES DE RENDERIZADO ------------------
 * Este componente se utiliza para renderizar las entidades en pantalla.
 * Define cómo se ven las entidades en términos de tamaño y color.
 */

struct renderComponent
{
    float size{2.0f};   // Tamaño del cubo o esfera que representa la entidad
    Color color{WHITE}; // Color del cubo o esfera
};

/* ------------------ COMPONENTES DE POWER-UPS ------------------
 * Este componente representa un power-up, que son objetos que el jugador
 * puede recoger para obtener ventajas como aumentar el rango de explosión
 * o incrementar la velocidad.
 */

enum class PowerUpType
{
    BOMB_UP,        // Incrementa el número máximo de bombas que se pueden colocar
    BOMB_DOWN,      // Reduce el número máximo de bombas
    EXP_RANGE_UP,   // Incrementa el rango de explosión
    EXP_RANGE_DOWN, // Reduce el rango de explosión
    EXP_RANGE_MAX,  // Establece el rango de explosión al máximo permitido
    SPEED_UP,       // Incrementa la velocidad máxima
    SPEED_DOWN      // Reduce la velocidad máxima
};

// Este componente define un power-up activo en el juego
struct powerUpComponent
{
    PowerUpType type; // Tipo de power-up
};

struct soundComponent {
    std::string eventPath; // Ruta del evento de FMOD (por ejemplo: "event:/Explosion")
    bool playOnce{false};  // Indica si el sonido debe reproducirse una vez
    bool looping{false};   // Indica si el sonido debe repetirse en bucle
    bool isPlaying{false}; // Estado del sonido (si está activo o no)
    float volume{1.0f};    // Volumen del sonido (0.0f a 1.0f)
};

#endif // COMPONENTS_H
