#include <sys/types.h>
#define GLFW_INCLUDE_NONE
#include "auFontRenderer.h"
#include <GLFW/glfw3.h>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <glad.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <iostream>
#include <sstream>
#include <string>

void framebuffer_size_callback(GLFWwindow *window, int width, int height);

int main(int, char **argv) {

  // Before openGL
  std::ifstream input("/home/aurel/Downloads/asu.tsv");
  std::string line;

  if (!input) {
    std::cerr << "Could not open file\n";
    return 1;
  }

  while (std::getline(input, line)) {
    if (line.empty())
      continue;

    if (line[0] == '#')
      continue;

    if (line.rfind("<?xml", 0) == 0 || line.rfind("<VOTABLE", 0) == 0) {
      std::cerr << "File is VOTable XML, not TSV\n";
      return 1;
    }

    std::istringstream header(line);
    std::string columnName;
    int index = 0;

    while (std::getline(header, columnName, '\t'))
      std::cout << index++ << ": " << columnName << '\n';

    break;
  }
  // End of init

  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
  glfwWindowHint(GLFW_FLOATING, GL_TRUE);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow *window = glfwCreateWindow(800, 600, "Cosmos", NULL, NULL);
  if (window == NULL) {
    std::cout << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);
  glfwSwapInterval(0);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }

  glViewport(0, 0, 800, 600);

  // ImGui init (after GL context + GLAD)
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGui::StyleColorsDark();
  ImGui_ImplGlfw_InitForOpenGL(window, true);
  ImGui_ImplOpenGL3_Init("#version 460 core");

  double fpsTimer = glfwGetTime();
  int frameCount = 0;
  float fps = 0.0f;

  const auto shader_directory =
      std::filesystem::absolute(argv[0]).parent_path() / "ressources";
  auFontRenderer font(window, {0, 0}, 24, {1, 1, 1}, shader_directory.string());
  font.loadFont();

  std::string fpsText = "0";

  while (!glfwWindowShouldClose(window)) {
    glfwPollEvents();

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    frameCount++;
    double currentTime = glfwGetTime();
    double elapsed = currentTime - fpsTimer;
    if (elapsed >= 1.0) {
      fps = static_cast<float>(frameCount / elapsed);
      fpsText = std::to_string(static_cast<int>(std::lround(fps)));
      frameCount = 0;
      fpsTimer = currentTime;
    }

    font.auDraw(fpsText);

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGui::Begin("FPS");
    ImGui::Text("%s", fpsText.c_str());
    ImGui::End();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(window);
  }

  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();

  glfwTerminate();
  return 0;
}
