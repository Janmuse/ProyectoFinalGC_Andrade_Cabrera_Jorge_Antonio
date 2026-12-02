#include <GL/freeglut_std.h>
#include <GL/gl.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>

//ESTRUCTURAS Y VARIABLES
typedef struct {
    int id;
    char nombre[25];
    float x;
    float y;
    float z;
    float h;
    float v;
}Vertice;

typedef struct {
    int id;
    float xserio;
    float yserio;
    float xfeliz;
    float yfeliz;
    float xtriste;
    float ytriste;
    float xenojado;
    float yenojado;
}Expresiones;

/*El grafo del rostro esta compuesto de puntos y las lineas que los unen*/
//TOTAL PUNTOS
#define TOTAL_PUNTOS 74
#define TOTAL_PUNTOS_EXPRESION 24
#define TEX_WIDTH 64
#define TEX_HEIGHT 64
static GLuint textura_id;   
static GLuint textura_boca_id;
static GLuint textura_cejas_id;
static GLuint textura_ojos_id;
static GLuint textura_iris_id;

// Variables de posición y dirección de la lámpara (spotlight)
static GLfloat light_position[] = {0.0f, 0.0f, 3.0f, 1.0f};      
static GLfloat light_direction[] = {0.0f, 0.0f,  -1.0f};    
static GLfloat light_intensity = 1.5f;  

//Propiedades de los materiales
const GLfloat mat_ambient[] = {0.1f, 0.1f, 0.1f, 1.0f};  

//Variables de posicion
static GLfloat rot_x = 0.0f;
static GLfloat rot_y = 0.0f;
static GLfloat pos_x = 0.0f;
static GLfloat pos_y = 0.0f;
static GLfloat escala = 1.0f;

static int modo_alambrico = 0;

Vertice vertices[TOTAL_PUNTOS] = {
    {0, "CabezaCusp", 0.00f, 0.49f},
    {1, "FrenteCusp", 0.00f, 0.35f},
    {2, "Frente", 0.00f, 0.21f},
    {3, "Tabique", 0.00f, 0.09f},
    {4, "Nariz", 0.00f, -0.01f},
    {5, "NarizFondo", 0.00f, -0.15f},
    {6, "Boca", 0.00f, -0.23f},
    {7, "BocaFondo", 0.00f, -0.28f},
    {8, "BarbillaCusp", 0.00f, -0.32f},
    {9, "BarbillaFondo", 0.00f, -0.43f},
    {10, "CabezaCuspDer", 0.14f, 0.47f},
    {11, "Cabeza Der", 0.28f, 0.41f},
    {12, "FrenteDer", 0.11f, 0.35f},
    {13, "LineaCabelloDere", 0.28f, 0.28f},
    {14, "SienDer", 0.37f, 0.24f},
    {15, "CejaCuspDer", 0.25f, 0.18f},
    {16, "CejaFondoDer", 0.24f, 0.15f},
    {17, "CejaInicioDer", 0.10f, 0.15f},
    {18, "CejaColaDer", 0.30f, 0.14f},
    {19, "OrejaCuspDer", 0.46f, 0.14f},
    {20, "OjoCuspInicioDer", 0.14f, 0.13f},
    {21, "OjoCuspColaDer", 0.22f, 0.12f},
    {22, "OjoColaDer", 0.25f, 0.10f},
    {23, "OJoInicioDer", 0.07f, 0.09f},
    {24, "OJoInicioFondoDer", 0.14f, 0.08f},
    {25, "OjoColaFondoDer", 0.20f, 0.08f},
    {26, "OrejaFinCuspDer", 0.49f, 0.08f},
    {27, "OrejaInicioCuspDer", 0.40f, 0.07f},
    {28, "OrejBajaFinDer", 0.44f, -0.05f},
    {29, "OrejaBajaInicioDer", 0.37f, -0.06f},
    {30, "PomuloDer", 0.25f, -0.07f},
    {31, "OrejaLobuloDer", 0.41f, -0.08f},
    {32, "PomuloFinDer", 0.33f, -0.09f},
    {33, "FosaNasalDer", 0.07f, -0.10f},
    {34, "ParteSuperiorBocaDer", 0.12f, -0.14f},
    {35, "LabioSuperiorDer", 0.07f, -0.20f},
    {36, "MandibulaAltaDer", 0.29f, -0.21f},
    {37, "MejillaDer", 0.23f, -0.22f},
    {38, "ComisuraBocaDer", 0.17f, -0.22f},
    {39, "LabioInferiorDer", 0.10f, -0.26f},
    {40, "MandibulaMediaDer", 0.24f, -0.28f},
    {41, "MandibulaBajaDer", 0.12f, -0.39f},
    {42, "CabezaCuspIzq", -0.14f, 0.47f},
    {43, "Cabeza Izq", -0.28f, 0.41f},
    {44, "FrenteIzq", -0.11f, 0.35f},
    {45, "LineaCabelloIzqe", -0.28f, 0.28f},
    {46, "SienIzq", -0.37f, 0.24f},
    {47, "CejaCuspIzq", -0.25f, 0.18f},
    {48, "CejaFondoIzq", -0.24f, 0.15f},
    {49, "CejaInicioIzq", -0.10f, 0.15f},
    {50, "CejaColaIzq", -0.30f, 0.14f},
    {51, "OrejaCuspIzq", -0.46f, 0.14f},
    {52, "OjoCuspInicioIzq", -0.14f, 0.13f},
    {53, "OjoCuspColaIzq", -0.22f, 0.12f},
    {54, "OjoCola_Izq", -0.25f, 0.10f},
    {55, "OJoInicioIzq", -0.07f, 0.09f},
    {56, "OJoInicioFondoIzq", -0.14f, 0.08f},
    {57, "OjoColaFondoIzq", -0.20f, 0.08f},
    {58, "OrejaFinCuspIzq", -0.49f, 0.08f},
    {59, "OrejaInicioCuspIzq", -0.40f, 0.07f},
    {60, "OrejBajaFinIzq", -0.44f, -0.05f},
    {61, "OrejaBajaInicioIzq2", -0.37f, -0.06f},
    {62, "PomuloIzq", -0.25f, -0.07f},
    {63, "OrejaLobuloIzq", -0.41f, -0.08f},
    {64, "PomuloFinIzq", -0.33f, -0.09f},
    {65, "FosaNasalIzq", -0.07f, -0.10f},
    {66, "ParteSuperiorBocaIzq", -0.12f, -0.14f},
    {67, "LabioSuperiorIzq", -0.07f, -0.20f},
    {68, "MandibulaAltaIzq", -0.29f, -0.21f},
    {69, "MejillaIzq", -0.23f, -0.22f},
    {70, "ComisuraBocaIzq", -0.17f, -0.22f}, 
    {71, "LabioInferiorIzq", -0.10f, -0.26f},
    {72, "MandibulaMediaIzq", -0.24f, -0.28f},
    {73, "MandibulaBajaIzq", -0.12f, -0.39f}
};

/*Una matriz que indica que punto(vertice) conecta con cual, contiene los ids tanto del punto de origen como destino
Cada fila representa una arista
Por ejemplo 7 , 39 representa las conexiones entre los puntos con esas Ids
Basta con escribir cada conexion una vez porque para la linea solo ocupamos dos puntos
Las aristas se basan en las posiciones logicas de los puntos por lo que podemos mover los puntos
sin perder la topologia*/
int aristas[195][2] = {
    {7, 39}, // BocaFondo <-> LabioInferiorDer
    {39, 38}, // LabioInferiorDer <-> ComisuraBocaDer
    {6, 38}, // Boca <-> ComisuraBocaDer
    {35, 38}, // LabioSuperiorDer <-> ComisuraBocaDer
    {35, 6}, // LabioSuperiorDer <-> Boca
    {9, 41}, // BarbillaFondo <-> MandibulaBajaDer
    {41, 40}, // MandibulaBajaDer <-> MandibulaAltaDer2
    {40, 36}, // MandibulaAltaDer2 <-> MandibulaAltaDer
    {36, 32}, // MandibulaAltaDer <-> PomuloFinDer
    {28, 26}, // OrejBajaFinDer <-> OrejaFinCuspDer
    {26, 19}, // OrejaFinCuspDer <-> OrejaCuspDer
    {19, 27}, // OrejaCuspDer <-> OrejaInicioCuspDer
    {27, 26}, // OrejaInicioCuspDer <-> OrejaFinCuspDer
    {8, 9}, // BarbillaCusp <-> BarbillaFondo
    {8, 41}, // BarbillaCusp <-> MandibulaBajaDer
    {8, 39}, // BarbillaCusp <-> LabioInferiorDer
    {8, 7}, // BarbillaCusp <-> BocaFondo
    {39, 41}, // LabioInferiorDer <-> MandibulaBajaDer
    {39, 40}, // LabioInferiorDer <-> MandibulaAltaDer2
    {40, 38}, // MandibulaAltaDer2 <-> ComisuraBocaDer
    {37, 38}, // MejillaDer <-> ComisuraBocaDer
    {37, 36}, // MejillaDer <-> MandibulaAltaDer
    {37, 40}, // MejillaDer <-> MandibulaAltaDer2
    {30, 32}, // PomuloDer <-> PomuloFinDer
    {30, 34}, // PomuloDer <-> ParteSuperiorBocaDer
    {34, 37}, // ParteSuperiorBocaDer <-> MejillaDer
    {37, 32}, // MejillaDer <-> PomuloFinDer
    {30, 37}, // PomuloDer <-> MejillaDer
    {35, 34}, // LabioSuperiorDer <-> ParteSuperiorBocaDer
    {34, 38}, // ParteSuperiorBocaDer <-> ComisuraBocaDer
    {34, 33}, // ParteSuperiorBocaDer <-> FosaNasalDer
    {33, 5}, // FosaNasalDer <-> NarizFondo
    {5, 34}, // NarizFondo <-> ParteSuperiorBocaDer
    {6, 5}, // Boca <-> NarizFondo
    {33, 4}, // FosaNasalDer <-> Nariz
    {4, 5}, // Nariz <-> NarizFondo
    {33, 24}, // FosaNasalDer <-> OJoInicioFondoDer
    {3, 4}, // Tabique <-> Nariz
    {2, 3}, // Frente <-> Tabique
    {1, 2}, // FrenteCusp <-> Frente
    {12, 10}, // FrenteDer <-> CabezaCuspDer
    {10, 1}, // CabezaCuspDer <-> FrenteCusp
    {12, 0}, // FrenteDer <-> CabezaCusp
    {0, 1}, // CabezaCusp <-> FrenteCusp
    {0, 10}, // CabezaCusp <-> CabezaCuspDer
    {10, 11}, // CabezaCuspDer <-> Cabeza Der
    {11, 14}, // Cabeza Der <-> SienDer
    {14, 13}, // SienDer <-> LineaCabelloDere
    {13, 12}, // LineaCabelloDere <-> FrenteDer
    {2, 12}, // Frente <-> FrenteDer
    {13, 2}, // LineaCabelloDere <-> Frente
    {15, 12}, // CejaCuspDer <-> FrenteDer
    {18, 13}, // CejaColaDer <-> LineaCabelloDere
    {27, 14}, // OrejaInicioCuspDer <-> SienDer
    {18, 14}, // CejaColaDer <-> SienDer
    {27, 18}, // OrejaInicioCuspDer <-> CejaColaDer
    {31, 28}, // OrejaLobuloDer <-> OrejBajaFinDer
    {31, 29}, // OrejaLobuloDer <-> OrejaBajaInicioDer
    {29, 32}, // OrejaBajaInicioDer <-> PomuloFinDer
    {29, 26}, // OrejaBajaInicioDer <-> OrejaFinCuspDer
    {27, 28}, // OrejaInicioCuspDer <-> OrejBajaFinDer
    {29, 28}, // OrejaBajaInicioDer <-> OrejBajaFinDer
    {29, 27}, // OrejaBajaInicioDer <-> OrejaInicioCuspDer
    {30, 29}, // PomuloDer <-> OrejaBajaInicioDer
    {27, 30}, // OrejaInicioCuspDer <-> PomuloDer
    {24, 34}, // OJoInicioFondoDer <-> ParteSuperiorBocaDer
    {24, 30}, // OJoInicioFondoDer <-> PomuloDer
    {25, 30}, // OjoColaFondoDer <-> PomuloDer
    {22, 25}, // OjoCola <-> OjoColaFondoDer
    {25, 24}, // OjoColaFondoDer <-> OJoInicioFondoDer
    {22, 27}, // OjoCola <-> OrejaInicioCuspDer
    {30, 22}, // PomuloDer <-> OjoCola
    {24, 4}, // OJoInicioFondoDer <-> Nariz
    {24, 23}, // OJoInicioFondoDer <-> OJoInicioDer
    {23, 4}, // OJoInicioDer <-> Nariz
    {23, 3}, // OJoInicioDer <-> Tabique
    {3, 17}, // Tabique <-> CejaInicioDer
    {17, 23}, // CejaInicioDer <-> OJoInicioDer
    {17, 20}, // CejaInicioDer <-> OjoCuspInicioDer
    {20, 23}, // OjoCuspInicioDer <-> OJoInicioDer
    {20, 21}, // OjoCuspInicioDer <-> OjoCuspColaDer
    {21, 22}, // OjoCuspColaDer <-> OjoCola
    {2, 17}, // Frente <-> CejaInicioDer
    {2, 15}, // Frente <-> CejaCuspDer
    {17, 15}, // CejaInicioDer <-> CejaCuspDer
    {18, 15}, // CejaColaDer <-> CejaCuspDer
    {16, 18}, // CejaFondoDer <-> CejaColaDer
    {16, 17}, // CejaFondoDer <-> CejaInicioDer
    {21, 17}, // OjoCuspColaDer <-> CejaInicioDer
    {22, 18}, // OjoCola <-> CejaColaDer
    {18, 21}, // CejaColaDer <-> OjoCuspColaDer
    {21, 16}, // OjoCuspColaDer <-> CejaFondoDer
    {12, 11}, // FrenteDer <-> Cabeza Der
    {35, 5}, // LabioSuperiorDer <-> NarizFondo
    {12, 1}, // FrenteDer <-> FrenteCusp
    {7, 71}, // BocaFondo <-> LabioInferiorIzq
    {71, 70}, // LabioInferiorIzq <-> ComisuraBocaIzq
    {6, 70}, // Boca <-> ComisuraBocaIzq
    {67, 70}, // LabioSuperiorIzq <-> ComisuraBocaIzq
    {67, 6}, // LabioSuperiorIzq <-> Boca
    {9, 73}, // BarbillaFondo <-> MandibulaBajaIzq
    {73, 72}, // MandibulaBajaIzq <-> MandibulaAltaIzq2
    {72, 68}, // MandibulaAltaIzq2 <-> MandibulaAltaIzq
    {68, 64}, // MandibulaAltaIzq <-> PomuloFinIzq
    {60, 58}, // OrejBajaFinIzq <-> OrejaFinCuspIzq
    {58, 51}, // OrejaFinCuspIzq <-> OrejaCuspIzq
    {51, 59}, // OrejaCuspIzq <-> OrejaInicioCuspIzq
    {59, 58}, // OrejaInicioCuspIzq <-> OrejaFinCuspIzq
    {8, 73}, // BarbillaCusp <-> MandibulaBajaIzq
    {8, 71}, // BarbillaCusp <-> LabioInferiorIzq
    {71, 73}, // LabioInferiorIzq <-> MandibulaBajaIzq
    {71, 72}, // LabioInferiorIzq <-> MandibulaAltaIzq2
    {72, 70}, // MandibulaAltaIzq2 <-> ComisuraBocaIzq
    {69, 70}, // MejillaIzq <-> ComisuraBocaIzq
    {69, 68}, // MejillaIzq <-> MandibulaAltaIzq
    {69, 72}, // MejillaIzq <-> MandibulaAltaIzq2
    {62, 64}, // PomuloIzq <-> PomuloFinIzq
    {62, 66}, // PomuloIzq <-> ParteSuperiorBocaIzq
    {66, 69}, // ParteSuperiorBocaIzq <-> MejillaIzq
    {69, 64}, // MejillaIzq <-> PomuloFinIzq
    {62, 69}, // PomuloIzq <-> MejillaIzq
    {67, 66}, // LabioSuperiorIzq <-> ParteSuperiorBocaIzq
    {66, 70}, // ParteSuperiorBocaIzq <-> ComisuraBocaIzq
    {66, 65}, // ParteSuperiorBocaIzq <-> FosaNasalIzq
    {65, 5}, // FosaNasalIzq <-> NarizFondo
    {5, 66}, // NarizFondo <-> ParteSuperiorBocaIzq
    {65, 4}, // FosaNasalIzq <-> Nariz
    {65, 56}, // FosaNasalIzq <-> OJoInicioFondoIzq
    {44, 42}, // FrenteIzq <-> CabezaCuspIzq
    {42, 1}, // CabezaCuspIzq <-> FrenteCusp
    {44, 0}, // FrenteIzq <-> CabezaCusp
    {0, 42}, // CabezaCusp <-> CabezaCuspIzq
    {42, 43}, // CabezaCuspIzq <-> Cabeza Izq
    {43, 46}, // Cabeza Izq <-> SienIzq
    {46, 45}, // SienIzq <-> LineaCabelloIzqe
    {45, 44}, // LineaCabelloIzqe <-> FrenteIzq
    {2, 44}, // Frente <-> FrenteIzq
    {45, 2}, // LineaCabelloIzqe <-> Frente
    {47, 44}, // CejaCuspIzq <-> FrenteIzq
    {50, 45}, // CejaColaIzq <-> LineaCabelloIzqe
    {59, 46}, // OrejaInicioCuspIzq <-> SienIzq
    {50, 46}, // CejaColaIzq <-> SienIzq
    {59, 50}, // OrejaInicioCuspIzq <-> CejaColaIzq
    {63, 60}, // OrejaLobuloIzq <-> OrejBajaFinIzq
    {63, 61}, // OrejaLobuloIzq <-> OrejaBajaInicioIzq2
    {61, 64}, // OrejaBajaInicioIzq2 <-> PomuloFinIzq
    {61, 58}, // OrejaBajaInicioIzq2 <-> OrejaFinCuspIzq
    {59, 60}, // OrejaInicioCuspIzq <-> OrejBajaFinIzq
    {61, 60}, // OrejaBajaInicioIzq2 <-> OrejBajaFinIzq
    {61, 59}, // OrejaBajaInicioIzq2 <-> OrejaInicioCuspIzq
    {62, 61}, // PomuloIzq <-> OrejaBajaInicioIzq2
    {59, 62}, // OrejaInicioCuspIzq <-> PomuloIzq
    {56, 66}, // OJoInicioFondoIzq <-> ParteSuperiorBocaIzq
    {56, 62}, // OJoInicioFondoIzq <-> PomuloIzq
    {57, 62}, // OjoColaFondoIzq <-> PomuloIzq
    {54, 57}, // OjoCola_Izq <-> OjoColaFondoIzq
    {57, 56}, // OjoColaFondoIzq <-> OJoInicioFondoIzq
    {54, 59}, // OjoCola_Izq <-> OrejaInicioCuspIzq
    {62, 54}, // PomuloIzq <-> OjoCola_Izq
    {56, 4}, // OJoInicioFondoIzq <-> Nariz
    {56, 55}, // OJoInicioFondoIzq <-> OJoInicioIzq
    {55, 4}, // OJoInicioIzq <-> Nariz
    {55, 3}, // OJoInicioIzq <-> Tabique
    {3, 49}, // Tabique <-> CejaInicioIzq
    {49, 55}, // CejaInicioIzq <-> OJoInicioIzq
    {49, 52}, // CejaInicioIzq <-> OjoCuspInicioIzq
    {52, 55}, // OjoCuspInicioIzq <-> OJoInicioIzq
    {52, 53}, // OjoCuspInicioIzq <-> OjoCuspColaIzq
    {53, 54}, // OjoCuspColaIzq <-> OjoCola_Izq
    {2, 49}, // Frente <-> CejaInicioIzq
    {2, 47}, // Frente <-> CejaCuspIzq
    {49, 47}, // CejaInicioIzq <-> CejaCuspIzq
    {50, 47}, // CejaColaIzq <-> CejaCuspIzq
    {48, 50}, // CejaFondoIzq <-> CejaColaIzq
    {48, 49}, // CejaFondoIzq <-> CejaInicioIzq
    {53, 49}, // OjoCuspColaIzq <-> CejaInicioIzq
    {54, 50}, // OjoCola_Izq <-> CejaColaIzq
    {50, 53}, // CejaColaIzq <-> OjoCuspColaIzq
    {53, 48}, // OjoCuspColaIzq <-> CejaFondoIzq
    {44, 43}, // FrenteIzq <-> Cabeza Izq
    {67, 5}, // LabioSuperiorIzq <-> NarizFondo
    {44, 1}, // FrenteIzq <-> FrenteCusp
    {45, 43}, // LineaCabelloIzqe <-> Cabeza Izq
    {13, 11}, // LineaCabelloDere <-> Cabeza Der
    {52, 56}, // OjoCuspInicioIzq <-> OJoInicioFondoIzq
    {57, 53}, // OjoColaFondoIzq <-> OjoCuspColaIzq
    {53, 56}, // OjoCuspColaIzq <-> OJoInicioFondoIzq
    {24, 20}, // OJoInicioFondoDer <-> OjoCuspInicioDer
    {20, 25}, // OjoCuspInicioDer <-> OjoColaFondoDer
    {21, 25}, // OjoCuspColaDer <-> OjoColaFondoDer
    {6, 39}, // Boca <-> LabioInferiorDer
    {7, 6}, // BocaFondo <-> Boca
    {6, 71}, // Boca <-> LabioInferiorIzq
    {47, 48}, // CejaCuspIzq <-> CejaFondoIzq
    {16, 15} // CejaFondoDer <-> CejaCuspDer
};
int aristas_tot = sizeof(aristas)/sizeof(aristas[0]);
//Triangulos para las texturas iniciando con la piel
int triangulos[][3] = {
    { 0,  1, 10},
    { 0,  1, 12},
    { 0,  1, 42},
    { 0,  1, 44},
    { 0, 10, 12},
    { 0, 42, 44},
    { 1,  2, 12},
    { 1,  2, 44},
    { 1, 10, 12},
    { 1, 42, 44},
    { 2,  3, 17},
    { 2,  3, 49},
    { 2, 12, 13},
    { 2, 12, 15},
    { 2, 13, 15},
    { 2, 15, 17},
    { 2, 44, 45},
    { 2, 44, 47},
    { 2, 45, 47},
    { 2, 47, 49},
    { 3,  4, 23},
    { 3,  4, 55},
    { 3, 17, 23},
    { 3, 49, 55},
    { 4,  5, 33},
    { 4,  5, 65},
    { 4, 23, 24},
    { 4, 24, 33},
    { 4, 55, 56},
    { 4, 56, 65},
    { 5,  6, 35},
    { 5,  6, 67},
    { 5, 33, 34},
    { 5, 34, 35},
    { 5, 65, 66},
    { 5, 66, 67},
    { 7,  8, 39},
    { 7,  8, 71},
    { 8,  9, 41},
    { 8,  9, 73},
    { 8, 39, 41},
    { 8, 71, 73},
    {10, 11, 12},
    {11, 12, 13},
    {11, 13, 14},
    {12, 13, 15},
    {13, 14, 18},
    {13, 15, 18},
    {14, 18, 27},
    {15, 16, 17},
    {15, 16, 18},
    {16, 17, 21},
    {16, 18, 21},
    {17, 20, 21},
    {17, 20, 23},
    {18, 21, 22},
    {18, 22, 27},
    {19, 26, 27},
    {22, 25, 30},
    {22, 27, 30},
    {24, 25, 30},
    {24, 30, 34},
    {24, 33, 34},
    {26, 27, 28},
    {26, 27, 29},
    {26, 28, 29},
    {27, 28, 29},
    {27, 29, 30},
    {28, 29, 31},
    {29, 30, 32},
    {30, 32, 37},
    {30, 34, 37},
    {32, 36, 37},
    {34, 35, 38},
    {34, 37, 38},
    {36, 37, 40},
    {37, 38, 40},
    {38, 39, 40},
    {39, 40, 41},
    {42, 43, 44},
    {43, 44, 45},
    {43, 45, 46},
    {44, 45, 47},
    {45, 46, 50},
    {45, 47, 50},
    {46, 50, 59},
    {47, 48, 49},
    {47, 48, 50},
    {48, 49, 53},
    {48, 50, 53},
    {49, 52, 53},
    {49, 52, 55},
    {50, 53, 54},
    {50, 54, 59},
    {51, 58, 59},
    {54, 57, 62},
    {54, 59, 62},
    {56, 57, 62},
    {56, 62, 66},
    {56, 65, 66},
    {58, 59, 60},
    {58, 59, 61},
    {58, 60, 61},
    {59, 60, 61},
    {59, 61, 62},
    {60, 61, 63},
    {61, 62, 64},
    {62, 64, 69},
    {62, 66, 69},
    {64, 68, 69},
    {66, 67, 70},
    {66, 69, 70},
    {68, 69, 72},
    {69, 70, 72},
    {70, 71, 72},
    {71, 72, 73},

};
const int triangulos_tot = sizeof(triangulos)/sizeof(triangulos[0]);

int triangulos_boca[][3] = {
    {7, 6, 39},
    {7, 6, 71},
    {6, 39, 38},
    {6, 70, 71},
    {6, 39, 38},
    { 6 , 35, 38},
    { 6, 67, 70}
};
const int triangulos_boca_tot = sizeof(triangulos_boca)/sizeof(triangulos_boca[0]);

int triangulos_cejas[][3] = {
    //Cejas derecha 
    {15, 16, 18},  
    {15, 16,  17}, 
    //Cejas izquierda
    {47, 48, 49},
    {47, 48, 50}
};
const int triangulos_cejas_tot = sizeof(triangulos_cejas)/sizeof(triangulos_cejas[0]);

int triangulos_ojos[][3] = {
    //OJO DERECHA
    //Cerca de ceja 
    //  OjoColaDer, OjoCuspColaDer, OjoColaFondoDer   
    {22, 21, 25},

    //Cerca de lacrimal
    //OjoInicioFondoDer,OjoCuspInicioDer, OjoInicioDer
    {24, 20, 23},

    //OJO IZQUIERDA  
    //Usamos los mismpos puntos pero para la izq
    //Cerca de ceja 
    //  OjoColaIzq, OjoCuspColaIzq, OjoColaFondoIzq  
    {54, 53, 57},
    
    //Cerca de lacrimal
    //OjoInicioFondoIzq,OjoCuspInicioIzq, OjoInicioIzq
    {56, 52, 55},


};
    const int triangulos_ojos_tot = sizeof(triangulos_ojos)/sizeof(triangulos_ojos[0]);


int triangulos_iris[][3] = {
    //IRIS
    //Izquierda
    //Cerca de lacrimal iris
    //OjoCuspInicioIzq, OjoCuspColaIzq, OjoColaFondoIzq
    {52, 53, 57},

    //Cerca de ceja iris
    ///OjoColaFondoIzq, OjoCuspInicioIzq, OjoInicioFondoIzq
    {57, 52, 56},

    //Derecha
    //Cerca de ceja iris
    ///OjoColaFondoDer, OjoCuspInicioDer, OjoCuspColaDer
    {25, 20, 21},

    //Cerca de lacrimal iris
    //OjoCuspInicioDer, OjoCuspColaDer, OjaColaFondoDer
    {20, 24, 25},
};
    const int triangulos_iris_tot = sizeof(triangulos_iris)/sizeof(triangulos_iris[0]);


//Arregla que guarda puntos a mover durante las expresiones
//Cada fila representa las posibles posiciones que puede tomar un punto para cada expresion
//Esta compuesto por pares de coordenadas para los puntos durante las expresiones
Expresiones expresiones[24] = {
    //Boca
    {6, 0.00f, -0.23f, 0.00f, -0.23f, 0.00f, -0.23f, 0.00f, -0.22f}, //Boca
    {7, 0.00f, -0.28f, 0.00f, -0.28f, 0.00f, -0.28f, 0.00f, -0.26f}, //BocaFondo
    //Comisuras
    {38, 0.17f, -0.22f, 0.17f, -0.19f, 0.17f, -0.25f, 0.15f, -0.25f}, //ComisuraBocaDer
    {70, -0.17f, -0.22f, -0.17f, -0.19f, -0.17f, -0.25f, -0.15f, -0.25f}, //ComisuraBocaIzq
    //Cejas derecha
    {15, 0.25f, 0.18f, 0.25f, 0.20f, 0.25f, 0.18f, 0.25f, 0.15f}, //CejaCuspDer
    {16, 0.24f, 0.15f, 0.24f, 0.17f, 0.24f, 0.15f, 0.24f, 0.12f}, //CejaFondoDer
    {17, 0.10f, 0.15f, 0.10f, 0.18f, 0.10f, 0.19f, 0.10f, 0.11f}, //CejaInicioDer
    {18, 0.30f, 0.14f, 0.30f, 0.15f, 0.30f, 0.12f, 0.30f, 0.18f}, //CejaColaDer
    //Cejas izquierda
    {47, -0.25f, 0.18f, -0.25f, 0.20f, -0.25f, 0.18f, -0.25f, 0.15f}, //CejaCuspIzq
    {48, -0.24f, 0.15f, -0.24f, 0.17f, -0.24f, 0.15f, -0.24f, 0.12f}, //CejaFondoIzq
    {49, -0.10f, 0.15f, -0.10f, 0.18f, -0.10f, 0.19f, -0.10f, 0.11f}, //CejaInicioIzq
    {50, -0.30f, 0.14f, -0.30f, 0.15f, -0.30f, 0.12f, -0.30f, 0.18f}, //CejaColaIzq
    //Ojos derecha
    {20, 0.14f, 0.13f, 0.14f, 0.13f, 0.14f, 0.12f, 0.14f, 0.10f}, //OjoCuspInicioDer
    {21, 0.22f, 0.12f, 0.22f, 0.12f, 0.22f, 0.11f, 0.22f, 0.10f}, //OjoCuspColaDer
    {22, 0.25f, 0.10f, 0.25f, 0.10f, 0.25f, 0.10f, 0.25f, 0.10f}, //OjoColaDer
    {23, 0.07f, 0.09f, 0.07f, 0.09f, 0.07f, 0.09f, 0.07f, 0.09f}, //OJoInicioDer
    {24, 0.14f, 0.08f, 0.14f, 0.08f, 0.14f, 0.08f, 0.14f, 0.08f}, //OJoInicioFondoDer
    {25, 0.20f, 0.08f, 0.20f, 0.08f, 0.20f, 0.08f, 0.20f, 0.08f}, //OjoColaFondoDer
    //Ojos izquierda
    {52, -0.14f, 0.13f, -0.14f, 0.13f, -0.14f, 0.12f, -0.14f, 0.10f}, //OjoCuspInicioIzq
    {53, -0.22f, 0.12f, -0.22f, 0.12f, -0.22f, 0.11f, -0.22f, 0.10f}, //OjoCuspColaIzq
    {54, -0.25f, 0.10f, -0.25f, 0.10f, -0.25f, 0.10f, -0.25f, 0.10f}, //OjoColaIzq
    {55, -0.07f, 0.09f, -0.07f, 0.09f, -0.07f, 0.09f, -0.07f, 0.09f}, //OJoInicioIzq
    {56, -0.14f, 0.08f, -0.14f, 0.08f, -0.14f, 0.08f, -0.14f, 0.08f}, //OJoInicioFondoIzq
    {57, -0.20f, 0.08f, -0.20f, 0.08f, -0.20f, 0.08f, -0.20f, 0.08f} //OjoColaFondoIzq
};

//PROTOTIPOS DE FUNCION
void display(void);
void asignar_z(void);
void normal_triangulo(int a, int b, int c);

void cargar_textura(void);
void cargar_textura_boca(void);
void cargar_textura_cejas(void);
void cargar_textura_ojos(void);
void cargar_textura_iris(void);
void calcular_textura(void);

void camara_init(void);
void set_camara(void);
void reshape(int width, int height);

void keyboard01(unsigned char key, int x, int y);
void keyboard02(int key, int x, int y);

//FUNCIONES
int main(int argc, char **argv){
    printf("Listado de vertices\n");
    for(int i = 0; i < TOTAL_PUNTOS; i++){
        printf(
            "Vertice %d: Nombre: %s x: %f y: %f\n", 
            vertices[i].id, 
            vertices[i].nombre, 
            vertices[i].x, 
            vertices[i].y);
    }

    asignar_z();
    calcular_textura();

    glutInit(&argc, argv);
    //EL double es para que use doubleBuffer
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(600, 600);
    glutInitWindowPosition(100,100);
    glutCreateWindow("GC_Rostro Fase 2 con textura");
    glClearColor(255.0f,255.0f,255.0f,0.0f); //Color de fondo
    camara_init();
    cargar_textura(); 
    cargar_textura_boca();
    cargar_textura_cejas(); 
    cargar_textura_ojos();
    cargar_textura_iris();
    //Alpha es opacidad
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    //Se requieren de ambas para poder considerar el te clado completo
    glutKeyboardFunc(keyboard01);
    glutSpecialFunc(keyboard02);
    glutMainLoop(); //Mantiene Activa la pantalla
    return 0;
}

//Uso la funcion de la parabola para hacer que el rostro se curvee hacia adentro entre mas se aleje del centro en X
void asignar_z(void)
{
    for(int i = 0; i < TOTAL_PUNTOS; i++)
    {
        vertices[i].z = 0.1f - vertices[i].x * vertices[i].x;
    }
    vertices[3].z += 0.05f;
    vertices[4].z += 0.08f;
    vertices[5].z += 0.08f;
}


/*Calcula la normal del triangulo formado por los vertices a, b y c
La normal indica la direccion hacia la que apunta la cara del triangulo
y se usa para iluminar correctamente la superficie del rostro.*/
void normal_triangulo(int a, int b, int c)
{
    //Vector que va desde el punto a hacia el punto b
    float ux = vertices[b].x - vertices[a].x;
    float uy = vertices[b].y - vertices[a].y;
    float uz = vertices[b].z - vertices[a].z;

    //Vector que va desde el punto a hacia el punto c
    float vx = vertices[c].x - vertices[a].x;
    float vy = vertices[c].y - vertices[a].y;
    float vz = vertices[c].z - vertices[a].z;

    //Producto cruz u x v. Cada componente se calcula con el determinante
    //2x2 de las otras dos coordenadas, siguiendo el desarrollo por la
    //primera fila de | i  j  k |:
    //                    | ux uy uz|
    //                    | vx vy vz|
    // nx = uy*vz - uz*vy
    // ny = uz*vx - ux*vz (el signo negativo del desarrollo se aplica)
    // nz = ux*vy - uy*vx
    float nx = uy * vz - uz * vy;
    float ny = uz * vx - ux * vz;
    float nz = ux * vy - uy * vx;

    //Longitud del vector normal
    float largo = sqrtf(powf(nx, 2.0f) + powf(ny, 2.0f) + powf(nz, 2.0f));
    if(largo == 0.0f)
    {
        //Si la superficie es degenerada, no hay normal valida
        return;
    }

    //Normalizamos la normal para que tenga longitud 1
    nx /= largo;
    ny /= largo;
    nz /= largo;

    //Ajusta la orientacion para que la cara mire hacia la camara
    //Esto evita que algunas caras queden invertidas y se vean negras
    if(nz < 0.0f)
    {
        nx = -nx;
        ny = -ny;
        nz = -nz;
    }

    //Aplica la normal calculada al OpenGL
    glNormal3f(nx, ny, nz);
}

//CARGAR TEXTURAS 
void cargar_textura(void)
{
    //cuadricula, matriz de bytes donde cada elemento guarda 3 colores
    GLubyte imagen[TEX_HEIGHT][TEX_WIDTH][3]; 
    for(int i = 0; i < TEX_HEIGHT; i++){
        for(int j = 0; j < TEX_WIDTH; j++){
            imagen[i][j][0] = 0; //RED 
            imagen[i][j][1] = 194; //GREEN
            imagen[i][j][2] = 125; //BLUE
            }
        }
    
    glGenTextures(1, &textura_id);
    glBindTexture(GL_TEXTURE_2D, textura_id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEX_WIDTH, TEX_HEIGHT, 0,
                 GL_RGB, GL_UNSIGNED_BYTE, imagen);
}

void cargar_textura_boca(void)
{
    GLubyte imagen[TEX_HEIGHT][TEX_WIDTH][3];

    for(int i = 0; i < TEX_HEIGHT; i++){
        for(int j = 0; j < TEX_WIDTH; j++){
                imagen[i][j][0] = 227;
                imagen[i][j][1] = 93;
                imagen[i][j][2] = 106;

            }
        }
    

    glGenTextures(1, &textura_boca_id);
    glBindTexture(GL_TEXTURE_2D, textura_boca_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEX_WIDTH, TEX_HEIGHT, 0,
                 GL_RGB, GL_UNSIGNED_BYTE, imagen);
}

void cargar_textura_cejas(void)
{
    GLubyte imagen[TEX_HEIGHT][TEX_WIDTH][3];

    for(int i = 0; i < TEX_HEIGHT; i++){
        for(int j = 0; j < TEX_WIDTH; j++){
            imagen[i][j][0] = 55;
            imagen[i][j][1] = 33;
            imagen[i][j][2] = 16;
        }
    }

    glGenTextures(1, &textura_cejas_id);
    glBindTexture(GL_TEXTURE_2D, textura_cejas_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEX_WIDTH, TEX_HEIGHT, 0,
                 GL_RGB, GL_UNSIGNED_BYTE, imagen);
}

void cargar_textura_ojos(void)
{
    GLubyte imagen[TEX_HEIGHT][TEX_WIDTH][3];

    for(int i = 0; i < TEX_HEIGHT; i++){
        for(int j = 0; j < TEX_WIDTH; j++){
                imagen[i][j][0] = 255;
                imagen[i][j][1] = 255;
                imagen[i][j][2] = 255;
        }
    }

    glGenTextures(1, &textura_ojos_id);
    glBindTexture(GL_TEXTURE_2D, textura_ojos_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEX_WIDTH, TEX_HEIGHT, 0,
                 GL_RGB, GL_UNSIGNED_BYTE, imagen);
}

void cargar_textura_iris(void)
{
    GLubyte imagen[TEX_HEIGHT][TEX_WIDTH][3];

    for(int i = 0; i < TEX_HEIGHT; i++){
        for(int j = 0; j < TEX_WIDTH; j++){
            imagen[i][j][0] = 55;
            imagen[i][j][1] = 33;
            imagen[i][j][2] = 16;
        }
    }

    glGenTextures(1, &textura_iris_id);
    glBindTexture(GL_TEXTURE_2D, textura_iris_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEX_WIDTH, TEX_HEIGHT, 0,
                 GL_RGB, GL_UNSIGNED_BYTE, imagen);
}

//CALCULAR TEXTURA
void calcular_textura(void)
{
    for(int i = 0; i < TOTAL_PUNTOS; i++)
    {
        vertices[i].h = vertices[i].x + 0.5f;
        vertices[i].v = vertices[i].y + 0.5f;
    }
}

//DISPLAY
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    //CAMARA E ILUMINACION
    set_camara();

    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, light_direction);

    GLfloat mat_diffuse[] = {light_intensity, light_intensity, light_intensity, 1.0f};              
    GLfloat luz_especular[] = {light_intensity, light_intensity, light_intensity, 1.0f};
    glLightfv(GL_LIGHT0, GL_DIFFUSE, mat_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, luz_especular);

    //ACTUALIZAR POSICION 
    //INICIO PUSH MATRIX
    glPushMatrix();
    glTranslatef(pos_x, pos_y, 0.0f);
    glRotatef(rot_x, 1.0f, 0.0f, 0.0f);
    glRotatef(rot_y, 0.0f, 1.0f, 0.0f);
    glScalef(escala, escala, escala);

    //TEXTURAS
    glEnable(GL_TEXTURE_2D); 

    //ROSTRO
    glBindTexture(GL_TEXTURE_2D, textura_id);
    glBegin(GL_TRIANGLES);

    for(int i = 0; i < triangulos_tot; i++)
    {
        int v0 = triangulos[i][0];
        int v1 = triangulos[i][1];
        int v2 = triangulos[i][2];

        normal_triangulo(v0, v1, v2);
        glTexCoord2f(vertices[v0].h, vertices[v0].v);
        glVertex3f(vertices[v0].x, vertices[v0].y, vertices[v0].z);
        
        glTexCoord2f(vertices[v1].h, vertices[v1].v);
        glVertex3f(vertices[v1].x, vertices[v1].y, vertices[v1].z);

        glTexCoord2f(vertices[v2].h, vertices[v2].v);
        glVertex3f(vertices[v2].x, vertices[v2].y, vertices[v2].z);
    }
    glEnd();

    //BOCA
    glBindTexture(GL_TEXTURE_2D, textura_boca_id);
    glBegin(GL_TRIANGLES);

    for(int i = 0; i < triangulos_boca_tot; i++)
    {
        int v0 = triangulos_boca[i][0];
        int v1 = triangulos_boca[i][1];
        int v2 = triangulos_boca[i][2];

        normal_triangulo(v0, v1, v2);

        glTexCoord2f(vertices[v0].h, vertices[v0].v);
        glVertex3f(vertices[v0].x, vertices[v0].y, vertices[v0].z);

        glTexCoord2f(vertices[v1].h, vertices[v1].v);
        glVertex3f(vertices[v1].x, vertices[v1].y, vertices[v1].z);

        glTexCoord2f(vertices[v2].h, vertices[v2].v);
        glVertex3f(vertices[v2].x, vertices[v2].y, vertices[v2].z);

    }
    glEnd();

    //CEJAS
    glBindTexture(GL_TEXTURE_2D, textura_cejas_id);
    glBegin(GL_TRIANGLES);

    for(int i = 0; i < triangulos_cejas_tot; i++)
    {
        int v0 = triangulos_cejas[i][0];
        int v1 = triangulos_cejas[i][1];
        int v2 = triangulos_cejas[i][2];

        normal_triangulo(v0, v1, v2);
        glTexCoord2f(vertices[v0].h, vertices[v0].v);
        glVertex3f(vertices[v0].x, vertices[v0].y, vertices[v0].z);

        glTexCoord2f(vertices[v1].h, vertices[v1].v);
        glVertex3f(vertices[v1].x, vertices[v1].y, vertices[v1].z);

        glTexCoord2f(vertices[v2].h, vertices[v2].v);
        glVertex3f(vertices[v2].x, vertices[v2].y, vertices[v2].z);
    }
    glEnd();

    //OJOS
    glBindTexture(GL_TEXTURE_2D, textura_ojos_id);
    glBegin(GL_TRIANGLES);

    for(int i = 0; i < triangulos_ojos_tot; i++)
    {
        int v0 = triangulos_ojos[i][0];
        int v1 = triangulos_ojos[i][1];
        int v2 = triangulos_ojos[i][2];

        normal_triangulo(v0, v1, v2);
        glTexCoord2f(vertices[v0].h, vertices[v0].v);
        glVertex3f(vertices[v0].x, vertices[v0].y, vertices[v0].z);

        glTexCoord2f(vertices[v1].h, vertices[v1].v);
        glVertex3f(vertices[v1].x, vertices[v1].y, vertices[v1].z);

        glTexCoord2f(vertices[v2].h, vertices[v2].v);
        glVertex3f(vertices[v2].x, vertices[v2].y, vertices[v2].z);
    }
    glEnd();

    //IRIS
    glBindTexture(GL_TEXTURE_2D, textura_iris_id);
    glBegin(GL_TRIANGLES);

    for(int i = 0; i < triangulos_iris_tot; i++)
    {
        int v0 = triangulos_iris[i][0];
        int v1 = triangulos_iris[i][1];
        int v2 = triangulos_iris[i][2];

        normal_triangulo(v0, v1, v2);
        glTexCoord2f(vertices[v0].h, vertices[v0].v);
        glVertex3f(vertices[v0].x, vertices[v0].y, vertices[v0].z);

        glTexCoord2f(vertices[v1].h, vertices[v1].v);
        glVertex3f(vertices[v1].x, vertices[v1].y, vertices[v1].z);

        glTexCoord2f(vertices[v2].h, vertices[v2].v);
        glVertex3f(vertices[v2].x, vertices[v2].y, vertices[v2].z);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D);

   
    glDisable(GL_LIGHTING); 
    //LINEAS
    //Empezamos con las lineas porque queremos que se vean al fondo y los puntos encima
    //Dibujado de lineas(aristas)
   
    glLineWidth(0.5f);
    glColor3f(0.0f, 0.0f, 0.0f); //color de lineas
    glBegin(GL_LINES);
    //Recorremos la lista de aristas
    for(int i = 0; i < aristas_tot; i++)
    {
        /*El punto(vertice) de origen es el que esta en la primera columna mientras que 
        el de destino esta en la segunda columna de la matriz "aristas"*/
        
        int origen = aristas[i][0];
        int destino = aristas[i][1];

        /*Indicamos los vertices de origen y destino para dibujar todas las aristas*/
        glVertex3f(vertices[origen].x, vertices[origen].y, vertices[origen].z);
        glVertex3f(vertices[destino].x, vertices[destino].y, vertices[destino].z);
    }
    
    glEnd();
    glEnable(GL_LIGHTING);
    //PUNTOS
    // //Dibujado de puntos(vertices)
    // glPointSize(5.0f);
    // glColor3f(1.0f,0.0f,0.0f);
    // glBegin(GL_POINTS);
    // //Recorremos la lista de puntos
    // for(int i = 0; i < TOTAL_PUNTOS; i++){
    //         glVertex2f(vertices[i].x, vertices[i].y);
    //     }
    // glEnd(); 
    glPopMatrix();
    glutSwapBuffers(); //Ayuda a prevenir flickering
}

//RESHAPE
void reshape(int width, int height)
{
    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = (float)width / (float)height;
    glFrustum(-0.5*aspect, 0.5*aspect, -0.5, 0.5, 1.5, 20.0);

    glMatrixMode(GL_MODELVIEW);
}

//CAMARA
void camara_init()
{
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);

    GLfloat especular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat mat_especular[] = {0.4f, 0.4f, 0.4f, 1.0f};

    glLightfv(GL_LIGHT0, GL_AMBIENT, mat_ambient);
    glLightfv(GL_LIGHT0, GL_SPECULAR, especular);
    glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 35.0f);   
    glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, 2.0f);  

    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_especular);
    glMateriali(GL_FRONT, GL_SHININESS, 40);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
}

void set_camara()
{
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(  0.0f, 0.0f, 2.0f,   
    0.0f, 0.0f, 0.0f,   
    0.0f, 1.0f, 0.0f);
}

//TECLADO
/*Sirve para poder cerrar el programa usando la funcion keyboard*/
void keyboard01(unsigned char key, int x, int y){
    switch(key){
        case 27: //escape
        case 'q':
        case 'Q':
            exit(0);
            break;

        case 'a':
        case 'A':  
            light_position[0] += 0.2f; 
            break; 
        case 'd': 
        case 'D':
            light_position[0] -= 0.2f; 
            break; 
        case 'w':
        case 'W': 
            light_position[1] += 0.2f; 
            break; 
        case 's':
        case 'S': 
            light_position[1] -= 0.2f; 
            break; 
        case '+': //Aumentar intensidad
            light_intensity += 0.15f;
            if(light_intensity > 20.0f)
            {
                light_intensity = 20.0f;
            }
            break;
        case '-': //Disminuir intensidad
            light_intensity -= 0.15f;
            if(light_intensity < 0.0f)
            {
                light_intensity = 0.0f;
            }
            break;
        case 'i':
        case 'I': 
            rot_x -= 5.0f; break;
        case 'k':
        case 'K':
            rot_x += 5.0f; break;
        case 'j':
        case 'J':
            rot_y -= 5.0f; break;
        case 'l':
        case 'L':
            rot_y += 5.0f; break;
        case 't':
        case 'T':
            pos_y += 0.05f; break;
        case 'g':
        case 'G':
            pos_y -= 0.05f; break;
        case 'f':
        case 'F':
            pos_x -= 0.05f; break;
        case 'h':
        case 'H':
            pos_x += 0.05f; break;
        case 'z':
        case 'Z':
            escala += 0.1f; break;
        case 'x':
        case 'X':
            escala -= 0.1f;
            if(escala < 0.1f)
            {
                escala = 0.1f;
            }
            break;
        case 'r':
        case 'R':
            rot_x = 0.0f;
            rot_y = 0.0f;
            pos_x = 0.0f;
            pos_y = 0.0f;
            escala = 1.0f;
            light_position[0] = 0.0f;
            light_position[1] = 0.0f;
            light_position[2] = 3.0f;
            light_position[3] = 1.0f;
            light_direction[0] = 0.0f;
            light_direction[1] = 0.0f;
            light_direction[2] = -1.0f;
            light_intensity = 1.5f;
            break;

            case 'm':
            case 'M':
                modo_alambrico = !modo_alambrico;
                if(modo_alambrico)
                {
                    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                }
                else
                {
                    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                }
                break;
        }
    glutPostRedisplay();

}

/*En caso de presionar las diferentes teclas vuelve a dibujar el rostro con sus puntos de expresion cambiados 
de acuerdo a la tecla presionada, usa una matriz de expresiones para saber cuales y con que valores mover los puntos
flechas: arriba = feliz, abajo = triste, izquierda = enojado, derecha = serio*/
void keyboard02(int key, int x, int y){
    switch(key){
    //Feliz; Movemos las cejas y las comisuras hacia arriba
    case GLUT_KEY_UP:
    for (int i  = 0;i < TOTAL_PUNTOS_EXPRESION; i++){
        vertices[expresiones[i].id].x = expresiones[i].xfeliz;
        vertices[expresiones[i].id].y = expresiones[i].yfeliz;
        }
    break;
    
    //Triste:  las comisuras bajan, el inicio de cada ceja sube y su cola baja
    case GLUT_KEY_DOWN:
    for (int i  = 0;i < TOTAL_PUNTOS_EXPRESION; i++){
        vertices[expresiones[i].id].x = expresiones[i].xtriste;
        vertices[expresiones[i].id].y = expresiones[i].ytriste;
        }
    break;
   /*enojado: el inicio de cada ceja baja hacia el centro y su cola sube; las comisuras bajan y se juntan 
    la boca y el labio se suben un poco y los ojos se entrecierran*/
    case GLUT_KEY_LEFT:
    for (int i  = 0;i < TOTAL_PUNTOS_EXPRESION; i++){
        vertices[expresiones[i].id].x = expresiones[i].xenojado;
        vertices[expresiones[i].id].y = expresiones[i].yenojado;
        }
    break;
    
    //SERIO
    case GLUT_KEY_RIGHT:
    for (int i  = 0;i < TOTAL_PUNTOS_EXPRESION; i++){
        vertices[expresiones[i].id].x = expresiones[i].xserio;
        vertices[expresiones[i].id].y = expresiones[i].yserio;
        }
    break;
    }
    glutPostRedisplay();
}


