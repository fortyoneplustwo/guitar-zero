#include <math.h>
#include <raylib.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define COLORS_SZ 2
#define SCORE_SZ 1024

typedef struct String {
  Vector2 startPos;
  Vector2 endPos;
} String;

typedef struct Note {
  Vector2 initPos;
  Vector2 prevPos;
  Vector2 controlPoint;
  Vector2 pos;
  float radius;
  float speed;
  Color color;
  bool isHit;
  float pathLength;
  float distanceTravelled;
  float lifetime;
  float timeToTarget;
} Note;

typedef struct Key {
  Vector2 pos;
  float radius;
  Color color;
  bool isActive;
  int code;
} Key;

typedef struct Particle {
  Vector2 position;
  Vector2 velocity;
  float radius;
  Color color;
  float lifeTime;
  bool alive;
} Particle;

typedef struct ParticleBuffer {
  size_t len;
  Particle buffer[16];
} ParticleBuffer;

// Bezier curves
float bezierLinear(float p0, float p1, float t) {
  return (1.0f - t) * p0 + t * p1;
}
float bezierQuad(float p0, float p1, float p2, float t) {
  return (powf(1.0f - t, 2.0f) * p0) + (2.0f * (1 - t) * t * p1) +
         (powf(t, 2.0f) * p2);
}

// particle functions declaration
static void FillParticleBuffer(ParticleBuffer *buf, Vector2 emitterPos,
                               float emitterRadius, Color color,
                               Vector2 prevPos, Vector2 currPos);
static void UpdateParticles(ParticleBuffer *buf, int screenWidth,
                            int screenHeight);
static void UpdateParticleBuffer(ParticleBuffer *buf);
static void DrawParticles(ParticleBuffer *buf);
static Vector2 GetRandomControlPoint(float screenWidth, Vector2 position);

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
             .prevPos = {0.0f, 0.0f},
             .controlPoint = GetRandomControlPoint(screenWidth, initialPos),
             .lifetime = 0.0,
             .timeToTarget = (float)GetRandomValue(1, 2),
             .color = colors[0]};

  // particles
  ParticleBuffer particleBuf = {
      .len = 4,
  };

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

    // update lifetime
    note->lifetime += delta;

    // check if key is pressed
    if (IsKeyPressed(key.code)) {
      key.isActive = true;

      float dr = key.radius - note->radius;
      bool isNoteInsideKey = fabs(key.pos.x - note->pos.x) <= dr &&
                             fabs(key.pos.y - note->pos.y) <= dr;

      if (isNoteInsideKey) {
        // Make particles
        FillParticleBuffer(&particleBuf, key.pos, key.radius, note->color,
                           note->prevPos, note->pos);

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

    float t = note->lifetime / note->timeToTarget;
    float newPosX =
        bezierQuad(note->initPos.x, note->controlPoint.x, key.pos.x, t);
    float newPosY =
        bezierQuad(note->initPos.y, note->controlPoint.y, key.pos.y, t);

    if (note->isHit || newPosY >= screenHeight + note->radius ||
        newPosY <= 0 - note->radius || newPosX >= screenWidth + note->radius ||
        newPosX <= 0 - note->radius) {
      Vector2 newInitPos = {
          (float)GetRandomValue(0, screenWidth),
          0,
      };
      float newSpeed = (float)GetRandomValue(200, 600);
      float newPathLength =
          sqrtf(powf(key.pos.x - newInitPos.x, 2) + powf(key.pos.y, 2));
      Color newColor = colors[++currColor % COLORS_SZ];
      Vector2 newControlPoint = GetRandomControlPoint(screenWidth, newInitPos);

      // change note properties
      note->speed = newSpeed;
      note->pathLength = newPathLength;
      note->isHit = false;
      note->distanceTravelled = 0.0;
      note->color = newColor;
      note->initPos = newInitPos;
      note->prevPos = (Vector2){0.0f, 0.0f};
      note->controlPoint = newControlPoint;
      note->lifetime = 0.0f;
      note->timeToTarget = (float)GetRandomValue(1, 2);

      newPosX = newInitPos.x;
      newPosY = newInitPos.y;
    }

    note->prevPos = note->pos;
    note->pos.y = newPosY;
    note->pos.x = newPosX;

    // update particles
    UpdateParticles(&particleBuf, screenWidth, screenHeight);
    UpdateParticleBuffer(&particleBuf);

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

    // Draw particles
    DrawParticles(&particleBuf);

    EndDrawing();
  }

  CloseWindow();
  return 0;
}

static void FillParticleBuffer(ParticleBuffer *buf, Vector2 emitterPos,
                               float emitterRadius, Color color,
                               Vector2 prevPos, Vector2 currPos) {
  float dx = prevPos.x / currPos.x;
  float dy = prevPos.y / currPos.y;
  float noteSpeed = sqrtf(powf(dx, 2.0f) + powf(dy, 2.0f));

  buf->len = GetRandomValue(3, 5 * noteSpeed);

  for (size_t i = 0; i < buf->len; i++) {
    Particle *curr_particle = &buf->buffer[i];

    float angle = (float)GetRandomValue(0, 359);
    angle = angle * DEG2RAD;
    float r = 1.5f * emitterRadius;
    float speed = 2.0f;

    *curr_particle = (Particle){
        .radius = 3.0,
        .position =
            (Vector2){
                .x = emitterPos.x + (r * cosf(angle)),
                .y = emitterPos.y + (r * sinf(angle)),
            },
        .alive = true,
        .color = color,
        .lifeTime = 0.0f,
        .velocity =
            (Vector2){
                .x = speed * cosf(angle),
                .y = speed * sinf(angle),
            },
    };
  }
}

static void UpdateParticles(ParticleBuffer *buf, int screenWidth,
                            int screenHeight) {
  float gravity = 0.05f;
  for (size_t i = 0; i < buf->len; i++) {
    Particle *p = &buf->buffer[i];

    // Update particle life and positions
    p->lifeTime += 1.0 / 60.0;
    p->position.x += p->velocity.x;
    p->velocity.y += gravity;
    p->position.y += p->velocity.y;

    // Disable when out of screen
    Vector2 center = (Vector2){p->position.x, p->position.y};
    float radius = p->radius;

    if ((center.x < -radius) || (center.x > (screenWidth + radius)) ||
        (center.y < -radius) || (center.y > (screenHeight + radius))) {
      p->alive = false;
    }
  }
}

static void UpdateParticleBuffer(ParticleBuffer *buf) {
  for (size_t i = 0; i < buf->len; i++) {
    if (buf->buffer[i].alive) {
      return;
    }
  }

  buf->len = 0;
}

static void DrawParticles(ParticleBuffer *buf) {
  for (size_t i = 0; i < buf->len; i++) {
    Particle *p = &buf->buffer[i];
    if (p->alive) {
      DrawCircleV(p->position, p->radius, p->color);
    }
  }
}

static Vector2 GetRandomControlPoint(float screenWidth, Vector2 pos) {
  // find quadrant range of angle
  float dir;
  float midpoint = screenWidth / 2.0f;
  if (pos.x > midpoint) {
    dir = 1.0f;
  } else if (pos.x < midpoint) {
    dir = -1.0f;
  } else {
    dir = 0.0f;
  }
  // pick random angle from 0 to pi
  float angle;
  if (dir > 0.0f) {
    // angle = GetRandomValue(180 - 20, 90 + 20);
    angle = 180;
  } else if (dir < 0.0f) {
    // angle = GetRandomValue(20, 90 - 20);
    angle = 0;
  } else {
    angle = 90;
  }
  angle *= DEG2RAD;

  // pick a radius length
  float distFromMidpoint = fabsf(midpoint - pos.x);
  float r = distFromMidpoint / 2.0f;

  // calculate control point
  Vector2 cp = {pos.x + r * cosf(angle), pos.y + r * sin(angle)};
  printf("dir: %d, control point: (%f, %f)\n", dir, cp.x, cp.y);
  return cp;
}
