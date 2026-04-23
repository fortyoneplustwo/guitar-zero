#include <math.h>
#include <raylib.h>
#include <stddef.h>
#include <stdio.h>
#include <time.h>

#define COLORS_SZ 2
#define SCORE_SZ 1024

typedef struct String {
  Vector2 startPos;
  Vector2 endPos;
} String;

typedef struct Note {
  Vector2 initPos;
  Vector2 pos;
  float radius;
  float speed;
  Color color;
  bool isHit;
  float pathLength;
  float distanceTravelled;
} Note;

typedef struct Key {
  Vector2 pos;
  float radius;
  Color color;
  bool isActive;
  int code;
} Key;

// Bezier curves
float bezierLinear(float p0, float p1, float t) {
  return (1.0 - t) * p0 + t * p1;
}

int main() {
  // Screen
  const int screenWidth = 800;
  const int screenHeight = 450;

  // Seed random num generator
  SetRandomSeed(time(NULL));

  // Score
  int score = 0;
  char scoreBuf[SCORE_SZ];

  // Instrument
  // NOTE: probably don't need this anymore
  const int nutHeight = 0;
  const int bridgeHeight = screenHeight;
  const int stringGap = 100;
  const int stringCount = 1;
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

  // Key
  float keyRadius = 30;
  Color keyColorUnpressed = DARKPURPLE;
  Key key = (Key){.pos = {strings[0].startPos.x, screenHeight - keyRadius - 50},
                  .radius = keyRadius,
                  .color = keyColorUnpressed,
                  .code = ' ',
                  .isActive = false};

  // Note
  Color colors[COLORS_SZ] = {RED, YELLOW};
  float noteRadius = 0.8 * keyRadius;
  Vector2 initialPos = {
      (float)GetRandomValue(0, screenWidth),
      0,
  };
  Note initalNote =
      (Note){.initPos = initialPos,
             .pos = initialPos,
             .speed = (float)GetRandomValue(200, 600),
             .radius = noteRadius,
             .isHit = false,
             .pathLength =
                 sqrtf(powf(key.pos.x - initialPos.x, 2) + powf(key.pos.y, 2)),
             .distanceTravelled = 0.0,
             .color = colors[0]};

  InitWindow(screenWidth, screenHeight, "Guitar Zero");

  Note *note;
  int currColor = 0;

  // Main game loop
  while (!WindowShouldClose()) {
    /**
     * Update
     */
    float delta = GetFrameTime();

    // Set current note
    // For now, there is only ever one note rendered at a time on the screen
    note = &initalNote;

    // check if key is pressed
    if (IsKeyPressed(key.code)) {
      key.isActive = true;

      float dr = key.radius - note->radius;
      bool isNoteInsideKey = fabs(key.pos.x - note->pos.x) <= dr &&
                             fabs(key.pos.y - note->pos.y) <= dr;

      if (isNoteInsideKey) {
        note->isHit = true;
        key.color = note->color;
        score++;
      } else {
        key.color = PURPLE;
      }
    }

    if (IsKeyReleased(key.code) && key.isActive) {
      key.isActive = false;
      key.color = keyColorUnpressed;
    }

    note->distanceTravelled += note->speed * delta;
    float t = note->distanceTravelled / note->pathLength;
    float newPosX = bezierLinear(note->initPos.x, key.pos.x, t);
    float newPosY = bezierLinear(note->initPos.y, key.pos.y, t);

    if (note->isHit || newPosY >= screenHeight + note->radius) {
      Vector2 newInitPos = {
          (float)GetRandomValue(0, screenWidth),
          0,
      };
      float newSpeed = (float)GetRandomValue(200, 600);
      float newPathLength =
          sqrtf(powf(key.pos.x - newInitPos.x, 2) + powf(key.pos.y, 2));
      Color newColor = colors[++currColor % COLORS_SZ];

      // change note
      note->speed = newSpeed;
      note->pathLength = newPathLength;
      note->isHit = false;
      note->distanceTravelled = 0.0;
      note->color = newColor;
      note->initPos = newInitPos;

      newPosX = newInitPos.x;
      newPosY = newInitPos.y;
    }

    note->pos.y = newPosY;
    note->pos.x = newPosX;

    /**
     * Draw
     */
    BeginDrawing();

    ClearBackground(SKYBLUE);

    // Draw one key
    DrawCircleV(key.pos, key.radius, key.color);

    // Draw one note
    DrawCircleV(note->pos, note->radius, note->color);

    // Draw Score
    sprintf(scoreBuf, "Score: %d", score);
    DrawText(scoreBuf, 0, 0, 50, WHITE);

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
