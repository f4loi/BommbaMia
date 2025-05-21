#ifndef AJUSTES_H
#define AJUSTES_H
#include "escena.h"
#include "sceneManager.h"
#include "../../ENGINES/GraphicEngine/motorGrafico.h" // Motor gráfico
#include "../../Sys/SoundSystem.h"
#include "../../Sys/FisicaSystem.h"


class Ajustes : public Escena
{
public:
    Ajustes();
    ~Ajustes();

    void iniciarAjustes();     // Inicializa las variables del menú
    void bucleAjustesUpdate(); // Actualiza el menú
    void bucleAjustesRender(); // Renderiza el menú

    // Métodos virtuales de Escena sobrescritos
    void init() override
    {
        iniciarAjustes();
    };
    void update() override
    {
        bucleAjustesUpdate();
    };
    void render() override
    {
        bucleAjustesRender();
    };

    void volumenMusica(); // Ajusta el volumen de la música
    void volumenSFX();    // Ajusta el volumen de los efectos de sonido

    void manejarClicBoton(); // Manejar acciones de clics

    // variables
    float valor_musica = 0.3;
    float valor_sfx = 0.3;

private:
    
    EntityManager em;
    FisicaSystem physics;
    bool mouseReleased = true;
};

#endif