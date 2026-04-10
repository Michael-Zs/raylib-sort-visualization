#include <raylib.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 900
#define HEIGHT 800

int COUNT = 30;

typedef enum { STAY, SWAP, DONE } sortState;

int *numbers;

int max(int a, int b) {
  if (a > b) {
    return a;
  } else {
    return b;
  }
}

int min(int a, int b) {
  if (a < b) {
    return a;
  } else {
    return b;
  }
}

typedef struct {
  int in;
  int jn;
  sortState stat;
} sortPack;

void drawLine(int idx, int n, Color c) {
  int bar_height = (HEIGHT * 0.8 * n / COUNT);
  int y = HEIGHT * 0.9 - bar_height;
  int gap = (WIDTH / COUNT);
  int diff = max(1, gap * 0.1);
  int width = gap - diff;

  DrawRectangle(idx * gap, y, width, bar_height, c);
}

void drawBars(sortPack p) {
  for (int i = 0; i < COUNT; i++) {
    Color c = RAYWHITE;
    if (i == p.in || i == p.jn) {
      if (p.stat == STAY) {
        c = YELLOW;
      } else {
        c = GREEN;
      }
    }

    if (p.stat == DONE) {
      c = GREEN;
    }
    drawLine(i, numbers[i], c);
  }
}

void initNumbers() {
  srand(time(NULL));
  for (int i = 0; i < COUNT; i++) {
    numbers[i] = i + 1;
  }
  for (int i = 0; i < COUNT; i++) {
    int idx = rand() % COUNT;

    // Swap
    int tmp = numbers[i];
    numbers[i] = numbers[idx];
    numbers[idx] = tmp;
  }
}

void swap(int i, int j) {
  int tmp = numbers[i];
  numbers[i] = numbers[j];
  numbers[j] = tmp;
}

bool isSorted() {
  for (int i = 0; i < COUNT - 1; i++) {
    if (numbers[i] > numbers[i + 1]) {
      return false;
    }
  }
  return true;
}

// TODO: add cache, for skipping the ordered numbers( usually appears in the end
// first)
sortPack sort_step() {
  sortPack p;

  static int current_idx = 0;
  int current_number = numbers[current_idx];
  p.in = current_idx;
  p.stat = STAY;
  if (current_idx < COUNT - 1) {
    p.jn = current_idx + 1;
    int next_number = numbers[current_idx + 1];
    if (next_number < current_number) {
      swap(current_idx, current_idx + 1);
      p.stat = SWAP;
    }
    current_idx++;
  } else {
    p.jn = current_idx;
    current_idx = 0;
  }

  if (isSorted()) {
    p.stat = DONE;
  }

  return p;
}

sortPack sort_step_opt() {
  sortPack p;

  static int current_idx = 0;
  static int skip_pose = -1;
  if (skip_pose == -1) {
    skip_pose = COUNT - 2;
  }
  int current_number = numbers[current_idx];
  p.in = current_idx;
  p.stat = STAY;
  if (current_idx <= skip_pose) {
    p.jn = current_idx + 1;
    int next_number = numbers[current_idx + 1];
    if (next_number < current_number) {
      swap(current_idx, current_idx + 1);
      p.stat = SWAP;
    }
    current_idx++;
  } else {
    for (int i = skip_pose; i > 0; i--) {
      // NOTE: maybe there's a +1 problem
      if (numbers[i] > numbers[i + 1]) {
        break;
      }
      skip_pose = i;
    }
    p.jn = current_idx;
    current_idx = 0;
  }

  if (skip_pose == 1) {
    p.stat = DONE;
  }

  return p;
}

int main(int argc, char **argv) {

  if (argc == 2) {
    sscanf(argv[1], "%d", &COUNT);
  } else {
    printf("Usage: %s count\n", argv[0]);
    return 0;
  }

  numbers = malloc(sizeof(int) * COUNT);

  SetTraceLogLevel(10);
  InitWindow(WIDTH, HEIGHT, "sort visualizer");
  int fps = COUNT * COUNT / 10;
  SetTargetFPS(fps);
  initNumbers();

  while (!WindowShouldClose()) {
    ClearBackground(BLACK);
    BeginDrawing();
    // Draw something
    sortPack stat = sort_step_opt();
    drawBars(stat);

    char str[40];
    sprintf(str, "fps should be:%d", fps);
    DrawText(str, 10, 50, 30, RAYWHITE);
    DrawFPS(10, 10);
    EndDrawing();
    if (stat.stat == DONE) {
      break;
    }
  }

  sleep(1);
  CloseWindow();
}
