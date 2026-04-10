#include <raylib.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 1000
#define HEIGHT 800

int main() {
  Camera cam = {.position = {0, 5, 10},
                .target = {0, 0, 0},
                .up = {0, 1, 0},
                .fovy = 60,
                .projection = CAMERA_PERSPECTIVE};
  InitWindow(WIDTH, HEIGHT, "3d");
  SetTargetFPS(30);

  DisableCursor();
  while (!WindowShouldClose()) {
    UpdateCamera(&cam, CAMERA_FIRST_PERSON);
    BeginDrawing();
    ClearBackground(BLACK);
    BeginMode3D(cam);
    DrawCube((Vector3){0, 0, 0}, 3, 3, 3, GOLD);
    DrawGrid(10, 1); // 加个网格方便看深度
    EndMode3D();
    DrawFPS(10, 10);
    EndDrawing();
  }
  CloseWindow();
}
