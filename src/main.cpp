#include "Shader.hpp"
#include "Mesh.hpp"
#include "Camera.hpp"
#include "Primitive.hpp"

const float ORBIT_RADIUS = 5.0f;
const float ORBIT_SPEED = 0.5f;
const glm::vec3 ORBIT_CENTER = glm::vec3(0.0f, 0.0f, -5.0f);

int main(void) {
  if (!glfwInit()) {
    std::cerr << "Failed to init GLFW" << std::endl;
    return -1;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow* window = glfwCreateWindow(800, 600, "VortexEngine", nullptr, nullptr);

  if (!window) {
    std::cerr << "[ERROR] Failed to create window" << std::endl;
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cerr << "[ERROR] Failed to init GLAD" << std::endl;
    return -1;
  }

  std::cout << "Use [WASD] to move forward, left, backward, right" << std::endl
            << "and arrows to yaw and pitch"                       << std::endl;


  glEnable(GL_DEPTH_TEST);

  auto shader = std::make_unique<Shader>("assets/shaders/shader.vert", "assets/shaders/shader.frag");
  auto edge_shader = std::make_unique<Shader>("assets/shaders/shader.vert", "assets/shaders/edge.frag");
  
  Camera camera(glm::vec3(0.0f, 0.0f, 10.0f), -90.0f, 0.0f, 45.0f, 800.0f / 600.0f);

  auto sphere = Primitive::sphere();

  float last_frame = 0.0f;
  float current_angle = 0.0f;

  while (!glfwWindowShouldClose(window)) {
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    camera.aspect = camera.get_aspect_from_framebuffer_size(width, height);
    camera.process_keyboard(window);

    auto view = camera.get_view_matrix();
    auto projection = camera.get_projection_matrix();

    float current_frame = glfwGetTime();
    float dt = current_frame - last_frame;
    last_frame = current_frame;

    current_angle += ORBIT_SPEED * dt;

    float sphere_x = ORBIT_CENTER.x + ORBIT_RADIUS * cos(current_angle);
    float sphere_z = ORBIT_CENTER.z + ORBIT_RADIUS * sin(current_angle);

    glm::mat4 sphere_model = glm::translate(glm::mat4(1.0f), glm::vec3(sphere_x, ORBIT_CENTER.y, sphere_z));
    sphere->model = sphere_model;
    glm::mat4 mvp = projection * view * sphere->model;

    shader->use();
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    shader->set_mat4("mvp", mvp);
    sphere->draw();

    edge_shader->use();
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    edge_shader->set_mat4("mvp", mvp);
    sphere->draw();

    // reset
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();
  return 0;
}