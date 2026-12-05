#include "Camera.hpp"

Camera::Camera(glm::vec3 start_pos, float start_yaw, float start_pitch, float start_fov, float start_aspect) {
    position = start_pos;
    yaw = start_yaw;
    pitch = start_pitch;
    fov = start_fov;
    aspect = start_aspect;
    speed = 0.025f;
    turn_speed = 0.75f;
  }

glm::vec3 Camera::get_front() const {
  const float yaw_rad   = glm::radians(yaw);
  const float pitch_rad = glm::radians(pitch);

  glm::vec3 front;
  front.x = cos(yaw_rad) * cos(pitch_rad);
  front.y = sin(pitch_rad);
  front.z = sin(yaw_rad) * cos(pitch_rad);

  return front;
}

glm::vec3 Camera::get_right() const {
  return glm::normalize(glm::cross(get_front(), glm::vec3(0.0f, 1.0f, 0.0f)));
}

glm::vec3 Camera::get_up() const {
  return glm::vec3(0.0f, 1.0f, 0.0f);
}

glm::mat4 Camera::get_view_matrix() const {
  return glm::lookAt(position, position + get_front(), get_up());
}

glm::mat4 Camera::get_projection_matrix() const {
  return glm::perspective(glm::radians(fov), aspect, 0.1f, 100.0f);
}

float Camera::get_aspect_from_framebuffer_size (int framebuf_width, int framebuf_height) const {
  if (framebuf_height <= 0) {
    return 1.0f;
  }
  return static_cast<float>(framebuf_width) / static_cast<float>(framebuf_height);
}

void Camera::process_keyboard(GLFWwindow* window) {
  if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
    yaw -= turn_speed;
  }

  if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
    yaw += turn_speed;
  }

  if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
    pitch += turn_speed;
  }

  if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
    pitch -= turn_speed;
  }

  if (pitch > 89.0f) {
    pitch = 89.0f;
  }

  if (pitch < -89.0f) {
    pitch = -89.0f;
  }

  glm::vec3 front = get_front();
  glm::vec3 right = get_right();

  if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
    position -= right * speed;
  }

  if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
    position += right * speed;
  }

  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
    position += front * speed;
  }

  if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
    position -= front * speed;
  }

  if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
    speed = 0.050f;
  } else {
    speed = 0.025f;
  }
}