#pragma once

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
  glm::vec3 position;
  float yaw;
  float pitch;
  float fov;
  float aspect;
  float speed;
  float turn_speed;

  Camera(glm::vec3 start_pos, float start_yaw, float start_pitch, float start_fov, float start_aspect);

  glm::vec3 get_front() const;
  glm::vec3 get_right() const;
  glm::vec3 get_up() const;
  glm::mat4 get_view_matrix() const;
  glm::mat4 get_projection_matrix() const;
  float get_aspect_from_framebuffer_size (int framebuf_width, int framebuf_height) const;
  
  void process_keyboard(GLFWwindow* window);
};