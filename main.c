#include <math.h>
#include <raylib.h>
#include <stdio.h>

typedef struct String {
  Vector2 startPos;
  Vector2 endPos;
} String;

typedef struct Note {
  Vector2 pos;
  float radius;
  Vector2 speed;
} Note;

int main() {
  // screen
  const int screenWidth = 800;
  const int screenHeight = 450;

  // instrument
  const int nutHeight = 0;
  const int bridgeHeight = screenHeight;

  const int stringGap = 100;
  const int stringCount = 4;
  const int stringThickness = 5.0;
  String strings[stringCount];

  for (int i = 0; i < stringCount; i++) {
    if (i == 0) {
      int firstStringX = (screenWidth - (stringGap * (stringCount - 1)) -
                          (stringCount * stringThickness)) /
                         2;
      strings[i] = (String){
          .startPos = {(float)firstStringX, (float)nutHeight},
          .endPos = {(float)firstStringX, (float)bridgeHeight},
      };
    } else {
      strings[i] = (String){
          .startPos = {strings[i - 1].startPos.x + stringGap, (float)nutHeight},
          .endPos = {strings[i - 1].startPos.x + stringGap,
                     (float)bridgeHeight},
      };
    }
  }

  // keys

  // notes
  const float initialSpeedY = 200.0;
  float radius = 25;
  Note note = (Note){
      .pos = {strings[0].startPos.x, strings[0].startPos.y + radius},
      .speed = {0.0, initialSpeedY},
      .radius = radius,
  };

  /**
   * Draw
   */
  InitWindow(screenWidth, screenHeight, "guitar hero");

  // main game loop
  while (!WindowShouldClose()) {
    /**
     * Update
     */
    float delta = GetFrameTime();

    // update note position
    float newPos = note.pos.y + (note.speed.y * delta);
    note.pos.y = newPos >= screenHeight + note.radius ? 0 : newPos;

    /**
     * Draw
     */
    BeginDrawing();

    // set background
    ClearBackground(SKYBLUE);

    // draw strings
    for (int i = 0; i < stringCount; i++) {
      DrawLineEx(strings[i].startPos, strings[i].endPos, stringThickness,
                 BLACK);
    }

    // Draw one circle
    DrawCircleV(note.pos, note.radius, RED);

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
