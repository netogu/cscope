#ifndef GRID_H
#define GRID_H

#include <stdlib.h>

#define GRID_DIVISIONS 10

typedef struct {
  float x, y, z;
} GridVertex;

int grid_init();
int grid_deinit();
int grid_draw(void *window);

#endif
