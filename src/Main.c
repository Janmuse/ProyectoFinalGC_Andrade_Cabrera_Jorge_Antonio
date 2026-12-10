#include "raylib.h"
#include <stdlib.h>
#include <math.h>

typedef struct { 
    int id; 
    char nombre[25]; 
    float x, y, z; 
}Vertice;

Vertice vertices[] = {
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

int aristas[][2] = {
/*Una matriz que indica que punto(vertice) conecta con cual, contiene los ids tanto del punto de origen como destino
Cada fila representa una arista
Por ejemplo 7 , 39 representa las conexiones entre los puntos con esas Ids
Basta con escribir cada conexion una vez porque para la linea solo ocupamos dos puntos
Las aristas se basan en las posiciones logicas de los puntos por lo que podemos mover los puntos
sin perder la topologia*/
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

typedef enum {
    PIEL = 0,
    BOCA,
    CEJAS,
    OJOS,
    IRIS
} MaterialRostro;

Color paleta_rostro[] = {
    { 0, 194, 125, 255 },   // PIEL
    { 227, 93, 106, 255 },  // BOCA
    { 55, 33, 16, 255 },    // CEJAS
    { 255, 255, 255, 255 }, // OJOS
    { 55, 33, 16, 255 }     // IRIS
};

typedef struct {
    int v0, v1, v2;
    MaterialRostro mat;
}Triangulo;

Triangulo malla_rostro[] = {
//Triangulos para las texturas iniciando con la piel
    // v0, v1, v2, material
    //PIEL
    { 0,  1, 10, PIEL},
    { 0,  1, 12, PIEL},
    { 0,  1, 42, PIEL},
    { 0,  1, 44, PIEL},
    { 0, 10, 12, PIEL},
    { 0, 42, 44, PIEL},
    { 1,  2, 12, PIEL},
    { 1,  2, 44, PIEL},
    { 1, 10, 12, PIEL},
    { 1, 42, 44, PIEL},
    { 2,  3, 17, PIEL},
    { 2,  3, 49, PIEL},
    { 2, 12, 13, PIEL},
    { 2, 12, 15, PIEL},
    { 2, 13, 15, PIEL},
    { 2, 15, 17, PIEL},
    { 2, 44, 45, PIEL},
    { 2, 44, 47, PIEL},
    { 2, 45, 47, PIEL},
    { 2, 47, 49, PIEL},
    { 3,  4, 23, PIEL},
    { 3,  4, 55, PIEL},
    { 3, 17, 23, PIEL},
    { 3, 49, 55, PIEL},
    { 4,  5, 33, PIEL},
    { 4,  5, 65, PIEL},
    { 4, 23, 24, PIEL},
    { 4, 24, 33, PIEL},
    { 4, 55, 56, PIEL},
    { 4, 56, 65, PIEL},
    { 5,  6, 35, PIEL},
    { 5,  6, 67, PIEL},
    { 5, 33, 34, PIEL},
    { 5, 34, 35, PIEL},
    { 5, 65, 66, PIEL},
    { 5, 66, 67, PIEL},
    { 7,  8, 39, PIEL},
    { 7,  8, 71, PIEL},
    { 8,  9, 41, PIEL},
    { 8,  9, 73, PIEL},
    { 8, 39, 41, PIEL},
    { 8, 71, 73, PIEL},
    {10, 11, 12, PIEL},
    {11, 12, 13, PIEL},
    {11, 13, 14, PIEL},
    {12, 13, 15, PIEL},
    {13, 14, 18, PIEL},
    {13, 15, 18, PIEL},
    {14, 18, 27, PIEL},
    {15, 16, 17, PIEL},
    {15, 16, 18, PIEL},
    {16, 17, 21, PIEL},
    {16, 18, 21, PIEL},
    {17, 20, 21, PIEL},
    {17, 20, 23, PIEL},
    {18, 21, 22, PIEL},
    {18, 22, 27, PIEL},
    {19, 26, 27, PIEL},
    {22, 25, 30, PIEL},
    {22, 27, 30, PIEL},
    {24, 25, 30, PIEL},
    {24, 30, 34, PIEL},
    {24, 33, 34, PIEL},
    {26, 27, 28, PIEL},
    {26, 27, 29, PIEL},
    {26, 28, 29, PIEL},
    {27, 28, 29, PIEL},
    {27, 29, 30, PIEL},
    {28, 29, 31, PIEL},
    {29, 30, 32, PIEL},
    {30, 32, 37, PIEL},
    {30, 34, 37, PIEL},
    {32, 36, 37, PIEL},
    {34, 35, 38, PIEL},
    {34, 37, 38, PIEL},
    {36, 37, 40, PIEL},
    {37, 38, 40, PIEL},
    {38, 39, 40, PIEL},
    {39, 40, 41, PIEL},
    {42, 43, 44, PIEL},
    {43, 44, 45, PIEL},
    {43, 45, 46, PIEL},
    {44, 45, 47, PIEL},
    {45, 46, 50, PIEL},
    {45, 47, 50, PIEL},
    {46, 50, 59, PIEL},
    {47, 48, 49, PIEL},
    {47, 48, 50, PIEL},
    {48, 49, 53, PIEL},
    {48, 50, 53, PIEL},
    {49, 52, 53, PIEL},
    {49, 52, 55, PIEL},
    {50, 53, 54, PIEL},
    {50, 54, 59, PIEL},
    {51, 58, 59, PIEL},
    {54, 57, 62, PIEL},
    {54, 59, 62, PIEL},
    {56, 57, 62, PIEL},
    {56, 62, 66, PIEL},
    {56, 65, 66, PIEL},
    {58, 59, 60, PIEL},
    {58, 59, 61, PIEL},
    {58, 60, 61, PIEL},
    {59, 60, 61, PIEL},
    {59, 61, 62, PIEL},
    {60, 61, 63, PIEL},
    {61, 62, 64, PIEL},
    {62, 64, 69, PIEL},
    {62, 66, 69, PIEL},
    {64, 68, 69, PIEL},
    {66, 67, 70, PIEL},
    {66, 69, 70, PIEL},
    {68, 69, 72, PIEL},
    {69, 70, 72, PIEL},
    {70, 71, 72, PIEL},
    {71, 72, 73, PIEL},
    //CEJAS
        //Cejas derecha 
    {15, 16, 18, CEJAS},  
    {15, 16,  17, CEJAS}, 
        //Cejas izquierda
    {47, 48, 49, CEJAS},
    {47, 48, 50, CEJAS},
    //BOCA
    {7, 6, 39, BOCA},
    {7, 6, 71, BOCA},
    {6, 39, 38, BOCA},
    {6, 70, 71, BOCA},
    { 6 , 35, 38, BOCA},
    { 6, 67, 70, BOCA},
    //OJOS
        //OJO DERECHA
        //Cerca de ceja
        //  OjoColaDer, OjoCuspColaDer, OjoColaFondoDer   
    {22, 21, 25, OJOS}, 
        //Cerca de lacrimal
        //OjoInicioFondoDer,OjoCuspInicioDer, OjoInicioDer
    {24, 20, 23, OJOS}, 
        //OJO IZQUIERDA  
        //Usamos los mismpos puntos pero para la izq
        //Cerca de ceja 
        //  OjoColaIzq, OjoCuspColaIzq, OjoColaFondoIzq  
    {54, 53, 57, OJOS}, 
        //Cerca de lacrimal
        //OjoInicioFondoIzq,OjoCuspInicioIzq, OjoInicioIzq
    {56, 52, 55, OJOS},
    //IRIS
        //Izquierda
        //Cerca de lacrimal iris
        //OjoCuspInicioIzq, OjoCuspColaIzq, OjoColaFondoIzq
    {52, 53, 57, IRIS}, 
        //Cerca de ceja iris
        ///OjoColaFondoIzq, OjoCuspInicioIzq, OjoInicioFondoIzq
    {57, 52, 56, IRIS},
        //Derecha
        //Cerca de ceja iris
        ///OjoColaFondoDer, OjoCuspInicioDer, OjoCuspColaDer
    {25, 20, 21, IRIS}, 
        //Cerca de lacrimal iris
        //OjoCuspInicioDer, OjoCuspColaDer, OjaColaFondoDer
    {20, 24, 25, IRIS}   
};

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

Expresiones expresiones[24] = {
    //Arregla que guarda puntos a mover durante las expresiones
    //Cada fila representa las posibles posiciones que puede tomar un punto para cada expresion
    //Esta compuesto por pares de coordenadas para los puntos durante las expresiones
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

typedef struct {
    Vector3 pos;
    float vel_x;
    float escala;
    bool cayendo;
    int vida;
} EstadoRostro;

typedef struct {
    Color cielo;
    Color pasto;
    Color pasto_oscuro;
    Color tierra;
    Color tronco;
} PaletaEscenario;

const PaletaEscenario ESCENARIO = {
    .cielo        = { 60, 188, 252, 255 },
    .pasto        = { 128, 208, 16, 255 },
    .pasto_oscuro = { 0, 168, 0, 255 },
    .tierra       = { 200, 76, 12, 255 },
    .tronco       = { 168, 16, 0, 255 }
};

typedef struct {
    int puntos;
    int flash_frames;
} EstadoJuego;

typedef enum {
    ESTADO_MENU = 0,
    ESTADO_INTRO,
    ESTADO_JUEGO,
    ESTADO_PAUSA,
    ESTADO_FINAL
} EstadoApp;

typedef struct {
    char subtitulo[180];
    int expresion;          // 0: Serio, 1: Feliz, 2: Triste, 3: Enojado
    Vector3 pos_rostro;
    float escala_rostro;
    Vector3 pos_camara;
    Vector3 target_camara;
    float duracion;         
} TomaCinematica;

typedef struct NodoToma {
    TomaCinematica datos;
    struct NodoToma *siguiente;
} NodoToma;

typedef struct {
    NodoToma *frente;
    NodoToma *final;
    int cantidad;
    float tiempo_toma;
    bool pausada;
} ColaCinematica;

//Subtitulo, expresion, pos_rostro, escala_rostro, pos_camara, target_camara, duracion
const TomaCinematica CINEMATICA_INTRO[] = {
    { "El cielo sobre el valle parecia tranquilo aquella manana...", 0, { 0.0f, 15.0f, 0.0f }, 3.0f, { 0.0f, 12.0f, 22.0f }, { 0.0f, 8.0f, 0.0f }, 13.0f },
    { "Pero una presencia extrana descendio desde las nubes.", 0, { 0.0f, 8.0f, 0.0f }, 3.5f, { -6.0f, 6.0f, 18.0f }, { 0.0f, 6.0f, 0.0f }, 13.0f },
    { "Era el Rostro Supremo, guardian de este territorio.", 1, { 0.0f, 5.0f, 2.0f }, 4.2f, { 6.0f, 5.0f, 15.0f }, { 0.0f, 5.0f, 2.0f }, 13.0f },
    { "Nadie habia logrado acercarse sin ser expulsado.", 3, { -3.0f, 4.5f, 3.0f }, 4.5f, { -4.0f, 4.5f, 12.0f }, { -3.0f, 4.5f, 3.0f }, 13.0f },
    { "Crees que puedes detenerme con simples disparos?", 3, { 0.0f, 4.5f, 4.0f }, 4.8f, { 0.0f, 4.5f, 11.0f }, { 0.0f, 4.5f, 4.0f }, 13.0f },
    { "Me movere tan rapido que jamas podras apuntarme!", 1, { 4.0f, 5.5f, 2.0f }, 4.2f, { 5.0f, 5.0f, 14.0f }, { 4.0f, 5.5f, 2.0f }, 13.0f },
    { "Prepara tu punteria... el duelo esta por comenzar.", 0, { 0.0f, 4.5f, 2.0f }, 4.2f, { 0.0f, 5.0f, 20.0f }, { 0.0f, 2.5f, 0.0f }, 13.0f },
    { "Que comience la caceria!", 3, { -9.0f, 4.5f, 2.0f }, 4.2f, { 0.0f, 5.0f, 20.0f }, { 0.0f, 0.0f, 0.0f }, 13.0f }
};

const TomaCinematica CINEMATICA_FINAL[] = {
    { "Imposible... como lograste acertar todos tus disparos?", 2, { 0.0f, 0.8f, 2.0f }, 4.2f, { 0.0f, 3.0f, 12.0f }, { 0.0f, 1.0f, 2.0f }, 13.0f },
    { "Mi energia se ha agotado por completo...", 2, { 0.0f, 0.8f, 2.0f }, 4.2f, { -5.0f, 2.5f, 11.0f }, { 0.0f, 1.0f, 2.0f }, 13.0f },
    { "Subestime tu velocidad y precision desde el principio.", 0, { 0.0f, 0.8f, 2.0f }, 4.2f, { 5.0f, 2.5f, 11.0f }, { 0.0f, 1.0f, 2.0f }, 13.0f },
    { "El valle vuelve a estar en calma gracias a ti.", 1, { 0.0f, 1.2f, 2.0f }, 4.0f, { 0.0f, 4.0f, 16.0f }, { 0.0f, 2.0f, 0.0f }, 13.0f },
    { "Reconozco mi derrota... has demostrado ser el mejor.", 1, { 0.0f, 1.5f, 2.0f }, 3.8f, { -4.0f, 6.0f, 18.0f }, { 0.0f, 2.5f, 0.0f }, 13.0f },
    { "Pero recuerda... algun dia volvere mas rapido.", 3, { 0.0f, 2.0f, 2.0f }, 3.8f, { 4.0f, 6.0f, 18.0f }, { 0.0f, 2.5f, 0.0f }, 13.0f },
    { "Proyecto Final - Graficacion por Computadora 2026.", 1, { 0.0f, 3.0f, 0.0f }, 3.5f, { 0.0f, 7.0f, 22.0f }, { 0.0f, 3.5f, 0.0f }, 13.0f },
    { "Gracias por jugar! Presiona ENTER para volver al menu.", 1, { 0.0f, 4.0f, 0.0f }, 3.5f, { 0.0f, 9.0f, 25.0f }, { 0.0f, 4.0f, 0.0f }, 13.0f }
};
//Declaracion de funciones (Las ordene jerarquicamente para que sean mas faciles de leer)
void configurar_variables_iniciales(Camera3D *camara); 
    void asignar_z(void);
    void configurar_camara(Camera3D *camara);

void ciclo_principal(Camera3D camara);
    void generar_rostro(Vector3 posicion, float escala);
        void pintar_rostro(Vector3 posicion, float escala);
        void dibujar_vertices(Vector3 posicion, float escala);
        void dibujar_aristas(Vector3 posicion, float escala);
        void cambiar_expresion(int expresion);

    void dibujar_escenario(void);
        void dibujar_suelo(void);
        void dibujar_cielo(void);
        void dibujar_arbusto(Vector3 posicion);
        void dibujar_arbol(Vector3 posicion, float altura, float radio);
            void dibujar_tronco(Vector3 posicion, float altura, float radio);
            void dibujar_copa(Vector3 posicion, float altura, float radio);
    
    void actualizar_juego(EstadoApp *estado, ColaCinematica *cine, Camera3D *camara, EstadoRostro *rostro, EstadoJuego *juego, Vector2 mouse, float dt);    
        void actualizar_estado_rostro(EstadoRostro *estado, float dt);
            void mover_rostro_volando(EstadoRostro *estado, float dt);
            void mover_rostro_cayendo(EstadoRostro *estado, float dt);
            void reiniciar_rostro(EstadoRostro *estado);
        void actualizar_paralaje_camara(Camera3D *camara, Vector2 mouse);

        void procesar_disparo(Camera3D camara, Vector2 mouse, EstadoRostro *rostro, EstadoJuego *juego);
            BoundingBox obtener_hitbox_rostro(EstadoRostro estado);
            void aplicar_impacto_rostro(EstadoRostro *rostro, EstadoJuego *juego);
    
    void dibujar_interfaz(EstadoApp estado, ColaCinematica cine, Vector2 mouse, EstadoRostro rostro, EstadoJuego *juego);
    
    void dibujar_hud(Vector2 mouse, EstadoRostro rostro, EstadoJuego *juego);
        void dibujar_barra_vida(int vida);
        void dibujar_marcador(int puntos);
        void dibujar_mira(Vector2 mouse);
        void dibujar_destello(int *flash_frames);
        
    void inicializar_cola(ColaCinematica *cola);    
    void encolar_toma(ColaCinematica *cola, TomaCinematica toma);
    void desencolar_toma(ColaCinematica *cola);
    void vaciar_cola(ColaCinematica *cola);


    void iniciar_cinematica(ColaCinematica *cola, const TomaCinematica *tomas, int total, EstadoRostro *rostro);
    bool actualizar_cinematica(ColaCinematica *cola, Camera3D *camara, EstadoRostro *rostro, float dt);
    void reiniciar_partida(EstadoRostro *rostro, EstadoJuego *juego, Camera3D *camara);

    void dibujar_menu_principal(void);
    void dibujar_pantalla_pausa(void);
    void dibujar_subtitulos_cinematica(ColaCinematica cola);    


//Funcion principal
int main(void) {
    InitWindow(1280, 720, "FireForce");

    
    Camera3D camara = { 0 };
    configurar_variables_iniciales(&camara);
    ciclo_principal(camara);

    CloseWindow();
    return 0;
}

//Configuracion de variables iniciales
void configurar_variables_iniciales(Camera3D *camara) {
    SetTargetFPS(60);
    asignar_z();
    configurar_camara(camara);
}
void configurar_camara(Camera3D *camara) {
    camara->position = (Vector3){ 0.0f, 5.0f, 20.0f };
    camara->target   = (Vector3){ 0.0f, 0.0f, 0.0f };
    camara->up       = (Vector3){ 0.0f, 1.0f, 0.0f };
    camara->fovy     = 50.0f;
    camara->projection = CAMERA_PERSPECTIVE;
}
void asignar_z(void){
//Uso la funcion de la parabola para hacer que el rostro se curvee hacia adentro entre mas se aleje del centro en X

    for(int i = 0; i < sizeof(vertices)/sizeof(vertices[0]); i++)    
    {
        vertices[i].z = 0.1f - vertices[i].x * vertices[i].x;
    }
    vertices[3].z += 0.05f;
    vertices[4].z += 0.08f;
    vertices[5].z += 0.08f;
}

//Ciclo principal del programa
void ciclo_principal(Camera3D camara) {
    EstadoApp estado = ESTADO_MENU;
    ColaCinematica cine = { 0 };
    
    EstadoRostro rostro = {
    .pos = { -9.0f, 4.5f, 2.0f },
    .vel_x = 6.5f,
    .escala = 4.2f,
    .cayendo = false,
    .vida = 100
    };

    EstadoJuego juego = {
        .puntos = 0,
        .flash_frames = 0
    };

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        Vector2 mouse = GetMousePosition();
        actualizar_juego(&estado, &cine, &camara, &rostro, &juego, mouse, dt);


        BeginDrawing();
            ClearBackground(ESCENARIO.cielo);
            BeginMode3D(camara);
                dibujar_escenario();
                generar_rostro(rostro.pos, rostro.escala);            
            EndMode3D();
            dibujar_interfaz(estado, cine, mouse, rostro, &juego);
        EndDrawing();
    }
    vaciar_cola(&cine);
}

//Generacion del rostro
void generar_rostro(Vector3 posicion, float escala){ 
    pintar_rostro(posicion, escala);
    //dibujar_vertices(posicion, escala);
    dibujar_aristas(posicion, escala);
}

void pintar_rostro(Vector3 posicion, float escala){
    int total_triangulos = sizeof(malla_rostro) / sizeof(malla_rostro[0]);

    for (int i = 0; i < total_triangulos; i++) {
        Triangulo t = malla_rostro[i];
        Color color = paleta_rostro[t.mat];

        Vector3 a = { 
            posicion.x + vertices[t.v0].x * escala,
            posicion.y + vertices[t.v0].y * escala, 
            posicion.z + vertices[t.v0].z * escala };
        Vector3 b = { 
            posicion.x + vertices[t.v1].x * escala, 
            posicion.y + vertices[t.v1].y * escala, 
            posicion.z + vertices[t.v1].z * escala };
        Vector3 c = { 
            posicion.x + vertices[t.v2].x * escala, 
            posicion.y + vertices[t.v2].y * escala, 
            posicion.z + vertices[t.v2].z * escala };
        
        DrawTriangle3D(a, b, c, color);
        DrawTriangle3D(a, c, b, color);
    }
}

void dibujar_aristas(Vector3 posicion, float escala){
    int total_aristas = sizeof(aristas)/sizeof(aristas[0]);
    for(int i = 0; i < total_aristas; i++)
    {
        //Le sumo un poco para que no se vea flickering producido por conflicto en Z
        Vector3 p1 = {
            posicion.x + vertices[aristas[i][0]].x * escala,
            posicion.y + vertices[aristas[i][0]].y * escala,
            posicion.z + vertices[aristas[i][0]].z * escala + 0.005f
        };
        Vector3 p2 = {
            posicion.x + vertices[aristas[i][1]].x * escala,
            posicion.y + vertices[aristas[i][1]].y * escala,
            posicion.z + vertices[aristas[i][1]].z * escala + 0.005f
        };
        DrawLine3D(p1, p2, BLUE);
    }
}

void dibujar_vertices(Vector3 posicion, float escala){
    for(int i = 0; i < sizeof(vertices)/sizeof(vertices[0]); i++)    
    {
        DrawSphere((Vector3){
            posicion.x + vertices[i].x * escala,
            posicion.y + vertices[i].y * escala,
            posicion.z + vertices[i].z * escala
        }, 0.015f * escala, RED);
    }
}

void cambiar_expresion(int expresion) {
    for (int i = 0; i < sizeof(expresiones) / sizeof(expresiones[0]); i++) {
        Expresiones e = expresiones[i];
        switch (expresion) {
            case 0: // Serio
                vertices[e.id].x = e.xserio;
                vertices[e.id].y = e.yserio;
                break;
            case 1: // Feliz
                vertices[e.id].x = e.xfeliz;
                vertices[e.id].y = e.yfeliz;
                break;
            case 2: // Triste
                vertices[e.id].x = e.xtriste;
                vertices[e.id].y = e.ytriste;
                break;
            case 3: // Enojado
                vertices[e.id].x = e.xenojado;
                vertices[e.id].y = e.yenojado;
                break;
            default:
                break;
        }
    }
    //Recalculado para la nueva expresion
    asignar_z();
}

//DIbujar mundo
void dibujar_arbol(Vector3 posicion, float altura, float radio) {
    dibujar_tronco(posicion, altura, radio);
    dibujar_copa(posicion, altura, radio);
}

void dibujar_tronco(Vector3 posicion, float altura, float radio) {
    // El tronco principal usa 'altura' y un grosor proporcional a 'radio'
    float grosor = radio * 0.5f;
    DrawCube((Vector3){ posicion.x, posicion.y + (altura * 0.5f), posicion.z }, grosor, altura, grosor, ESCENARIO.tronco);
    
    // La rama lateral sale al 64% de la altura total
    DrawCube((Vector3){ posicion.x + (radio * 0.6f), posicion.y + (altura * 0.64f), posicion.z }, radio * 0.9f, grosor * 0.65f, grosor * 0.65f, ESCENARIO.tronco);
}
void dibujar_copa(Vector3 posicion, float altura, float radio) {
    // Las esferas se posicionan relativas al tope del tronco ('altura') y escalan con 'radio'
    DrawSphere((Vector3){ posicion.x - (radio * 0.28f), posicion.y + (altura * 1.10f), posicion.z }, radio, ESCENARIO.pasto_oscuro);
    DrawSphere((Vector3){ posicion.x + (radio * 0.66f), posicion.y + (altura * 1.04f), posicion.z + 0.3f }, radio * 0.88f, ESCENARIO.pasto);
    DrawSphere((Vector3){ posicion.x + (radio * 0.11f), posicion.y + (altura * 1.36f), posicion.z - 0.2f }, radio * 0.94f, ESCENARIO.pasto);
    DrawSphere((Vector3){ posicion.x + (radio * 1.10f), posicion.y + (altura * 0.76f), posicion.z }, radio * 0.66f, ESCENARIO.pasto_oscuro);
}

void dibujar_suelo(void) {
    DrawPlane((Vector3){ 0.0f, 0.0f, 0.0f }, (Vector2){ 60.0f, 40.0f }, ESCENARIO.pasto);
    DrawCube((Vector3){ 0.0f, 0.41f, 4.0f }, 40.0f, 0.8f, 3.0f, ESCENARIO.tierra);
}

void dibujar_arbusto(Vector3 pos) {
    DrawSphere((Vector3){ pos.x, pos.y + 0.6f, pos.z }, 1.0f, ESCENARIO.pasto);
    DrawSphere((Vector3){ pos.x + 0.9f, pos.y + 0.5f, pos.z + 0.2f }, 0.85f, ESCENARIO.pasto_oscuro);
    DrawSphere((Vector3){ pos.x - 0.8f, pos.y + 0.4f, pos.z + 0.1f }, 0.75f, ESCENARIO.pasto_oscuro);
}

void dibujar_escenario(void) {
    dibujar_suelo();
    dibujar_arbusto((Vector3){ 5.0f, 0.0f, 10.0f });
    dibujar_arbol((Vector3){ -6.5f, 0.0f, -2.0f }, 5.0f, 1.8f);
}

void actualizar_estado_rostro(EstadoRostro *estado, float dt) {
    if (estado->vida <= 0 && !estado->cayendo) return;
    if (!estado->cayendo) {
        mover_rostro_volando(estado, dt);
    } else {
        mover_rostro_cayendo(estado, dt);
    }
}

void mover_rostro_volando(EstadoRostro *estado, float dt) {
    estado->pos.x += estado->vel_x * dt;
    if (estado->pos.x > 10.0f || estado->pos.x < -10.0f) {
        estado->vel_x *= -1.0f;
    }
    estado->pos.y = 4.5f + sinf(GetTime() * 4.5f) * 1.4f;
}

void mover_rostro_cayendo(EstadoRostro *estado, float dt) {
    estado->pos.y -= 11.0f * dt;
 
    if (estado->pos.y <= 0.5f) {
        if(estado->vida > 0) {
            reiniciar_rostro(estado);
        }
        else {
            estado->pos.y = 0.5f;
            estado->cayendo = false;
        }
    }

}

void reiniciar_rostro(EstadoRostro *estado) {
    estado->cayendo = false;
    cambiar_expresion(1);
    estado->pos.x = (GetRandomValue(0, 1) == 0) ? -9.5f : 9.5f;
    estado->pos.y = (float)GetRandomValue(3, 7);
    estado->vel_x = (estado->pos.x < 0) ? 7.5f : -7.5f;
}

void actualizar_paralaje_camara(Camera3D *camara, Vector2 mouse) {
    camara->target.x = ((mouse.x / 1280.0f) - 0.5f) * 4.0f;
    camara->target.y = 2.5f - ((mouse.y / 720.0f) - 0.5f) * 2.5f;
}

void procesar_disparo(Camera3D camara, Vector2 mouse, EstadoRostro *rostro, EstadoJuego *juego) {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return;

    juego->flash_frames = 2;
    if (rostro->cayendo || rostro->vida <= 0) return;

    Ray rayo = GetScreenToWorldRay(mouse, camara);
    RayCollision impacto = GetRayCollisionBox(rayo, obtener_hitbox_rostro(*rostro));

    if (impacto.hit) {
        aplicar_impacto_rostro(rostro, juego);
    }
}

BoundingBox obtener_hitbox_rostro(EstadoRostro estado) {
    float radio = 0.5f * estado.escala;
    return (BoundingBox){
        (Vector3){ estado.pos.x - radio, estado.pos.y - radio, estado.pos.z - 0.5f },
        (Vector3){ estado.pos.x + radio, estado.pos.y + radio, estado.pos.z + 0.5f }
    };
}

void aplicar_impacto_rostro(EstadoRostro *rostro, EstadoJuego *juego) {
    rostro->cayendo = true;
    rostro->vida -= 20;
    if (rostro->vida < 0) rostro->vida = 0;
    
    cambiar_expresion(3); // Cara enojada al caer
    juego->puntos += 500;
}

void dibujar_hud(Vector2 mouse, EstadoRostro rostro, EstadoJuego *juego) {
    dibujar_barra_vida(rostro.vida);
    dibujar_marcador(juego->puntos);
    dibujar_mira(mouse);
    dibujar_destello(&juego->flash_frames);
}

void dibujar_barra_vida(int vida) {
    DrawRectangle(1020, 20, 240, 32, BLACK);
    DrawRectangle(1024, 24, (int)(232 * (vida / 100.0f)), 24, RED);
    DrawText(TextFormat("JEFE: %i%%", vida), 1030, 27, 18, WHITE);
}

void dibujar_marcador(int puntos) {
    DrawRectangle(20, 660, 220, 42, BLACK);
    DrawText(TextFormat("SCORE: %06i", puntos), 32, 672, 22, WHITE);
    DrawText("Clic izquierdo para disparar", 20, 15, 20, BLACK);
}

void dibujar_mira(Vector2 mouse) {
    int x = (int)mouse.x;
    int y = (int)mouse.y;
    DrawCircleLines(x, y, 18, WHITE);
    DrawLine(x - 24, y, x + 24, y, WHITE);
    DrawLine(x, y - 24, x, y + 24, WHITE);
}

void dibujar_destello(int *flash_frames) {
    if (*flash_frames > 0) {
        DrawRectangle(0, 0, 1280, 720, WHITE);
        (*flash_frames)--;
    }
}

void inicializar_cola(ColaCinematica *cola) {
    cola->frente = NULL;
    cola->final = NULL;
    cola->cantidad = 0;
    cola->tiempo_toma = 0.0f;
    cola->pausada = false;
}

void encolar_toma(ColaCinematica *cola, TomaCinematica toma) {
    NodoToma *nuevo = (NodoToma *)malloc(sizeof(NodoToma));
    nuevo->datos = toma;
    nuevo->siguiente = NULL;

    if (cola->final == NULL) {
        cola->frente = nuevo;
        cola->final = nuevo;
    } else {
        cola->final->siguiente = nuevo;
        cola->final = nuevo;
    }
    cola->cantidad++;
}

void desencolar_toma(ColaCinematica *cola) {
    if (cola->frente == NULL) return;

    NodoToma *temp = cola->frente;
    cola->frente = cola->frente->siguiente;
    if (cola->frente == NULL) {
        cola->final = NULL;
    }
    free(temp);
    cola->cantidad--;
}

void vaciar_cola(ColaCinematica *cola) {
    while (cola->frente != NULL) {
        desencolar_toma(cola);
    }
}

void iniciar_cinematica(ColaCinematica *cola, const TomaCinematica *tomas, int total, EstadoRostro *rostro) {
    vaciar_cola(cola);
    inicializar_cola(cola);

    for (int i = 0; i < total; i++) {
        encolar_toma(cola, tomas[i]);
    }

    if (cola->frente != NULL) {
        cambiar_expresion(cola->frente->datos.expresion);
        rostro->pos = cola->frente->datos.pos_rostro;
        rostro->escala = cola->frente->datos.escala_rostro;
    }
}

bool actualizar_cinematica(ColaCinematica *cola, Camera3D *camara, EstadoRostro *rostro, float dt) {
    if (cola->frente == NULL) return true; // Cola vacia = termino la cinematica

    if (IsKeyPressed(KEY_P)) cola->pausada = !cola->pausada;
    if (IsKeyPressed(KEY_ENTER)) {
        vaciar_cola(cola);
        return true;
    }
    if (cola->pausada) return false;

    TomaCinematica actual = cola->frente->datos;
    cola->tiempo_toma += dt;

    // Interpolacion suave de camara y rostro
    //Suavizado es alpha * dt, donde alpha es un valor que determina la rapidez de la interpolacion
    float suavizado = 2.5f * dt;
    camara->position.x += (actual.pos_camara.x - camara->position.x) * suavizado;
    camara->position.y += (actual.pos_camara.y - camara->position.y) * suavizado;
    camara->position.z += (actual.pos_camara.z - camara->position.z) * suavizado;

    camara->target.x += (actual.target_camara.x - camara->target.x) * suavizado;
    camara->target.y += (actual.target_camara.y - camara->target.y) * suavizado;
    camara->target.z += (actual.target_camara.z - camara->target.z) * suavizado;

    rostro->pos.x += (actual.pos_rostro.x - rostro->pos.x) * suavizado;
    rostro->pos.y += (actual.pos_rostro.y - rostro->pos.y) * suavizado;
    rostro->pos.z += (actual.pos_rostro.z - rostro->pos.z) * suavizado;
    rostro->escala = actual.escala_rostro;

    // Cuando termina la toma actual, la desencolamos y pasamos a la siguiente
    if (cola->tiempo_toma >= actual.duracion || IsKeyPressed(KEY_SPACE)) {
        desencolar_toma(cola);
        cola->tiempo_toma = 0.0f;

        if (cola->frente == NULL) return true; // Cola vacia 
        cambiar_expresion(cola->frente->datos.expresion);
    }
    return false;
}

void dibujar_subtitulos_cinematica(ColaCinematica cola) {
    if (cola.frente == NULL) return;

    TomaCinematica actual = cola.frente->datos;
    int letras = (int)(cola.tiempo_toma * 22.0f);

    DrawRectangle(80, 560, 1120, 110, Fade(BLACK, 0.8f));
    DrawRectangleLines(80, 560, 1120, 110, WHITE);
    DrawText(TextSubtext(actual.subtitulo, 0, letras), 110, 595, 24, WHITE);
    //Aqui 
    DrawText(TextFormat("[P] Pausar  [ESPACIO] Siguiente  [ENTER] Saltar")
    , 110, 642, 16, LIGHTGRAY);

    if (cola.pausada) {
        DrawText("CINEMATICA EN PAUSA", 480, 320, 30, YELLOW);
    }
}

void actualizar_juego(EstadoApp *estado, ColaCinematica *cine, Camera3D *camara, EstadoRostro *rostro, EstadoJuego *juego, Vector2 mouse, float dt) {
    switch (*estado) {
        case ESTADO_MENU:
            ShowCursor();
            if (IsKeyPressed(KEY_ONE)) {
                HideCursor();
                iniciar_cinematica(cine, CINEMATICA_INTRO, 8, rostro);
                *estado = ESTADO_INTRO;
            } else if (IsKeyPressed(KEY_TWO)) {
                HideCursor();
                reiniciar_partida(rostro, juego, camara);
                *estado = ESTADO_JUEGO;
            }
            break;

        case ESTADO_INTRO:
            if (actualizar_cinematica(cine, camara, rostro, dt)) {
                reiniciar_partida(rostro, juego, camara);
                *estado = ESTADO_JUEGO;
            }
            break;

        case ESTADO_JUEGO:
            if (IsKeyPressed(KEY_P)) {
                ShowCursor();
                *estado = ESTADO_PAUSA;
                break;
            }
            actualizar_paralaje_camara(camara, mouse);
            actualizar_estado_rostro(rostro, dt);
            procesar_disparo(*camara, mouse, rostro, juego);

            if (rostro->vida <= 0 && !rostro->cayendo) {
                iniciar_cinematica(cine, CINEMATICA_FINAL, 8, rostro);
                *estado = ESTADO_FINAL;
            }
            break;

        case ESTADO_PAUSA:
            if (IsKeyPressed(KEY_P)) {
                HideCursor();
                *estado = ESTADO_JUEGO;
            } else if (IsKeyPressed(KEY_M)) {
                configurar_camara(camara);
                *estado = ESTADO_MENU;
            }
            break;

        case ESTADO_FINAL:
            if (actualizar_cinematica(cine, camara, rostro, dt)) {
                *estado = ESTADO_MENU;
            }
            break;
    }
}

void dibujar_interfaz(EstadoApp estado, ColaCinematica cine, Vector2 mouse, EstadoRostro rostro, EstadoJuego *juego) {
    if (estado == ESTADO_MENU) {
        dibujar_menu_principal();
    } else if (estado == ESTADO_INTRO || estado == ESTADO_FINAL) {
        dibujar_subtitulos_cinematica(cine);
    } else if (estado == ESTADO_JUEGO) {
        dibujar_hud(mouse, rostro, juego);
    } else if (estado == ESTADO_PAUSA) {
        dibujar_hud(mouse, rostro, juego);
        dibujar_pantalla_pausa();
    }
}

void dibujar_menu_principal(void) {
    DrawRectangle(0, 0, 1280, 720, Fade(BLACK, 0.65f));
    DrawText("FIREFORCE: FACE HUNT 3D", 340, 160, 44, WHITE);
    DrawText("[1] Iniciar Cinematica e Historia", 420, 290, 26, YELLOW);
    DrawText("[2] Jugar Partida Directa", 420, 345, 26, GREEN);
    DrawText("[ESC] Salir", 420, 400, 26, LIGHTGRAY);
}

void dibujar_pantalla_pausa(void) {
    DrawRectangle(0, 0, 1280, 720, Fade(BLACK, 0.55f));
    DrawText("JUEGO EN PAUSA", 480, 280, 40, YELLOW);
    DrawText("Presiona [P] para reanudar o [M] para volver al menu", 360, 345, 22, WHITE);
}

void reiniciar_partida(EstadoRostro *rostro, EstadoJuego *juego, Camera3D *camara) {
    rostro->pos = (Vector3){ -9.0f, 4.5f, 2.0f };
    rostro->vel_x = 6.5f;
    rostro->escala = 4.2f;
    rostro->cayendo = false;
    rostro->vida = 100;

    juego->puntos = 0;
    juego->flash_frames = 0;

    cambiar_expresion(1);
    configurar_camara(camara);
}