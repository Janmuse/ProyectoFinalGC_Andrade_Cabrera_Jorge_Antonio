#include "raylib.h"

int main(void) {
    InitWindow(800, 600, "Se hizo la luz");
    SetTargetFPS(60);
    
    Camera3D camara = { 0 };
    camara.position = (Vector3){ 0.0f, 4.0f, 5.0f };
    camara.target   = (Vector3){ 0.0f, 0.0f, 0.0f };
    camara.up       = (Vector3){ 0.0f, 1.0f, 0.0f };
    camara.fovy     = 45.0f;
    camara.projection = CAMERA_PERSPECTIVE;
    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(RAYWHITE);
           UpdateCamera(&camara, CAMERA_ORBITAL); 
            BeginMode3D(camara);
                DrawSphere((Vector3){ 0.0f, 0.0f, 0.0f }, 0.2f, RED);
                DrawSphere((Vector3){ 0.1f, 0.2f, 0.0f }, 0.2f, BLUE);
                EndMode3D();

        
        EndDrawing();
    }

    CloseWindow();
    return 0;
}