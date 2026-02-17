#include "grid.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>

#include "shaderloader.h"

static GLuint gridVAO;
static GLuint gridVBO;
static GLuint gridProgram;
static int grid_vertex_count;

int grid_init() {

  // GridVertex *grid_data;
  // grid_vertex_count = grid_generate(&grid_data);

  float vertices[] = {// Pos          // TexCoords (The 'Tex' we discussed)
                      -1.0f, 1.0f, 0.0f, 1.0f,  -1.0f, -1.0f,
                      0.0f,  0.0f, 1.0f, -1.0f, 1.0f,  0.0f,

                      -1.0f, 1.0f, 0.0f, 1.0f,  1.0f,  -1.0f,
                      1.0f,  0.0f, 1.0f, 1.0f,  1.0f,  1.0f};

  glGenVertexArrays(1, &gridVAO);
  glGenBuffers(1, &gridVBO);
  glBindVertexArray(gridVAO);
  glBindBuffer(GL_ARRAY_BUFFER, gridVBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  // Attribute 0: Position (x, y)
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  // Attribute 1: TexCoords (u, v)
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));
  glEnableVertexAttribArray(1);

  gridProgram = load_shaders("src/shaders/grid.vert", "src/shaders/grid.frag");

  return 0;
}

int grid_draw(void *window) {
  if (window == NULL) {
    return -1;
  }
  GLFWwindow *w = (GLFWwindow *)window;
  int width, height;
  glfwGetFramebufferSize(w, &width, &height);

  glUseProgram(gridProgram);
  GLint resLoc = glGetUniformLocation(gridProgram, "u_resolution");

  glUniform2f(resLoc, (float)width, (float)height);
  glBindVertexArray(gridVAO);

  glDrawArrays(GL_TRIANGLES, 0, 6);

  return 0;
}
