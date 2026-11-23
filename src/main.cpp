#include <filesystem>
#include <fstream>
#include <optional>

#include "common/logging.hpp"
#include "common/utils.hpp"
#include "graphics/imgui.hpp"
#include "graphics/opengl.hpp"
#include "graphics/image.hpp"
#include "voxel_grapher.hpp"

#ifdef __APPLE__
#error "Mac OS is not suported."
#endif

constexpr int defaultWidth = 800;
constexpr int defaultHeight = 800;

std::optional<VoxelGrapher> voxelGrapher;

void framebufferSizeCallback(GLFWwindow* window, int newWidth, int newHeight) {
  if (voxelGrapher.has_value())
    voxelGrapher.value().windowResize(newWidth, newHeight);
}

void mouseCallback(GLFWwindow* window, double xpos, double ypos) {
  if (voxelGrapher.has_value()) voxelGrapher.value().mouse(xpos, ypos);
}

void scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
  if (voxelGrapher.has_value()) voxelGrapher.value().scroll(xoffset, yoffset);
}

int main() {
  try {
    // Check folders and files

    checkFolder("./data", true);
    checkFolder("./data/logs", false);

#ifdef __linux__
    makeLog(LogType::INFO, "System: Linux.");
#endif

#ifdef __APPLE__
    makeLog(LogType::INFO, "System: MacOS.");
#endif

    makeLog(LogType::INFO, "Checking the files.");

    checkFolder("./data/shaders", true);
    checkFolder("./data/icons", true);

    checkFolder("./data/saves", false);
    checkFolder("./data/screenshots", false);

    checkFile("./data/shaders/render.vert");
    checkFile("./data/shaders/render.frag");
    checkFile("./data/shaders/display.vert");
    checkFile("./data/shaders/display.frag");

    checkFile("./data/icons/icon-512.png");
    checkFile("./data/icons/icon-256.png");
    checkFile("./data/icons/icon-128.png");
    checkFile("./data/icons/icon.ico");

    // Setup stb lib
    //stbi_set_flip_vertically_on_load(true);
    stbi_flip_vertically_on_write(true);

    // Glfw init
    makeLog(LogType::INFO, "Intitializing GLFW.");

    glfwInit();

    // Glfw setup

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_FOCUSED, GLFW_FALSE);
    glfwWindowHintString(GLFW_WAYLAND_APP_ID,
                         "cc.stanislavyatskiv.voxel-grapher");

// Some apple magic (as always)
#if __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

#ifdef __linux__
    if (std::filesystem::exists("./data/x11")) {
      makeLog(LogType::INFO, "Platform: X11.");
      glfwWindowHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
    }
#endif

    // Creating window
    GLFWwindow* window = glfwCreateWindow(defaultWidth, defaultHeight,
                                          "Voxel Grapher", nullptr, nullptr);

    if (!window) return 1;

    // GLFW Settings
    glfwMakeContextCurrent(window);

    glfwSwapInterval(1);

    // Callbacks
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetCursorPosCallback(window, mouseCallback);
    glfwSetScrollCallback(window, scrollCallback);

    // Window icon
    GLFWimage windowIcon[3];
    int nrChannels;

    windowIcon[0].pixels =
        stbi_load("./data/icons/icon-512.png", &(windowIcon[0].width),
                  &(windowIcon[0].height), &nrChannels, 0);

    windowIcon[1].pixels =
        stbi_load("./data/icons/icon-256.png", &(windowIcon[1].width),
                  &(windowIcon[1].height), &nrChannels, 0);

    windowIcon[2].pixels =
        stbi_load("./data/icons/icon-128.png", &(windowIcon[2].width),
                  &(windowIcon[2].height), &nrChannels, 0);

    glfwSetWindowIcon(window, 3, windowIcon);

    stbi_image_free(windowIcon[0].pixels);
    stbi_image_free(windowIcon[1].pixels);
    stbi_image_free(windowIcon[2].pixels);

    // Loading opengl
    makeLog(LogType::INFO, "Initializing OpenGL.");

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return 1;

    // Opengl setup
    glViewport(0, 0, 800, 800);

    // Enable show triangles
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    // Enable transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Setup imgui

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGui::GetIO().IniFilename = "./data/imgui.ini";

    if (std::filesystem::exists("./data/theme-light"))
      ImGui::StyleColorsLight();
    else if (std::filesystem::exists("./data/theme-dark"))
      ImGui::StyleColorsDark();
    else if (std::filesystem::exists("./data/theme-classic"))
      ImGui::StyleColorsClassic();
    else {
      ImGui::StyleColorsClassic();
      std::ignore = std::ofstream("./data/theme-classic");
    }

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330 core");

    // Run the program
    makeLog(LogType::INFO, "Starting the program.");

    voxelGrapher.emplace(window, defaultWidth, defaultHeight);
    voxelGrapher.value().run();

    // Turn off
    makeLog(LogType::INFO, "Turning off the program.");

    ImGui::SaveIniSettingsToDisk(ImGui::GetIO().IniFilename);

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();

    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
  } catch (const std::exception& e) {
    writeLog();
    return 1;
  } catch (...) {
    writeLog();
    return 1;
  }

  return 0;
}

#ifdef _WIN32
#include <windows.h>
int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                     LPSTR lpCmdLine, int nCmdShow) {
  makeLog(LogType::INFO, "System: Windows.");

  return main();
}
#endif