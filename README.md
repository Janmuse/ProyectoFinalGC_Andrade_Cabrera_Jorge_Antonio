# ProyectoFinalGC_Andrade_Cabrera_Jorge_Antonio
Juego de arcade 3D con C hecho con Raylib (El juego se llamará "FireForce").

El jugador toma el papel de un agente de FireForce para detener al Rostro Supremo (un modelo facial poligonal con relieve en Z y cuatro expresiones dinámicas) a través de secuencias cinemáticas y combate en primera persona con disparos por raycasting.

## Estructura del proyecto

* `src/Main_5.c`: Código fuente principal (modelado facial, cola FIFO de cinemáticas, física y renderizado 3D/2D).
* `assets/`: Carpeta de recursos (toda la geometría y colores se generan por código).
* `doc/`: Documentación final del proyecto (`DoctoFinalGC_JAAC.pdf`).
* `build/`: Carpeta para los ejecutables compilados.

## Requisitos y compilación

Necesitas tener instalado el compilador **GCC** y la biblioteca **raylib** (con soporte para OpenGL).

* **En Linux:**
```bash
gcc src/Main_5.c -o build/FireForce -lraylib -lm
./build/FireForce
```
(Si te encuentras directamente dentro de src/ con el archivo fuente, también puedes compilar y ejecutar con gcc Main_5.c -o Main -lglut -lGLU -lGL -lm -lraylib && ./Main).

* **En Windows (MinGW):**
```bash
gcc src/Main_5.c -o build/FireForce.exe -lraylib -lopengl32 -lgdi32 -lwinmm
build\FireForce.exe
```

## Cómo jugar

El objetivo es derrotar al Rostro Supremo bajando su barra de vida de 100% a 0% con 5 impactos directos (cada golpe le quita 20% de vida y suma 500 puntos) para activar la cinemática final.

| Pantalla | Tecla / Acción | Función |
| :--- | :--- | :--- |
| **Menú Principal** | `1` | Inicia la cinemática de introducción (1 min 44 s). |
| **Menú Principal** | `2` | Entra directo al combate. |
| **Menú Principal** | `ESC` | Cierra el juego. |
| **Cinemática (Intro / Final)** | `P` | Pausa o reanuda la escena actual. |
| **Cinemática (Intro / Final)** | `ESPACIO` | Pasa a la siguiente toma de la cinemática. |
| **Cinemática (Intro / Final)** | `ENTER` | Salta la cinemática completa. |
| **Combate** | `Ratón` | Mueve la mira y da un ligero efecto de paralaje a la cámara. |
| **Combate** | `Clic Izquierdo` | Dispara hacia la mira. |
| **Combate** | `P` | Pausa el combate. |
| **Pausa** | `P` / `M` | Reanuda la partida (`P`) o vuelve al menú principal (`M`). |

---

## clonar el repositorio

para clonar el repositorio, se puede escribir en consola:

```
git clone https://github.com/Janmuse/ProyectoFinalGC_Andrade_Cabrera_Jorge_Antonio
```

## actualizar el repositorio local

trae los cambios nuevos del repositorio en github y los mezcla con tus archivos de una vez:

```
git pull
```

solo revisa y descarga lo nuevo de github, pero no toca tus archivos. sirve para ver qué cambió antes de decidir si lo aplicas:

```
git fetch origin
```

## descartar cambios locales

deja tu carpeta idéntica a la versión de github. todo lo que hayas modificado o guardado (commit) solo en tu computadora se pierde. **no se puede deshacer, úsalo solo si estás seguro.**

```
git reset --hard origin/main
```
