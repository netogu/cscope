#ifndef SHADERLOADER_H
#define SHADERLOADER_H

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>

#include <stdio.h>
#include <stdlib.h>
#

GLuint load_shaders(const char *vertex_file_path,
                    const char *fragment_file_path);
GLuint CreateProgramFromStrings(const char *vShaderCode,
                                const char *fShaderCode);
#endif
