#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>

#define BUF_SIZE 512

class Shader {
public:
  unsigned int ID;

  Shader(const char* vertex_path, const char* fragment_path);
  ~Shader();

  void use() const;
  void set_mat4(const std::string& name, const glm::mat4& matrix);

private:
  std::unordered_map<std::string, int> uniform_locations;
  std::string load_source(const char* file_path) const;
  unsigned int compile_shader(unsigned int type, const char* file_path);
};