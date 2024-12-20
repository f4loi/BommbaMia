#ifndef ESCENA_H
#define ESCENA_H

//declaracion anticipada del manager de escenas
class SceneManager;
class Escena
{
public:
    virtual ~Escena() = default;

    // Métodos virtuales puros que deben implementar las subclases
    virtual void init() = 0;   // Se ejecuta al cargar la escena
    virtual void update() = 0; // Lógica de la escena
    virtual void render() = 0;  // Dibujo de la escena
    //metodo que es igual para todas las ecenas, por eso se declara aqui
    virtual void inicializarEscena(SceneManager* manager) {
        esm = manager; // Asigna el puntero al SceneManager
    }
    
protected: // Para que las subclases puedan acceder a 'esm'
    SceneManager* esm = nullptr;
    /*
        Método: getESM
        ----------------------
        DEvuelve el esm para que se pueda cambiar la escena
    */
    SceneManager* getESM() {
        return esm;
    }
};

#endif 