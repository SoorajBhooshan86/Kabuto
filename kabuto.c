
#include "raylib.h"
#include <stdbool.h>
#include <sys/types.h>

#define ScreenHeight GetScreenHeight()
#define ScreenWidth GetScreenWidth()

#define BrickLines 10
#define BricksPerLine 20
#define BrickHeight 40
#define FontSize 24

#define MaxPlayerLife 3

enum Gamestates { Idle, Running, Paused, GameOver };

typedef struct Brick {

  Vector2 position;
  bool isActive;

} Brick;

typedef struct Player {

  Vector2 position;
  Vector2 size;
  int life;

} Player;

typedef struct Ball {

  Vector2 position;
  Vector2 speed;
  int radius;
  bool isActive;

} Ball;

static Player player = {0};
static Ball ball = {0};

Vector2 brickSize = {0};

enum Gamestates state = Idle;

Brick bricks[BrickLines][BricksPerLine] = {0};

void initGame() {

  HideCursor();

  float px = (float)ScreenWidth / 2 - player.size.x / 2;
  float py = ScreenHeight * 0.8;
  player.position = (Vector2){px, py};
  player.size = (Vector2){ScreenWidth * 0.15, 50};

  if (player.life == 0) {
    player.life = MaxPlayerLife;
  }

  brickSize = (Vector2){(float)ScreenWidth / BricksPerLine, BrickHeight};

  for (int i = 0; i < BrickLines; i++) {

    for (int j = 0; j < BricksPerLine; j++) {

      bricks[i][j].position = (Vector2){j * brickSize.x, i * brickSize.y};
      bricks[i][j].isActive = true;
    }
  }

  ball.position =
      (Vector2){player.position.x, player.position.y - player.size.y / 2};
  ball.radius = 20;
  ball.speed = (Vector2){0, 0};
  ball.isActive = false;

  state = Idle;
}

void drawGame() {

  if (state == GameOver) {

    char *text = "Game Over";
    int len = MeasureText(text, FontSize);
    DrawText(text, (ScreenWidth / 2) - len / 2, ScreenHeight / 2, FontSize,
             RED);

    char *secondText = "Press Mouse Left Click to start again";

    int secLen = MeasureText(secondText, FontSize);
    DrawText(secondText, (ScreenWidth / 2) - secLen / 2, ScreenHeight / 2 + 50,
             FontSize, SKYBLUE);
  }

  if (state == Paused) {

    char *text = "Game Paused";
    int len = MeasureText(text, FontSize);
    DrawText(text, (ScreenWidth / 2) - len / 2, ScreenHeight / 2, FontSize,
             DARKGREEN);

    char *secondText = "Press Esc to continue |  Q to Quit Game";

    int secLen = MeasureText(secondText, FontSize);
    DrawText(secondText, (ScreenWidth / 2) - secLen / 2, ScreenHeight / 2 + 50,
             FontSize, SKYBLUE);
  }

  int gap = 10;

  for (int i = 0; i < player.life; i++) {

    int lifeLen = 80;
    Rectangle rec = {(i * lifeLen) + gap, ScreenHeight - 100, lifeLen, 20};

    DrawRectangleRounded(rec, 12, 10, BLUE);
    gap += 10;
  }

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

      if (!b.isActive) {
        continue;
      }

      DrawRectangle(b.position.x, b.position.y, brickSize.x, brickSize.y, c);
    }
  }

  DrawCircle(ball.position.x, ball.position.y, ball.radius, PINK);
}

void updatePlayerPosition() {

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

void updateGame() {

  if (state == GameOver) {

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      state = Idle;
      initGame();
    }

    return;
  }

  if (player.life == 0) {
    state = GameOver;
    return;
  }

  if (IsKeyPressed(KEY_ESCAPE)) {

    if (state == Paused) {

      state = Running;

    } else {

      state = Paused;
    }

    return;
  }

  if (state == Idle) {

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      state = Running;
    } else {

      updatePlayerPosition();

      if (!ball.isActive) {

        ball.position =
            (Vector2){player.position.x, player.position.y - player.size.y / 2};
      }

      return;
    }
  }

  if (state != Running) {
    return;
  }

  updatePlayerPosition();

  if (!ball.isActive) {

    ball.position =
        (Vector2){player.position.x, player.position.y - player.size.y / 2};

    ball.speed = (Vector2){0, -0.2};
    ball.isActive = true;

    state = Running;

    return;
  }

  ball.position.x += ball.speed.x;
  ball.position.y += ball.speed.y;

  if (ball.position.y + ball.radius >= ScreenHeight) {
    player.life--;
    ball.isActive = false;
    state = Idle;
  }

  if (ball.position.y - ball.radius <= 0) {
    ball.speed.y *= -1;
  }

  bool isBallOnXedge = (ball.position.x - ball.radius <= 0) ||
                       (ball.position.x + ball.radius >= ScreenWidth);

  if (isBallOnXedge) {
    ball.speed.x *= -1;
  }

  Rectangle pRec = {player.position.x - player.size.x / 2, player.position.y,
                    player.size.x, player.size.y};

  if (CheckCollisionCircleRec(ball.position, ball.radius, pRec)) {

    ball.speed.y *= -1;
    ball.speed.x =
        (ball.position.x - player.position.x) / (player.size.x / 2) * 0.5;
  }

  for (int i = 0; i < BrickLines; i++) {

    for (int j = 0; j < BricksPerLine; j++) {

      if (!bricks[i][j].isActive) {
        continue;
      }

      Rectangle bRec = {bricks[i][j].position.x, bricks[i][j].position.y,
                        brickSize.x, player.size.y};

      if (CheckCollisionCircleRec(ball.position, ball.radius, bRec)) {

        bricks[i][j].isActive = false;

        float left = (ball.position.x + ball.radius) - bRec.x;
        float right = (bRec.x + bRec.width) - (ball.position.x - ball.radius);
        float top = (ball.position.y + ball.radius) - bRec.y;
        float bottom = (bRec.y + bRec.height) - (ball.position.y - ball.radius);

        bool isLeft = left < right;
        bool isTop = top < bottom;

        float valX = isLeft ? left : right;
        float valY = isTop ? top : bottom;

        if (valX < valY) {

          ball.speed.x *= -1;

        } else {

          ball.speed.y *= -1;
        }
      }
    }
  }
}

void updateFrame() {

  updateGame();
  drawGame();
}

int main() {

  SetConfigFlags(FLAG_FULLSCREEN_MODE);
  InitWindow(800, 400, "Kabuto");
  SetExitKey(KEY_Q);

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
