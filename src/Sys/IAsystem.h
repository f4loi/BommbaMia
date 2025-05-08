#ifndef IASYSTEM_H
#define IASYSTEM_H

#include <random> // Para std::random_device, std::mt19937, std::uniform_int_distribution
// #include "../utils/graph.h"
#include "../utils/astar.h"
#include <vector>
#include <unordered_map>
#include <cmath>
#include <tuple>
#include "../AlmondGE/EntityManager.h"
#include "../CMP/Entity.h"

// Heurística simple
// class SimpleHeuristic : public Heuristics {
// public:
//    double estimate(Nodo *current, Nodo *goal) const override
//    {
//        return 0;
//    }
//};

class IASystem
{
private:
    Grafo grafo; // Instancia del grafo usado por el sistema de IA
    int filas = 0;
    int columnas = 0;
public:
    // Inicialización del sistema
    void init(const std::vector<std::vector<int>>& mapSystem); // Configura los nodos y conexiones del grafo

    // Métodos para manejar el grafo
    Nodo *agregarNodo(int x, int y);
    void agregarNodoANido(int x, int y);
    void agregarConexion(int idDesde, int idHacia, double coste);

    // Métodos de búsqueda
    std::vector<Conexion *> encontrarCamino(int posX1, int posY1, int posX2, int posY2, const Heuristics &heuristica);

    // Métodos auxiliares
    Nodo *obtenerNodoPorId(int id) const;

    Grafo &getGrafo() { return grafo; }

    // void crearBT(EntityManager&, Entity&);
    // void ejecutarBT(EntityManager& em, Entity& entidad, std::vector<std::vector<int>> mapa, MapSystem& mapsys, BombSystem& bombsys);

    void ejecutarUtility(EntityManager &, Entity &, std::vector<std::vector<int>>, BombSystem &, MapSystem &);
    void ejecutarUtilityPintura(EntityManager&, Entity&, std::vector<std::vector<int>>, BombSystem&, MapSystem&);
    void crearUtility(EntityManager &, Entity &);
    void crearUtilityPintura(EntityManager &, Entity &);

    // Funciones Utility
    bool casillaEsSalva(std::vector<std::vector<int>> mapa, EntityManager &em, int miposx, int miposz) const;
    bool casillaAtravesable(int x, int y, const std::vector<std::vector<int>>& mapa);
    bool enRangoMapa(int x, int y);
    bool bloqueRRompible(int x, int y, const std::vector<std::vector<int>>& mapa);  



    bool calcularDanger(EntityManager &, Entity &, std::vector<std::vector<int>>) const;
    float calcularBombaCercana(EntityManager &em, Entity &entidad) const;
    float calcularDistanciaToTarget(EntityManager &em, Entity &entidad) const;
    bool calcularPosToTarget(EntityManager &em, Entity &entidad) const;
    bool calcularCanEscapeAfterBomb(EntityManager &em, Entity &entidad, std::vector<std::vector<int>> mapa);
    float calcularDistanceTraveled(EntityManager &em, Entity &entidad);

    int generarNumeroAleatorio(int min, int max)
    {
        // Crear un generador de números aleatorios
        static std::random_device rd;                      // Fuente de entropía
        static std::mt19937 gen(rd());                     // Generador Mersenne Twister con semilla aleatoria
        std::uniform_int_distribution<> distrib(min, max); // Distribución uniforme

        return distrib(gen); // Devuelve un número aleatorio en el rango [min, max]
    }

    void actualizarCamino(EntityManager &em, Entity &entidad);
    void update(EntityManager &em);

    bool isOnTileEnemy(float position, float tileSize, float velocity);

    // METODOS PARA EL SCHDULER
    void ejecutarIASlice(EntityManager &em, Entity &entidad,  std::vector<std::vector<int>> &mapa,
                         BombSystem &bombsystem, MapSystem &mapsystem, float tiempoMaximo);
    bool iaStep(EntityManager &em, Entity &entidad,  std::vector<std::vector<int>> &mapa,
                BombSystem &bombsystem, MapSystem &mapsystem);

    bool iaStepPintura(EntityManager &em, Entity &entidad,  std::vector<std::vector<int>> &mapa,
                BombSystem &bombsystem, MapSystem &mapsystem);
    void ejecutarIASlicePintura(EntityManager &em, Entity &entidad,  std::vector<std::vector<int>> &mapa,
                         BombSystem &bombsystem, MapSystem &mapsystem, float tiempoMaximo);


    // METODOS CALCULO IA ESCUTIA

    float enemigosCercanos(EntityManager &em, Entity &entidad) const;
    float bombasCercanas(EntityManager &em, Entity &entidad, std::vector<std::vector<int>>& mapa) const;
    float peligrosidadEnUnPunto(EntityManager& em, Entity& entidad, std::vector<std::vector<int>>& mapa) const;
    float calcularEspacioLibre(EntityManager& em, Entity& entidad, std::vector<std::vector<int>>& mapa) const;
    bool bloqueLibreAdyacente(EntityManager& em, Entity& entidad, std::vector<std::vector<int>>& mapa) const;
    bool alcanzaUnPW(EntityManager& em, Entity& entidad, std::vector<std::vector<int>>& mapa) const;
    // METODOS CALCULO IA MANU

    float distanciaPowerUp(EntityManager &em, Entity &pw) const;
    float calculoVida(EntityManager &em, Entity &entidad) const;
    float bloquesTotales(EntityManager &em, std::vector<std::vector<int>>& mapa)const;
    float pwObtenidos(EntityManager &em, Entity &entidad) const;


    //METODOS CALCULO OBJETIVO CAMINO
    float puntosDestruccionCruz(int x, int y, const std::vector<std::vector<int>>& mapa);
    float puntosAlineamientoEscape(std::pair<int, int> actual, std::pair<int, int> vecino, std::pair<int, int> velocidad);
    float puntosSeguridadCasilla(int x, int y, const std::vector<std::vector<int>>& mapa);
    bool puntosPowerUp(int x, int y, const std::vector<std::vector<int>>& mapa);
    float puntosAtacarCelda(const std::pair<int,int>& objetivo,const std::pair<int,int>& player, const std::vector<std::vector<int>>& mapa, const std::array<std::pair<int,int>,3> enemigos);
    int takeFocoTarget(int id, float x, float y, EntityManager& em, Entity& entidad, int foco, float pesado);
    float distanciaNormalizada(float x1, float y1, float x2, float y2);
    void moverFocoNpc(EntityManager& em, Entity& entidad);
    int sign(int h);
    float puntosColorear(int x, int y, const std::vector<std::vector<int>>& mapa, const std::vector<std::vector<int>>& mapaColor, int idColor);
    std::vector<Conexion*> valorarCasillas(int x, int y, const std::vector<std::vector<int>>& mapa, const std::vector<std::vector<int>>& mapaColores, EntityManager& em, Entity& entidad, int id);
    bool noQuieroMorir(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e);


};

// VARIABLES

#endif // IASYSTEM_H
