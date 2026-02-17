#ifndef TRACE_H
#define TRACE_H

#include <stdio.h>
#include <stdlib.h>

#define MAX_SAMPLES 1000

typedef struct {
  float x, y;
} TracePoint;

int trace_init();
int trace_deinit();
int trace_draw();



void trace_update_data(float time_offset);
#endif // TRACE_H
