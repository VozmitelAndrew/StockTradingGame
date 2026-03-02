#pragma once
#include "GLFW/glfw3.h"


class App {
public:
    App();
    ~App();

    void Render();
private:
    GLFWwindow* window;
};
