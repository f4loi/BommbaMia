#ifndef MAPSYSTEM_H
#define MAPSYSTEM_H

#include <vector>
#include <iostream>

class MapSystem
{
public:
    // Constructor: inicializa el mapa con el ancho y alto dados
    MapSystem(int width, int height);

    // Modifica el valor de una celda específica
    void setTile(int x, int y, int value);

    // Obtiene el valor de una celda específica
    int getTile(int x, int y) const;

    // Devuelve una referencia constante a la matriz completa del mapa
    const std::vector<std::vector<int>> &getMap() const;

    void setPowerUp(int x, int y, int powerUp);

    int getPowerUp(int x, int y) const;

    // Imprime la matriz del mapa en consola (útil para depuración)
    void printMap() const;

    int getWidth() const;

    int getHeight() const;

    //METODOS PARA EL MODO PINTURA
    void setTileColor(int x, int y, int value);

    int getTileColor(int x, int y) const;

    void printColorMap() const;

    const std::vector<std::vector<int>> &getColorMap() const;

    void resetColorMap();

private:
    std::vector<std::vector<int>> mapMatrix; // La matriz bidimensional del mapa
    std::vector<std::vector<int>> ColorMatrix;
    int width, height;                       // Dimensiones del mapa
};

#endif // MAPSYSTEM_H