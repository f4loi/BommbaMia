#include "mecanicas.h"
#include <cmath>  // Si necesitas funciones matemáticas
#include <stdexcept>
#include <iostream>
#include <algorithm>
#include "../ECS/entity.h"
#include "../ECS/EntityManager.h"


/*
    Comprueba si se a tocado algunas teclas del teclado.
    INPUTS  -> La entidad que controla el jugador y el Entitimanager
    OUPUTS  -> NO
    */
void InputsKeyboared(EntityManager &em, Entity& jugador ){
    auto &fisica = em.fisicas.get(jugador.fisica_key); // Componente de física, obtengo las fisicas del player
    
    //reseteo la acceleracion
    fisica.ax = 0.0f;
    fisica.az = 0.0f;

    if (IsKeyDown(KEY_RIGHT)){
        fisica.ax = 0.2f;
    } 
    if (IsKeyDown(KEY_LEFT)){
        fisica.ax = -0.2f;
    } 
    if (IsKeyDown(KEY_UP)){
        fisica.az = -0.2f;
    } 
    if (IsKeyDown(KEY_DOWN)){
        fisica.az = 0.2f;
    } 

    fisica.vx = std::clamp(fisica.vx + fisica.ax, - fisicaComponent::MAX_V,fisicaComponent::MAX_V);
    fisica.vz = std::clamp(fisica.vz + fisica.az, - fisicaComponent::MAX_V,fisicaComponent::MAX_V);
    // Aplicar desaceleración cuando no se esté presionando ninguna tecla
    if (fisica.ax == 0.0f && fisica.vx > 0) {
        fisica.vx = 0.0f;  // Desacelerar en positivo (hacia la derecha)
    } 
    else if (fisica.ax == 0.0f && fisica.vx < 0) {
            fisica.vx = 0.0f;  // Desacelerar en positivo (hacia la derecha)
    } 
    // Desaceleración en el eje Y
    else if (fisica.az == 0.0f && fisica.vz > 0) {
            fisica.vz = 0.0f;  // Desacelerar en positivo (hacia arriba)
        } 
    else if (fisica.az == 0.0f && fisica.vz < 0) {
            fisica.vz = 0.0f;  // Desacelerar en positivo (hacia arriba)
        } 
    

    // Asegurar que la velocidad no siga creciendo más allá de los límites
    fisica.vx = std::clamp(fisica.vx, -fisicaComponent::MAX_V, fisicaComponent::MAX_V);
    fisica.vz = std::clamp(fisica.vz, -fisicaComponent::MAX_V, fisicaComponent::MAX_V);

    // Mostrar información de depuración
   // std::cout << "Aceleración - ax: " << entity.ax << ", ay: " << entity.ay << std::endl;
   // std::cout << "Velocidad - vx: " << entity.vx << ", vy: " << entity.vy << std::endl;

    // Mover la entidad con la velocidad calculada
    move((Vector3){ fisica.vx, 0.0f, fisica.vz },jugador, em);
    

}

/*
    Actualiza las posiciones de las entidades.
    INPUTS  -> La entidad que controla el jugador y el Entitimanager
    OUPUTS  -> NO
    */
void move(Vector3 delta, Entity& jugador, EntityManager& em) {
    auto &fisica = em.fisicas.get(jugador.fisica_key);

    fisica.x += delta.x;
    fisica.y += delta.y;
    fisica.z += delta.z;
}

/*
    Realiza todas las funciones de gameplay
    INPUTS  -> La entidad que controla el jugador y el Entitimanager
    OUPUTS  -> NO
    */
void gameplay(EntityManager& em){
    //InputsKeyboared(jugador, em);
    std::vector<Entity> entities = em.getEntities();
     for (Entity& entity : entities) {
        if (entity.type == EntityType::PLAYER) {
            InputsKeyboared(em, entity);
            break; // Salir del bucle después de encontrar el jugador
        }
    }
}