#pragma once
#include "GLFW/glfw3.h"
#include "DataParser.h"
#include "CurlWrapper.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include "implot.h"

#include <chrono>
#include <sstream>
#include <format>
#include <iostream>


class App {
public:
    App();
    ~App();

    void Render();
private:
    GLFWwindow* window;

    bool showInputWindow = true;
    bool showCandleWindow = false;

    char starting_date[64] = "2025-01-01";
    char ending_date[64]   = "2025-09-04";
    std::chrono::system_clock::time_point startingTP;
    std::chrono::system_clock::time_point endingTP;


    char symbol[64] = "AAPL";
    std::string symbolStr;

    void InputWindowHandler();
    void PlotWindow();

    void ParseInput();
    DataParser parser;
};
