#pragma once
#include "GLFW/glfw3.h"

#include "shared/data/Candle.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "GLFW/glfw3.h"
#include "implot.h"
#include "ClientController.h"

#include <chrono>
#include <sstream>
#include <format>
#include <iostream>

#include <thread>
#include <atomic>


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
    char symbol[64] = "AAPL";

    ClientController clientController;
    CandlesResponse candlesResponse;
    std::string statusMessage = "Server at http://127.0.0.1:8080";

    void InputWindowHandler();
    void PlotWindowHandler();
    void ParseInput();

    std::atomic<bool> isLoading = false;
};
