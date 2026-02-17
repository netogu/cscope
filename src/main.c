#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>

#include "display.h"
#include "trace.h"
#include <stdio.h>
#include <stdlib.h>

#define CSCOPE_VERSION_MAJOR 1
#define CSCOPE_VERSION_MINOR 0

int main(int argc, char *argv[]) {
  printf("CSCOPE VERSION:%d.%d\n", CSCOPE_VERSION_MAJOR, CSCOPE_VERSION_MINOR);

  GLFWwindow *window = (GLFWwindow *)display_init();

  if (window == NULL) {
    fprintf(stderr, "Failed to create display window\n");
    exit(EXIT_FAILURE);
  }

  float offset = 0.0f;
  // Main Loop
  while (!glfwWindowShouldClose(window)) {

    offset += 0.05f;
    trace_update_data(offset);
    display_draw(window);

    // Swap buffers and poll events
    glBindVertexArray(0);
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwDestroyWindow(window);
  glfwTerminate();

  return EXIT_SUCCESS;
}
