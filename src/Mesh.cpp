#include "Mesh.hpp"
#include "Shader.hpp"

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices) {
  index_count = static_cast<unsigned int>(indices.size());
  model = glm::mat4(1.0f);

  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);
  glGenBuffers(1, &EBO);

  glBindVertexArray(VAO);

  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
  glEnableVertexAttribArray(0);

  glBindVertexArray(0);
}

Mesh::~Mesh() {
  glDeleteVertexArrays(1, &VAO);
  glDeleteBuffers(1, &VBO);
  glDeleteBuffers(1, &EBO);
}


void Mesh::translate_x(float x) {
  model = glm::translate(model, glm::vec3(x, 0.0f, 0.0f));
}

void Mesh::translate_y(float y) {
  model = glm::translate(model, glm::vec3(0.0f, y, 0.0f));
}

void Mesh::translate_z(float z) {
  model = glm::translate(model, glm::vec3(0.0f, 0.0f, z));
}

void Mesh::translate(glm::vec3 offset) {
  model = glm::translate(model, offset);
}

void Mesh::rotate_x(float angle) {
  rotate(angle, glm::vec3(1.0f, 0.0f, 0.0f));
}

void Mesh::rotate_y(float angle) {
  rotate(angle, glm::vec3(0.0f, 1.0f, 0.0f));
}

void Mesh::rotate_z(float angle) {
  rotate(angle, glm::vec3(0.0f, 0.0f, 1.0f));
}

void Mesh::rotate(float angle, glm::vec3 axis) {
  model = glm::rotate(model, glm::radians(angle), axis);
}

void Mesh::scale_x(float x) {
  model = glm::scale(model, glm::vec3(x, 1.0f, 1.0f));
}

void Mesh::scale_y(float y) {
  model = glm::scale(model, glm::vec3(1.0f, y, 1.0f));
}

void Mesh::scale_z(float z) {
  model = glm::scale(model, glm::vec3(1.0f, 1.0f, z));
}

void Mesh::scale(glm::vec3 s) {
  model = glm::scale(model, s);
}

void Mesh::draw() const {
  glBindVertexArray(VAO);
  glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_INT, 0);
  glBindVertexArray(0);
}
