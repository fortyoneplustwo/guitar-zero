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
  Color color;
  bool isHit;
} Note;

typedef struct Key {
  Vector2 pos;
  float radius;
  Color color;
  bool isActive;
  int code;
} Key;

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
  float keyRadius = 30;
  Color keyColorUnpressed = BLACK;
  Key key = (Key){.pos = {strings[0].startPos.x, screenHeight - keyRadius},
                  .radius = keyRadius,
                  .color = keyColorUnpressed,
                  .code = 'A',
                  .isActive = false};

  // notes
  const float initialSpeedY = 200.0;
  float noteRadius = 0.8 * keyRadius;
  Color noteColor = RED;
  Note note =
      (Note){.pos = {strings[0].startPos.x, strings[0].startPos.y - noteRadius},
             .speed = {0.0, initialSpeedY},
             .radius = noteRadius,
             .isHit = false,
             .color = RED};

  /**
   * Draw
   */
  InitWindow(screenWidth, screenHeight, "guitar zero");

  // main game loop
  while (!WindowShouldClose()) {
    /**
     * Update
     */
    float delta = GetFrameTime();

    // check if key is pressed
    if (IsKeyPressed(key.code)) {
      key.isActive = true;

      // NOTE: should also check left and right extremities
      // in case notes come in from other directions
      // when things start to go wrong
      float noteTop = note.pos.y - note.radius;
      float noteBottom = note.pos.y + note.radius;
      float keyTop = key.pos.y - key.radius;
      float keyBottom = key.pos.y + key.radius;
      bool isNoteInsideKey = keyTop <= noteTop && keyBottom >= noteBottom;

      if (isNoteInsideKey) {
        note.isHit = true;
        key.color = note.color;

      } else {
        key.color = WHITE;
      }
    }

    if (IsKeyReleased(key.code) && key.isActive) {
      key.isActive = false;
      key.color = keyColorUnpressed;
    }

    // update note position
    float newPosY = note.pos.y + (note.speed.y * delta);
    if (note.isHit) {
      note.isHit = false;
      newPosY = 0 - note.radius;
    }
      note.pos.y =
          newPosY >= screenHeight + note.radius ? 0 - note.radius : newPosY;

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

    // Draw one key
    DrawCircleV(key.pos, key.radius, key.color);

    // Draw one note
    DrawCircleV(note.pos, note.radius, note.color);

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
