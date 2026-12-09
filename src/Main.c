#include "raylib.h"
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

/*Una matriz que indica que punto(vertice) conecta con cual, contiene los ids tanto del punto de origen como destino
Cada fila representa una arista
Por ejemplo 7 , 39 representa las conexiones entre los puntos con esas Ids
Basta con escribir cada conexion una vez porque para la linea solo ocupamos dos puntos
Las aristas se basan en las posiciones logicas de los puntos por lo que podemos mover los puntos
sin perder la topologia*/
int aristas[][2] = {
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

//Triangulos para las texturas iniciando con la piel
int triangulos_piel[][3] = {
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

int triangulos_boca[][3] = {
    {7, 6, 39},
    {7, 6, 71},
    {6, 39, 38},
    {6, 70, 71},
    {6, 39, 38},
    { 6 , 35, 38},
    { 6, 67, 70}
};

int triangulos_cejas[][3] = {
    //Cejas derecha 
    {15, 16, 18},  
    {15, 16,  17}, 
    //Cejas izquierda
    {47, 48, 49},
    {47, 48, 50}
};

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

//Declaracion de funciones
void asignar_z(void);
void pintar_rostro(void);
void dibujar_rostro(void);
void dibujar_vertices(void);
void dibujar_aristas(void);
void pintar_fragmento(int arreglo[][3],int total, Color color);

//Funcion principal
int main(void) {
    InitWindow(800, 600, "Se hizo la luz");
    SetTargetFPS(60);
    asignar_z();
    
    Camera3D camara = { 0 };
    camara.position = (Vector3){ 0.0f, 0.0f, 5.0f };
    camara.target   = (Vector3){ 0.0f, 0.0f, 0.0f };
    camara.up       = (Vector3){ 0.0f, 1.0f, 0.0f };
    camara.fovy     = 45.0f;
    camara.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(RAYWHITE);
           UpdateCamera(&camara, CAMERA_ORBITAL); 
            BeginMode3D(camara);
                dibujar_rostro();
                EndMode3D();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}

//Uso la funcion de la parabola para hacer que el rostro se curvee hacia adentro entre mas se aleje del centro en X
void asignar_z(void)
{
    for(int i = 0; i < sizeof(vertices)/sizeof(vertices[0]); i++)    
    {
        vertices[i].z = 0.1f - vertices[i].x * vertices[i].x;
    }
    vertices[3].z += 0.05f;
    vertices[4].z += 0.08f;
    vertices[5].z += 0.08f;
}

void dibujar_vertices(void)
{
    for(int i = 0; i < sizeof(vertices)/sizeof(vertices[0]); i++)    
    {
        DrawSphere((Vector3){ vertices[i].x, vertices[i].y, vertices[i].z}, 0.015f, RED);
    }
}

void dibujar_aristas(void)
{
    int total_aristas = sizeof(aristas)/sizeof(aristas[0]);
    for(int i = 0; i < total_aristas; i++)
    {
        Vector3 p1 = { vertices[aristas[i][0]].x, vertices[aristas[i][0]].y, vertices[aristas[i][0]].z };
        Vector3 p2 = { vertices[aristas[i][1]].x, vertices[aristas[i][1]].y, vertices[aristas[i][1]].z };
        DrawLine3D(p1, p2, BLACK);
    }
}
void pintar_fragmento(int arreglo[][3],int total, Color color)
{
    for(int i = 0; i < total; i++)
    {
        Vector3 a = { vertices[arreglo[i][0]].x,  vertices[arreglo[i][0]].y,  vertices[arreglo[i][0]].z }; 
        Vector3 b= { vertices[arreglo[i][1]].x,  vertices[arreglo[i][1]].y,  vertices[arreglo[i][1]].z };
        Vector3 c = { vertices[arreglo[i][2]].x, vertices[arreglo[i][2]].y, vertices[arreglo[i][2]].z }; 
        DrawTriangle3D(a, b, c, color);
        DrawTriangle3D(a, c, b, color);
    }
}

void pintar_rostro(void){
    int total_piel = sizeof(triangulos_piel)/sizeof(triangulos_piel[0]);
    int total_boca = sizeof(triangulos_boca)/sizeof(triangulos_boca[0]);
    int total_cejas = sizeof(triangulos_cejas)/sizeof(triangulos_cejas[0]);
    int total_ojos = sizeof(triangulos_ojos)/sizeof(triangulos_ojos[0]);
    int total_iris = sizeof(triangulos_iris)/sizeof(triangulos_iris[0]);
    pintar_fragmento(triangulos_piel, total_piel,(Color){ 0, 194, 125, 255 }); 
    pintar_fragmento(triangulos_boca, total_boca, (Color){ 227, 93, 106, 255 }); 
    pintar_fragmento(triangulos_cejas, total_cejas, (Color){ 55,33, 16, 255 });
    pintar_fragmento(triangulos_ojos, total_ojos, (Color){ 255, 255, 255, 255 });
    pintar_fragmento(triangulos_iris, total_iris, (Color){ 55,33, 16, 255 });
}

void dibujar_rostro(void){ 
    pintar_rostro();
    dibujar_vertices();
    dibujar_aristas();
}