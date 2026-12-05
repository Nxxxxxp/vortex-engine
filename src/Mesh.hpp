#pragma once

#include <glm/gtc/matrix_transform.hpp>
#include <glm/glm.hpp>
#include <vector>

struct Vertex {
  glm::vec3 position;

  Vertex(float x, float y, float z) : position(x, y, z) {}

  Vertex(glm::vec3 pos) : position(pos) {}
};

class Mesh {
public:
  glm::mat4 model;

  Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
  ~Mesh();

  void translate_x(float x);
  void translate_y(float y);
  void translate_z(float z);
  void translate(glm::vec3 offset);

  void rotate_x(float angle);
  void rotate_y(float angle);
  void rotate_z(float angle);
  void rotate(float angle, glm::vec3 axis);

  void scale_x(float x);
  void scale_y(float y);
  void scale_z(float z);
  void scale(glm::vec3 s);

  void draw() const;

private:
  unsigned int VAO, VBO, EBO;
  unsigned int index_count;
};