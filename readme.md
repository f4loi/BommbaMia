# Bombma Mia! v0.9.0 — Documentación Técnica

¡Bienvenido a la documentación oficial del videojuego **Bombma Mia!**, una experiencia multijugador explosiva desarrollada con un motor gráfico propio basado en **Raylib**, un sistema ECS personalizado y lógica modular orientada a sistemas.

---

## 🎮 ¿Qué es Bombma Mia?

_Bombma Mia_ es un videojuego competitivo inspirado en mecánicas clásicas de colocación de bombas, con soporte para múltiples jugadores y un enfoque en estrategia dinámica, IA y física interactiva.

---

## 🧠 Arquitectura del Proyecto

El proyecto sigue una arquitectura modular basada en un sistema **ECS (Entity-Component-System)**. Esto permite separar de forma clara los datos (componentes), la lógica (sistemas) y los objetos del mundo (entidades).

### Estructura de carpetas

src/
├── ENGINES/ # Motores gráficos y de sonido
├── GAME/ # Escenas del juego (menú, intro, selección, etc.)
├── Sys/ # Sistemas del ECS (física, IA, eventos, etc.)
├── utils/ # Utilidades: cronómetros, scheduler, IA manager...


---

## 🔧 Sistemas Principales

- **Motor Gráfico (ElMotorRaylib)**: Renderizado 2D con Raylib, sprites, transiciones, efectos visuales.
- **Motor de Sonido (AlmondSE)**: Manejo de efectos, música y ambientación.
- **Sistemas ECS**:
  - `InputSystem`: Control de jugadores
  - `GameplaySystem`: Lógica de juego
  - `RenderSystem`: Dibujado de entidades
  - `BombSystem`: Lógica de bombas y explosiones
  - `IASystem`: Comportamiento de NPCs
  - `EventSystem`: Gestión de eventos

---

## 📚 Escenas Implementadas

- `Intro`: Pantalla de presentación
- `Menu`: Menú principal interactivo
- `Seleccion`: Selección de modo y jugadores
- `SelecPersonajes`: Selección de personajes por jugador
- `Juego`: Modo competitivo clásico
- `Pintura`: Modo de juego alternativo
- `Win` / `GameOver`: Pantallas de resultado

---

## 🛠 Tecnologías Utilizadas

- **C++17**
- **Raylib**
- **Doxygen**
- **AlmondSE** (sistema propio de sonido)
- Arquitectura ECS personalizada

