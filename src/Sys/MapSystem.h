#ifndef MAPSYSTEM_H
#define MAPSYSTEM_H

#include <vector>

class MapSystem {
public:
    MapSystem(int width, int height);

    void setTile(int x, int y, int value); // Modificar una celda específica
    int getTile(int x, int y) const;      // Obtener el valor de una celda
    void printMap() const;                // Mostrar el mapa en consola (opcional)

private:
    std::vector<std::vector<int>> mapMatrix; // La matriz del mapa
    int width, height;                       // Dimensiones del mapa
};

#endif // MAPSYSTEM_H
