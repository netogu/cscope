#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>

#include "shaderloader.h"
#include "trace.h"
#include <math.h>

static GLuint traceVAO, traceVBO;
static TracePoint trace_data[MAX_SAMPLES];
static int current_sample_count = 0;
static GLint traceProgram;

void trace_update_data(float time_offset) {
  current_sample_count = MAX_SAMPLES;
  for (int i = 0; i < MAX_SAMPLES; i++) {
    // Map i (0 to 999) to X (-1.0 to 1.0)
    float x = -1.0f + (2.0f * i / (float)(MAX_SAMPLES - 1));

    // Calculate Y (The signal)
    // Adjust 5.0f for frequency and 0.5f for amplitude
    float y = 0.5f * sinf((x * 5.0f) + time_offset * 0.1);

    trace_data[i].x = x;
    trace_data[i].y = y;
  }
}

int trace_init() {
  // 1. Define a simple full-screen quad (-1 to 1) with TexCoords (0 to 1)
  float vertices[] = {-1.0f, 1.0f, 0.0f, 1.0f,  -1.0f, -1.0f,
                      0.0f,  0.0f, 1.0f, -1.0f, 1.0f,  0.0f,

                      -1.0f, 1.0f, 0.0f, 1.0f,  1.0f,  -1.0f,
                      1.0f,  0.0f, 1.0f, 1.0f,  1.0f,  1.0f};

  glGenVertexArrays(1, &traceVAO);
  glGenBuffers(1, &traceVBO);

  glBindVertexArray(traceVAO);
  glBindBuffer(GL_ARRAY_BUFFER, traceVBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  // Position (Location 0)
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  // TexCoords (Location 1) - THIS IS REQUIRED for the fragment shader to know
  // where it is
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));
  glEnableVertexAttribArray(1);

  traceProgram =
      load_shaders("src/shaders/trace.vert", "src/shaders/trace.frag");

  return 0;
}

int trace_draw() {
  glUseProgram(traceProgram);

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA,
              GL_ONE); // GL_ONE creates a "light additive" glow effect

  // 1. Extract Y values into a temporary flat array for the shader
  float y_values[MAX_SAMPLES];
  for (int i = 0; i < current_sample_count; i++) {
    // We scale Y by 4.0 because our grid is 8 units high (-4 to 4)
    // Your sin wave is 0.5, so 0.5 * 4.0 = 2.0 divisions high
    y_values[i] = trace_data[i].y * 4.0f;
  }

  // 2. Pass the data to the shader
  GLint waveLoc = glGetUniformLocation(traceProgram, "u_waveData");
  glUniform1fv(waveLoc, current_sample_count, y_values);

  GLint countLoc = glGetUniformLocation(traceProgram, "u_sampleCount");
  glUniform1i(countLoc, current_sample_count);

  // 3. Draw using the SAME quad VAO you used for the grid
  // If you don't have access to the grid's VAO here, you'll need to
  // create a simple quad VAO specifically for the trace.
  glBindVertexArray(traceVAO);
  glDrawArrays(GL_TRIANGLES, 0, 6);

  glDisable(GL_BLEND);
  return 0;
}
