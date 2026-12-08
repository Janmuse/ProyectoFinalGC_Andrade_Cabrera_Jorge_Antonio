#include "raylib.h"
typedef struct { 
    int id; 
    char nombre[25]; 
    float x, y, z; 
}Vertice;

#define TOTAL_PUNTOS 74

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

void asignar_z(void);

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
                for (int i = 0; i < TOTAL_PUNTOS; i++) {
                    DrawSphere((Vector3){ vertices[i].x, vertices[i].y, vertices[i].z}, 0.03f, RED);
                }
                Vector3 p1 = { vertices[3].x, vertices[3].y, vertices[3].z };
                Vector3 p2 = { vertices[4].x, vertices[4].y, vertices[4].z };
                DrawLine3D(p1, p2, BLACK);
                EndMode3D();

        
        EndDrawing();
    }

    CloseWindow();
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