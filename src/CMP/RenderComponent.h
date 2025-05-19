#pragma once 

#include "../utils/miColor.h"
#include "../ENGINES/GraphicEngine/BellotaEngine/AlmondNode.h"

/**
 * @brief Componente de renderizado.
 *
 * Este componente se utiliza para definir la apariencia visual de una entidad
 * en pantalla, especificando su tamaño y color.
 */
struct renderComponent
{
    float size{2.0f};         ///< Tamaño del cubo o esfera que representa la entidad.
    MiColor color{255, 255, 255, 255}; ///< Color del objeto, definido en formato RGBA.
    float rotacion{0.0f};
    std::string modeloPersonaje;    ///< Ruta al modelo del personaje
    AlmondNode* SusDatosEnElArbol{nullptr}; //contiene la direccion al nodo del arbol que representa esta entidad
    

    //BOTONES
    int x{}, y{}, ancho{}, largo{};
    std::string pathSprite;
    bool isHovered{false};

    bool cargadoEnElArbol{false}; //guardo un bool para saber si el nodo ya esta guardado en el arbol
    bool explosionaelrender{false};
    bool isRendering{false};

    //modo foco
    AlmondNode* TieneFoco{nullptr};
    bool cargadoEnElArbolFoco{false};
    int animacion{0}; ///< Elnumero de la animacion que esta activa
    bool animacionYaIniciada{false};
    bool colocandoBombaAnimacion{false};

};
