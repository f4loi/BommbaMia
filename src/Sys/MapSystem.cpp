#include "MapSystem.h"
#include <iostream>

// Constructor
MapSystem::MapSystem(int width, int height) : width(width), height(height) {
    mapMatrix = std::vector<std::vector<int>>(height, std::vector<int>(width, 0)); // Inicializar con ceros
}

// Modificar una celda
void MapSystem::setTile(int x, int y, int value) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        mapMatrix[y][x] = value;
    } else {
        std::cerr << "Error: Coordenadas fuera del rango.\n";
    }
}

// Obtener el valor de una celda
int MapSystem::getTile(int x, int y) const {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        return mapMatrix[y][x];
    } else {
        std::cerr << "Error: Coordenadas fuera del rango.\n";
        return -1; // Valor de error
    }
}

// Mostrar el mapa en consola (opcional)
void MapSystem::printMap() const {
    for (const auto& row : mapMatrix) {
        for (int cell : row) {
            std::cout << cell << " ";
        }
        std::cout << "\n";
    }
}


// Obtener la matriz del mapa
const std::vector<std::vector<int>>& MapSystem::getMap() const {
    return mapMatrix;
}


int MapSystem::getWidth() const {
    return width;
}

int MapSystem::getHeight() const {
    return height;
}

void MapSystem::setPowerUp(int x, int y, int powerUp) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        mapMatrix[y][x] = powerUp;
    } else {
        std::cerr << "Error: Coordenadas fuera del rango.\n";
    }
}

int MapSystem::getPowerUp(int x, int y) const {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        return mapMatrix[y][x];
    } else {
        std::cerr << "Error: Coordenadas fuera del rango.\n";
        return -1; // Valor de error
    }
}   