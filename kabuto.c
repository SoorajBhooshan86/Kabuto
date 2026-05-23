
#include "raylib.h"

int main() {

  InitWindow(800, 400, "Kabuto");

  while (!WindowShouldClose()) {

    BeginDrawing();
    ClearBackground(RAYWHITE);

    char *text = "Welcome to Kabuto";

    int len = MeasureText(text, 24);

    DrawText(text, GetScreenWidth() / 2 - len / 2, GetScreenHeight() / 2, 24,
             GRAY);
    EndDrawing();
  }

  CloseWindow();

  return 0;
}
