#include "Mesh.hpp"
#include "Primitive.hpp"

std::unique_ptr<Mesh> Primitive::cube(float size) {
  float s = size / 2.0f;

  std::vector<Vertex> vertices = {
    {-s, -s,  s}, {s, -s,  s}, {s,  s,  s}, {-s,  s,  s},
    {-s, -s, -s}, {s, -s, -s}, {s,  s, -s}, {-s,  s, -s}
  };

  std::vector<unsigned int> indices = {
    0, 1, 2, 2, 3, 0,
    4, 5, 6, 6, 7, 4,
    3, 2, 6, 6, 7, 3,
    0, 4, 7, 7, 5, 1,
    0, 3, 7, 7, 4, 0,
    1, 5, 6, 6, 2, 1
  };

  return std::make_unique<Mesh>(vertices, indices);
}

std::unique_ptr<Mesh> Primitive::triangle(float size) {
  float s = size / 2.0f;

  std::vector<Vertex> vertices = {
    { 0.0f, s, 0.0f },
    { -s,  -s, 0.0f },
    { s,   -s, 0.0f }
  };

  std::vector<unsigned int> indices = { 0, 1, 2 };

  return std::make_unique<Mesh>(vertices, indices);
}

std::unique_ptr<Mesh> Primitive::sphere(float radius , int sectors, int stacks) {
  std::vector<Vertex> vertices;
  std::vector<unsigned int> indices;

  for (int i = 0; i <= stacks; ++i) {
    float phi = (std::numbers::pi * i) / stacks;
    for (int j = 0; j <= sectors; ++j) {
      float theta = (2.0f * std::numbers::pi * j) / sectors;

      float x = radius * sin(phi) * cos(theta);
      float y = radius * cos(phi);
      float z = radius * sin(phi) * sin(theta);

      vertices.push_back(Vertex(x, y, z));
    }
  }

  for (int i = 0; i < stacks; ++i) {
    for (int j = 0; j < sectors; ++j) {
      int first = i * (sectors + 1) + j;
      int second = first + sectors + 1;

      indices.push_back(first);
      indices.push_back(second);
      indices.push_back(first + 1);

      indices.push_back(second);
      indices.push_back(second + 1);
      indices.push_back(first + 1);
    }
  }

  return std::make_unique<Mesh>(vertices, indices);
}
