#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <iostream>
#include <unordered_set>
#include <array>
#include <algorithm>
#include <stdexcept>
#include <iomanip>

constexpr int K_radio_Bomba = 3;
constexpr int K_radio_Fuego = 1;
constexpr int K_radio_PowerUp = 5;
constexpr float K_valor_Bomba = 0.7f;
constexpr float K_valor_Fuego = 0.9f;
constexpr float K_valor_PowerUp = 0.8f;
constexpr float K_multiplicador_Bomba = 0.6f;
constexpr float K_multiplicador_Fuego = 0.5f;
constexpr float K_multiplicador_PowerUp = 0.4f;

class Conexion; //Declaracion adelantada

class Nodo {
    private:
        int id; //Identificador de nodo
        int posX;
        int posY;
        std::vector<Conexion*> conexiones; //Lista de conexiones salientes al nodo

    public:
        /*
            * Método: Nodo
            * --------------------
            * Constructor de la clase Nodo.
            * >INPUTS:
            *   - id: Identificador del nodo. (int)
            *   - pX: Posicion X del nodo. (int)
            *   - pY: Posicion Y del nodo. (int)
            * 
            * >OUTPUTS: Ninguno.
        */
        Nodo(int id, int pX, int pY);   //Constructor
        /*
            * Método: ~Nodo
            * --------------------
            * Destructor de la clase Nodo. Elimina todas las conexiones salientes del nodo.
            * >INPUTS: Ninguno.
            * >OUTPUTS: Ninguno.
        */
        ~Nodo();        //Destructor
        /*
            * Método: getId
            * --------------------
            * Devuelve el identificador del nodo.
            * >INPUTS: Ninguno.
            * >OUTPUTS:
            *   - Identificador del nodo (int).
        */
        int getId() const; //Devuelve ID del nodo
        /*
            * Método: getPosX
            * --------------------
            * Devuelve la posición X del nodo.
            * >INPUTS: Ninguno.
            * >OUTPUTS:
            *   - Posición X del nodo (int).
        */
        int getPosX() const;    //Devuelve Pos X
        /*
            * Método: getPosY
            * --------------------
            * Devuelve la posición Y del nodo.
            * >INPUTS: Ninguno.
            * >OUTPUTS:
            *   - Posición Y del nodo (int).
        */
        int getPosY() const;    //Devuelve Pos Y
        /*
            * Método: addConexion
            * --------------------
            * Añade una conexión a un nodo con un coste específico.
            * >INPUTS:
            *   - toNode: Nodo al que se conecta. (Nodo*)
            *   - cost: Coste de la conexión. (double)
            * 
            * >OUTPUTS: Ninguno.
        */
        void addConexion(Nodo* toNode, double cost); //Añade conexion a nodo X con coste Y
        /*
            * Método: getConexiones
            * --------------------
            * Devuelve todas las conexiones salientes del nodo.
            * >INPUTS: Ninguno.
            * >OUTPUTS:
            *   - Vector con las conexiones del nodo (std::vector<Conexion*>).
        */
        const std::vector<Conexion*>& getConexiones() const; //Devuevle array de todas las conexiones salientes del nodo 

        
};

class Conexion {
    private: 
        Nodo* fromNodo; //Puntero nodo origen
        Nodo* toNodo;   //Puntero nodo objetivo
        double coste;    //Coste del camino

    public:
        /*
            * Método: Conexion
            * --------------------
            * Constructor de la clase Conexion.
            * >INPUTS:
            *   - from: Nodo origen. (Nodo*)
            *   - to: Nodo destino. (Nodo*)
            *   - cost: Coste de la conexion. (double)
            * 
            * >OUTPUTS: Ninguno.
        */
        Conexion(Nodo* from, Nodo* to, double cost);    //Constructor
        /*
            * Método: getFrom
            * --------------------
            * Devuelve el nodo del que se crea la conexion, es decir el nodo "padre".
            * >INPUTS: Ninguno.
            * >OUTPUTS:
            *   - Puntero a nodo*.
        */
        Nodo* getFrom() const;      //Getters. From
        /*
            * Método: getTo
            * --------------------
            * Devuelve el nodo hacia el que se dirige la conexion, es decir el nodo "hijo".
            * >INPUTS: Ninguno.
            * >OUTPUTS:
            *   - Puntero a nodo*.
        */
        Nodo* getTo() const;        //-------. To
        /*
            * Método: getCoste
            * --------------------
            * Devuelve el coste de la conexion.
            * >INPUTS: Ninguno.
            * >OUTPUTS:
            *   - Coste de la conexion (double).
        */
        double getCoste() const;    //-------. Coste
        /*
        */
        void setCoste(double newCoste) { coste = newCoste; }

};

/*
    * Clase: Grafo
    * --------------------
    * Clase que representa un grafo de nodos y conexiones.
    * Contiene un vector de punteros a nodos.
*/
class Grafo{
    private:
        std::vector<Nodo*> nodos;   //Grafo es un conjunto de nodos conectados entre si
        std::vector<std::vector<Nodo*>> matrizIdNodos; //Matriz de nodos
        std::array<std::vector<Nodo*>, 32> nidos;
        

    public:
        /*
            * Método: Grafo
            * --------------------
            * Destrcutor de la clase Grafo. Elimina todas sus conexiones una a una.
            * >INPUTS: Ninguno.
            * >OUTPUTS: Ninguno.
        */
        ~Grafo();   //Destruye grafo nodo y conexiones entre nodos7
        /*
            * Método: crearNodo
            * --------------------
            * Crea un nodo y lo añade al grafo.
            * >INPUTS:
            *   - id: Identificador del nodo. (int)
            *   - posX: Posicion X del nodo. (int)
            *   - posY: Posicion Y del nodo. (int)
            * 
            * >OUTPUTS:
            *   - Puntero al nodo creado (Nodo*).
        */
        Nodo* crearNodo(int id, int posX, int posY);    //Crea nodo y lo añade al grafo
        /*
            * Método: getConexiones
            * --------------------
            * Devuelve todas las conexiones de un nodo.
            * >INPUTS:
            *   - fromNodo: Nodo del que se desean obtener las conexiones. (Nodo*)
            * 
            * >OUTPUTS:
            *   - Vector con las conexiones del nodo. (std::vector<Conexion*>)
        */
        std::vector<Conexion*> getConexiones(Nodo* fromNodo) const; //Devuelve las conexiones de un nodo
        /*
            * Método: inicializar
            * --------------------
            * Crea todos los nodos y conexiones del grafo.
            * >INPUTS: Ninguno.
            * >OUTPUTS: Ninguno.
        */
        void inicializar(const std::vector<std::vector<int>>& mapaMatriz); // Crea todos los nodos y conexiones
        /*
            * Método: getNodoById
            * --------------------
            * Devuelve un nodo por su identificador.
            * >INPUTS: Nodo del que se desea saber el ID. (int)
            * >OUTPUTS: Puntero al nodo con el ID especificado. (Nodo*)
        */
        Nodo* getNodoById(int id) const; // Devuelve el puntero a un nodo dado su ID, o nullptr si no existe
        /*
            * Método: getNodoByPos
            * --------------------
            * Devuelve un nodo por su posición en la matriz.
            * >INPUTS:
            *   - getX: Posicion X del nodo. (int)
            *   - getY: Posicion Y del nodo. (int)
            * 
            * >OUTPUTS: Puntero al nodo en la posicion especificada. (Nodo*)
        */
        Nodo* getNodoByPos(int getX, int getY) const; //Devuelve puntero a nodo por su posicion en la matriz.
        /*
            * Método: getLastNodoId
            * --------------------
            * Devuelve el identificador del último nodo creado.
            * >INPUTS: Ninguno.
            * >OUTPUTS: Identificador del último nodo creado. (int)
        */
        int getLastNodoId() const;

        void instalarNodo(int x, int y);

        void printMatrizNodos() const;
        void printConexionesNodos() const;

         /*
            * Método: limpiarNodos
            * --------------------
            Se usa en el reset porque sino al volver a iniciar la ia, se mantienen los nodos de la partida anterior y salta exception
        */
        void limpiarNodos();

        void actualizarZonaInfluencia(int x, int y, const std::vector<std::vector<int>>& mapa, bool poner_quitar);

        void inicializarNidos();

        /**
         * @brief 
         * 
         * @param nodo 
         * @return true 
         * @return false 
         */
        bool nodoInNido(Nodo& nodo) const;

        void recursivaIncluirNodosEnNidos(Nodo& nodo, int idNido);

        std::vector<Nodo*> buscarNidoPorNodo(Nodo* nodo) const;

        int buscarIdNidoPorNodo(Nodo* nodo) const;

        int buscarIdNidoPorPos(int x, int y) const;

        void integrarNodoInNido(Nodo& nodo);

        std::vector<Nodo*> getNido(int id) const {
            if(nidos[id][0] != nullptr) { return nidos[id];}
            else {return std::vector<Nodo*>();}
        }
};

#endif // GRAPH_H
