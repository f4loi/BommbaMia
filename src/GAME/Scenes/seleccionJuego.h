#ifndef SELECCION_H
#define SELECCION_H
#include "escena.h"
#include "sceneManager.h"
#include "../../ENGINES/GraphicEngine/motorGrafico.h" // Motor gráfico
#include "../../ENGINES/AlmondSE/AlmondSE.h"          // Interfaz AlmondSE
#include "../../ENGINES/GraphicEngine/GUIManager.h"

class Seleccion : public Escena
{
public:
    Seleccion(std::shared_ptr<AlmondSE> soundEngine);
    ~Seleccion();

    void iniciarSeleccion();     // Inicializa las variables del menú
    void bucleSeleccionUpdate(); // Actualiza el menú
    void bucleSeleccionRender(); // Renderiza el menú

    // Métodos virtuales de Escena sobrescritos
    void init() override
    {
        iniciarSeleccion();
    };
    void update() override
    {
        bucleSeleccionUpdate();
    };
    void render() override
    {
        bucleSeleccionRender();
    };

    void manejarClicBoton();

private:
    std::shared_ptr<AlmondSE> soundEngine;
    GUIManager guiManager;
    
};

#endif 