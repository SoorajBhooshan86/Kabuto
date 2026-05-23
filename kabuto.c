
#include "raylib.h"

#define ScreenHeight GetScreenHeight()
#define ScreenWidth GetScreenWidth()

typedef struct Player {

  Vector2 position;
  Vector2 size;

} Player;

static Player player = {0};

void initGame() {

  float px = (float)GetScreenWidth() / 2 - player.size.x / 2;
  float py = GetScreenHeight() * 0.8;
  player.position = (Vector2){px, py};
  player.size = (Vector2){GetScreenWidth() * 0.15, 50};
}

void drawGame() {

  Rectangle rec = {player.position.x - player.size.x / 2, player.position.y,
                   player.size.x, player.size.y};

  DrawRectangleRounded(rec, 12, 10, BLUE);
}

void updateGame() {

  float mx = GetMouseX();

  float newPx = mx;

  if (mx < player.size.x / 2) {
    newPx = player.size.x / 2;
  }

  if (mx > ScreenWidth - (player.size.x / 2)) {

    newPx = ScreenWidth - (player.size.x / 2);
  }

  player.position.x = newPx;
}

void updateFrame() {

  updateGame();
  drawGame();
}

int main() {

  SetConfigFlags(FLAG_FULLSCREEN_MODE);
  InitWindow(800, 400, "Kabuto");

  initGame();

  while (!WindowShouldClose()) {

    BeginDrawing();
    ClearBackground(RAYWHITE);
    updateFrame();

    EndDrawing();
  }

  CloseWindow();

  return 0;
}
