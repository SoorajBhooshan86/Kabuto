
#include "raylib.h"
#include <stdbool.h>

#define ScreenHeight GetScreenHeight()
#define ScreenWidth GetScreenWidth()

#define BrickLines 10
#define BricksPerLine 20
#define BrickHeight 40

typedef struct Brick {

  Vector2 position;
  bool isActive;

} Brick;

typedef struct Player {

  Vector2 position;
  Vector2 size;

} Player;

static Player player = {0};

Vector2 brickSize = {0};

Brick bricks[BrickLines][BricksPerLine] = {0};

void initGame() {

  float px = (float)ScreenWidth / 2 - player.size.x / 2;
  float py = ScreenHeight * 0.8;
  player.position = (Vector2){px, py};
  player.size = (Vector2){ScreenWidth * 0.15, 50};

  brickSize = (Vector2){(float)ScreenWidth / BricksPerLine, BrickHeight};

  for (int i = 0; i < BrickLines; i++) {

    for (int j = 0; j < BricksPerLine; j++) {

      bricks[i][j].position = (Vector2){j * brickSize.x, i * brickSize.y};
      bricks[i][j].isActive = true;
    }
  }
}

void drawGame() {

  Rectangle rec = {player.position.x - player.size.x / 2, player.position.y,
                   player.size.x, player.size.y};

  DrawRectangleRounded(rec, 12, 10, BLUE);

  for (int i = 0; i < BrickLines; i++) {

    for (int j = 0; j < BricksPerLine; j++) {

      Brick b = bricks[i][j];

      Color c = BROWN;

      if ((i + j) % 2 == 0) {

        c = GREEN;
      }

      DrawRectangle(b.position.x, b.position.y, brickSize.x, brickSize.y, c);
    }
  }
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
