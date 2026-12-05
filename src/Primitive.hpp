#pragma once

#include "Mesh.hpp"
#include <memory>
#include <cmath>
#include <numbers>

class Primitive {
public:
  static std::unique_ptr<Mesh> cube(float size = 1.0f);
  static std::unique_ptr<Mesh> triangle(float size = 1.0f);
  static std::unique_ptr<Mesh> sphere(float radius = 1.0f, int sectors = 32, int stacks = 16);
};