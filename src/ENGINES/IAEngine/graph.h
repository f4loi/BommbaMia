#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <iostream>

class Conexion; //Declaracion adelantada

class Nodo {
    private:
        int id; //Identificador de nodo
        std::vector<Conexion*> conexiones; //Lista de conexiones salientes al nodo

    public:
        Nodo(int id);   //Constructor
        ~Nodo();        //Destructor
        int getId() const; //Devuelve ID del nodo
        void addConexion(Nodo* toNode, double cost); //Añade conexion a nodo X con coste Y
        const std::vector<Conexion*>& getConexiones() const; //Devuevle array de todas las conexiones salientes del nodo 
};

class Conexion {
    private: 
        Nodo* fromNodo; //Puntero nodo origen
        Nodo* toNodo;   //Puntero nodo objetivo
        double coste;    //Coste del camino

    public:
        Conexion(Nodo* from, Nodo* to, double cost);    //Constructor
        Nodo* getFrom() const;      //Getters. From
        Nodo* getTo() const;        //-------. To
        double getCoste() const;    //-------. Coste
};

class Grafo{
    private:
        std::vector<Nodo*> nodos;   //Grafo es un conjunto de nodos conectados entre si

    public:
        ~Grafo();   //Destruye grafo nodo y conexiones entre nodos
        Nodo* crearNodo(int id);    //Crea nodo y lo añade al grafo
        std::vector<Conexion*> getConexiones(Nodo* fromNodo) const; //Devuelve las conexiones de un nodo

        void inicializar(); // Crea todos los nodos y conexiones

        // NUEVO MÉTODO:
        Nodo* getNodoById(int id) const; // Devuelve el puntero a un nodo dado su ID, o nullptr si no existe
};

#endif // GRAPH_H
