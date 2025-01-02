#include "Enemy.h"
#include <cmath>
#include <iostream>

// Tamaño del tile en el mundo
static const float TILE_SIZE = 2.0f;

void Enemy::actualizarCamino(const std::vector<Conexion*>& camino, EntityManager &em)
{
    path = camino;
    currentIndex = 0;

    std::cout << "[Enemy::actualizarCamino] Path size = " << path.size() << "\n";
    for (auto* c : path) {
        std::cout 
            << "  " << c->getFrom()->getId() << " (Fila: " << c->getFrom()->getPosX()
            << ", Columna: " << c->getFrom()->getPosY() << ") -> "
            << c->getTo()->getId()   << " (Fila: " << c->getTo()->getPosX()
            << ", Columna: " << c->getTo()->getPosY() << ")"
            << " | Coste: " << c->getCoste() << "\n";
    }
}

void Enemy::toMove(EntityManager &em, Entity &npc)
{
    // Si el camino está vacío o ya se completó, no hacemos nada
    if (path.empty() || currentIndex >= static_cast<int>(path.size())) return;

    // Número máximo de tiles que el NPC puede moverse por llamada
    const int maxSteps = 1; // Mover un tile por llamada para evitar movimientos diagonales

    for (int step = 0; step < maxSteps; ++step)
    {
        if (currentIndex >= static_cast<int>(path.size())) break;

        // Conexión actual y nodo objetivo
        Conexion* currentConn = path[currentIndex];
        Nodo* objetivo = currentConn->getTo();

        // Posiciones objetivo en tiles
        int targetFila = objetivo->getPosX(); // Filas
        int targetColumna = objetivo->getPosY(); // Columnas

        // Obtener la posición actual del NPC en tiles
        auto &fisica = em.fisicas.get(npc.fisica_key);
        int npcFila = fisica.tileX; // Filas
        int npcColumna = fisica.tileZ; // Columnas

        std::cout << "[Enemy::toMove] i=" << currentIndex 
                  << " | NPC=(" << npcFila << "," << npcColumna << ")"
                  << " | Obj=(" << targetFila << "," << targetColumna << ")\n";

        // Verificar si el NPC ya está en el tile objetivo
        if (npcFila == targetFila && npcColumna == targetColumna)
        {
            std::cout << "   -> Tile alcanzado, avanzamos al siguiente nodo...\n";
            currentIndex++;
            continue;
        }

        // Calcular la diferencia en tiles
        int dfila = targetFila - npcFila; // Diferencia en filas
        int dcolumna = targetColumna - npcColumna; // Diferencia en columnas

        // Decidir en qué eje mover: Priorizar Filas primero, luego Columnas
        if (dfila != 0)
        {
            // Normalizar la diferencia a -1 o 1 en Filas
            if (dfila > 0) dfila = 1;
            else if (dfila < 0) dfila = -1;

            // Mover en Filas
            fisica.tileX += dfila;
            fisica.x = fisica.tileX * TILE_SIZE; // Sincronizar posición en el mundo

            std::cout << "   -> Moviendo en Filas a tile: (" << fisica.tileX << ", " << fisica.tileZ << ")\n";

            // Verificar si se alcanzó el objetivo actual en Filas
            if (fisica.tileX == targetFila)
            {
                std::cout << "   -> Tile objetivo en Filas alcanzado.\n";
                // Solo avanzar al siguiente nodo si también en Columnas se ha alcanzado
                if (fisica.tileZ == targetColumna)
                {
                    currentIndex++;
                }
            }
        }
        else if (dcolumna != 0)
        {
            // Normalizar la diferencia a -1 o 1 en Columnas
            if (dcolumna > 0) dcolumna = 1;
            else if (dcolumna < 0) dcolumna = -1;

            // Mover en Columnas
            fisica.tileZ += dcolumna;
            fisica.z = fisica.tileZ * TILE_SIZE; // Sincronizar posición en el mundo

            std::cout << "   -> Moviendo en Columnas a tile: (" << fisica.tileX << ", " << fisica.tileZ << ")\n";

            // Verificar si se alcanzó el objetivo actual en Columnas
            if (fisica.tileZ == targetColumna)
            {
                std::cout << "   -> Tile objetivo en Columnas alcanzado.\n";
                // Solo avanzar al siguiente nodo si también en Filas se ha alcanzado
                if (fisica.tileX == targetFila)
                {
                    currentIndex++;
                }
            }
        }
    }
}


MiVector2 Enemy::getPosNpcTile(EntityManager &em, Entity &npc)
{
    auto &fisica = em.fisicas.get(npc.fisica_key);
    return { static_cast<float>(fisica.tileX), static_cast<float>(fisica.tileZ) }; // fila, columna
}

