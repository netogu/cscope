#include "shaderloader.h"
#include <stdio.h>
#include <stdlib.h>

static char *read_file_to_str(const char *path) {
  FILE *file = fopen(path, "rb");
  if (!file) {
    fprintf(stderr, "Failed to open %s. Check path\n", path);
    return NULL;
  }

  // Find file size
  fseek(file, 0, SEEK_END);
  long length = ftell(file);
  fseek(file, 0, SEEK_SET);

  // Allocate Memory
  char *buffer = (char *)malloc(length + 1); // +1 for EOL char
  if (buffer) {
    fread(buffer, 1, length, file);
    buffer[length] = '\0';
  }
  fclose(file);
  return buffer;
}

static int check_shader_compilation(const GLuint shader) {

  GLint result;
  GLsizei info_log_length;

  glGetShaderiv(shader, GL_COMPILE_STATUS, &result);
  glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &info_log_length);

  if (info_log_length > 0) {
    char *error_msg = (char *)malloc(info_log_length + 1);
    glGetShaderInfoLog(shader, info_log_length, NULL, error_msg);
    fprintf(stderr, "%s\n", error_msg);
    free(error_msg);
    return -1;
  }
  return 0;
}

static int check_program_compilation(const GLuint program) {

  GLint result;
  GLsizei info_log_length;

  glGetProgramiv(program, GL_COMPILE_STATUS, &result);
  glGetProgramiv(program, GL_INFO_LOG_LENGTH, &info_log_length);

  if (info_log_length > 0) {
    char *error_msg = (char *)malloc(info_log_length + 1);
    glGetShaderInfoLog(program, info_log_length, NULL, error_msg);
    fprintf(stderr, "%s\n", error_msg);
    free(error_msg);
    return -1;
  }
  return 0;
}

GLuint load_shaders(const char *vertex_file_path,
                    const char *fragment_file_path) {
  // Create the shaders
  GLuint vertex_shader_id = glCreateShader(GL_VERTEX_SHADER);
  GLuint fragment_shader_id = glCreateShader(GL_FRAGMENT_SHADER);

  // read from file
  char *vertex_shader_code = read_file_to_str(vertex_file_path);
  char *fragment_shader_code = read_file_to_str(fragment_file_path);

  if (vertex_shader_code == NULL || fragment_shader_code == NULL) {
    fprintf(stderr, "Failed to load shader code\n");
    exit(EXIT_FAILURE);
  }

  // Compile shaders

  printf("Compiling shader : %s\n", vertex_file_path);
  glShaderSource(vertex_shader_id, 1, (const char **)&vertex_shader_code, NULL);
  glCompileShader(vertex_shader_id);

  // Check vertex shader
  if (!check_shader_compilation(vertex_shader_id)) {
    // do nothing
  }

  // Compile fragments
  printf("Compiling fragment : %s\n", fragment_file_path);
  glShaderSource(fragment_shader_id, 1, (const char **)&fragment_shader_code,
                 NULL);
  glCompileShader(fragment_shader_id);

  // Check vertex shader
  if (!check_shader_compilation(fragment_shader_id)) {
    // do nothing
  }

  // Link the program
  printf("Linking shader program\n");
  GLuint program_id = glCreateProgram();
  glAttachShader(program_id, vertex_shader_id);
  glAttachShader(program_id, fragment_shader_id);
  glLinkProgram(program_id);

  // check the program
  check_program_compilation(program_id);

  // Cleanup
  glDetachShader(program_id, vertex_shader_id);
  glDetachShader(program_id, fragment_shader_id);
  glDeleteShader(vertex_shader_id);
  glDeleteShader(fragment_shader_id);

  free(vertex_shader_code);
  free(fragment_shader_code);

  return program_id;
}
GLuint CreateProgramFromStrings(const char *vShaderCode,
                                const char *fShaderCode) {
  GLuint VertexShaderID = glCreateShader(GL_VERTEX_SHADER);
  GLuint FragmentShaderID = glCreateShader(GL_FRAGMENT_SHADER);

  // Compile Vertex Shader
  glShaderSource(VertexShaderID, 1, &vShaderCode, NULL);
  glCompileShader(VertexShaderID);
  // ... (Add your error checking code here) ...

  // Compile Fragment Shader
  glShaderSource(FragmentShaderID, 1, &fShaderCode, NULL);
  glCompileShader(FragmentShaderID);
  // ... (Add your error checking code here) ...

  GLuint ProgramID = glCreateProgram();
  glAttachShader(ProgramID, VertexShaderID);
  glAttachShader(ProgramID, FragmentShaderID);
  glLinkProgram(ProgramID);

  glDeleteShader(VertexShaderID);
  glDeleteShader(FragmentShaderID);

  return ProgramID;
}
