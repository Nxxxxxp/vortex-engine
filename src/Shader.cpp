#include "Shader.hpp"

Shader::Shader(const char* vertex_path, const char* fragment_path) {
  unsigned int vertex = compile_shader(GL_VERTEX_SHADER, vertex_path);
  unsigned int fragment = compile_shader(GL_FRAGMENT_SHADER, fragment_path);

  unsigned int prog = glCreateProgram();
  glAttachShader(prog, vertex);
  glAttachShader(prog, fragment);
  glLinkProgram(prog);

  int success;
  glGetProgramiv(prog, GL_LINK_STATUS, &success);

  if (!success) {
    char log[BUF_SIZE];
    glGetProgramInfoLog(prog, BUF_SIZE * 2, nullptr, log);
    std::cerr << "[ERROR] Failed to link program\n" << log << std::endl;
  }

  ID = prog;
  glDeleteShader(vertex);
  glDeleteShader(fragment);
}

Shader::~Shader() {
  glDeleteProgram(ID);
}

void Shader::use() const {
  glUseProgram(ID);
}

void Shader::set_mat4(const std::string& name, const glm::mat4& matrix) {
  if (uniform_locations.find(name) == uniform_locations.end()) {
    uniform_locations[name] = glGetUniformLocation(ID, name.c_str());
  }

  glUniformMatrix4fv(uniform_locations[name], 1, GL_FALSE, &matrix[0][0]);
}

std::string Shader::load_source(const char* file_path) const {
  std::string content = "";
  std::ifstream file(file_path);

  if (!file.is_open()) {
    std::cerr << "[ERROR] Failed to load shader source: " << file_path << std::endl;
    return "";
  }

  std::stringstream buffer;
  buffer << file.rdbuf();
  content = buffer.str();

  return content;
}

unsigned int Shader::compile_shader(unsigned int type, const char* file_path) {
  std::string src = load_source(file_path);
  const char* src_ptr = src.c_str();

  unsigned int shader = glCreateShader(type);
  glShaderSource(shader, 1, &src_ptr, nullptr);
  glCompileShader(shader);

  int success;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

  if (!success) {
    char log[BUF_SIZE];
    glGetShaderInfoLog(shader, BUF_SIZE * 2, nullptr, log);
    std::cerr << "[ERROR] Failed to compile shader\n" << log << std::endl;
  }

  return shader;
}