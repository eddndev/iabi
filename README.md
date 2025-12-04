# IABI - Grid World Search Visualizer 🔍

Un visualizador interactivo de consola en C++ moderno para algoritmos de búsqueda informada y adversaria en entornos Grid World. Este proyecto demuestra la implementación de estrategias de pathfinding y optimización con una UI fluida y "refrescable".

## 🚀 Algoritmos Implementados

1.  **A* (A-Star):** Búsqueda completa y óptima usando heurísticas (Manhattan/Euclidiana).
2.  **Greedy Best-First Search:** Búsqueda voraz guiada solo por la heurística.
3.  **Escalada Simple (Hill Climbing):** Búsqueda local que avanza siempre al mejor vecino inmediato.
4.  **Escalada con Reinicio:** Variante estocástica que reinicia la búsqueda en puntos aleatorios si se atasca en óptimos locales.
5.  **Recocido Simulado (Simulated Annealing):** Algoritmo probabilístico inspirado en la metalurgia que permite movimientos subóptimos temporales para escapar de trampas.
6.  **MinMax con Poda Alfa-Beta:** Implementación adversaria (Agente vs Enemigo) donde el agente busca la meta mientras evade a un perseguidor inteligente.

## 🛠️ Características

*   **UI de Consola Moderna:** Renderizado limpio usando códigos ANSI, sin parpadeos molestos (double-buffering simulado con cursor positioning).
*   **Conectividad Dinámica:** Alterna entre **4-Vecinos** (N, S, E, O) y **8-Vecinos** (Diagonales) en tiempo real.
*   **Visualización Paso a Paso:** Observa la expansión de la frontera, nodos visitados y reconstrucción del camino.
*   **Mapas con Trampas:** Escenario diseñado específicamente con obstáculos en forma de "U" para probar la robustez de los algoritmos locales.

## 📦 Requisitos y Compilación

Este proyecto utiliza **CMake**.

### Requisitos
*   Compilador C++ compatible con C++17 (GCC, Clang, MSVC).
*   CMake 3.10+.

### Compilación

```bash
# 1. Crear directorio de construcción
cmake -S . -B build

# 2. Compilar
cmake --build build
```

### Ejecución

```bash
./build/iabi_app.exe
```

## 🎮 Controles

*   `1-6`: Seleccionar algoritmo.
*   `C`: Cambiar conectividad (4/8 vecinos).
*   `R`: Reiniciar estado del mapa.
*   `Q`: Salir.

## 👤 Autor

Desarrollado por **Eduardo Alonso** para la asignatura de Inteligencia Artificial.
