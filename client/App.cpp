#include "App.h"
#include "implot_internal.h"


App::App() {
    if (!glfwInit()) {
        throw std::runtime_error("Failed to initialize GLFW");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


    window = glfwCreateWindow(1920, 1080, "StockTradingGame", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        throw std::runtime_error("Failed to initialize GLFW window");
    }

    glfwMakeContextCurrent(window);

    // Инициализация ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    //ImGuiIO& io = ImGui::GetIO();
    //(void)io;
    //io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    ImPlot::CreateContext();
}

App::~App() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImPlot::DestroyContext();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
}


void App::Render() {
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();


        if (showInputWindow) {
            InputWindowHandler();
        }

        if(showCandleWindow){
            PlotWindowHandler();
        }

        ImGui::Render();
        int display_w = 0, display_h = 0;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        //цвет очистки
        glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }
}

void App::InputWindowHandler(){
    ImGui::SetNextWindowSize(ImVec2(400, 220), ImGuiCond_FirstUseEver);
    ImGui::Begin("Stock Data Input", &showInputWindow,
                 ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar);

    ImGui::PushItemWidth(-1);


    ImGui::Text("Starting Date");
    ImGui::SameLine();
    ImGui::SetCursorPosX(120);
    ImGui::InputTextWithHint("##start", "YYYY-MM-DD", starting_date, IM_ARRAYSIZE(starting_date));


    ImGui::Text("Ending Date");
    ImGui::SameLine();
    ImGui::SetCursorPosX(120);
    ImGui::InputTextWithHint("##end", "YYYY-MM-DD", ending_date, IM_ARRAYSIZE(ending_date));


    ImGui::Text("Symbol");
    ImGui::SameLine();
    ImGui::SetCursorPosX(120);
    ImGui::InputTextWithHint("##sym", "e.g. AAPL, BTC-USD", symbol, IM_ARRAYSIZE(symbol));

    ImGui::PopItemWidth();

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();


    float buttonWidth = 120.0f;
    float availWidth = ImGui::GetContentRegionAvail().x;
    ImGui::SetCursorPosX((availWidth - buttonWidth) * 0.5f);

    if (!isLoading && ImGui::Button("Parse Input", ImVec2(buttonWidth, 0))) {
        isLoading = true;

        std::thread([this]() {
            this->ParseInput();
            isLoading = false;
        }).detach();
    }

    if (isLoading) {
        ImGui::SameLine();
        ImGui::Text("Loading");

        float t = ImGui::GetTime();
        int dots = (int)(t * 3) % 4;

        ImGui::SameLine();
        ImGui::Text("%.*s", dots, "...");
    }

    ImGui::TextWrapped("%s", statusMessage.c_str());

    ImGui::End();
}


void App::ParseInput() {
    try {
        std::cout << "Parsing Started" << std::endl;
        candlesResponse = clientController.GetCandles(symbol, starting_date, ending_date);
        statusMessage = "Loaded " + std::to_string(candlesResponse.candles.size()) +
                        " candles from " + candlesResponse.source;
        showCandleWindow = true;
    } catch (const std::exception &exception) {
        statusMessage = "failed to load" + std::string(exception.what());
        showCandleWindow = false;
    }
}


void App::PlotWindowHandler() {
    if (!showCandleWindow) return;

    ImGui::SetNextWindowSizeConstraints(ImVec2(400, 300), ImVec2(FLT_MAX, FLT_MAX));
    ImGui::Begin("Candlestick Chart", &showCandleWindow);

    if (candlesResponse.candles.empty()) {
        ImGui::Text("No data");
        ImGui::End();
        return;
    }


    if (ImPlot::BeginPlot("Graph", ImVec2(-1, -1),
                          ImPlotFlags_NoLegend | ImPlotFlags_NoTitle))
    {
        ImPlot::SetupAxis(ImAxis_X1, "Date", ImPlotAxisFlags_AutoFit);
        ImPlot::SetupAxis(ImAxis_Y1, "Value", ImPlotAxisFlags_AutoFit);
        ImPlot::SetupAxisFormat(ImAxis_X1, "%.0f");
        ImPlot::SetupAxisScale(ImAxis_X1, ImPlotScale_Time);
        ImDrawList* draw_list = ImPlot::GetPlotDrawList();

        double width_percent = 0.25;

        const std::vector<Candle>& candles = candlesResponse.candles;


        auto conv = [](const std::chrono::system_clock::time_point& tp) {
            return duration_cast<std::chrono::seconds>(tp.time_since_epoch()).count();
        };


        double halfWidth = 0.25;
        if (candles.size() > 1) {
            halfWidth = std::abs(conv(candles[1].timestamp) - conv(candles[0].timestamp)) * 0.25;
        }

        ImU32 green = IM_COL32(0, 255, 0, 255);
        ImU32 red   = IM_COL32(255, 0, 0, 255);

        if (ImPlot::BeginItem("Graph"))
        {
            for (const Candle& candle : candles) {
                const ImVec2 openPosition = ImPlot::PlotToPixels(conv(candle.timestamp) - halfWidth, candle.open);
                const ImVec2 closePosition = ImPlot::PlotToPixels(conv(candle.timestamp) + halfWidth + 1, candle.close);
                const ImVec2 lowPosition = ImPlot::PlotToPixels(conv(candle.timestamp), candle.low);
                const ImVec2 highPosition = ImPlot::PlotToPixels(conv(candle.timestamp), candle.high);

                const ImU32 color = ImGui::GetColorU32(candle.open > candle.close ? green : red);
                draw_list->AddLine(lowPosition, highPosition, color);
                draw_list->AddRectFilled(openPosition, closePosition, color);
            }

            if (ImPlot::FitThisFrame()) {
                for (const Candle& candle : candles) {
                    ImPlot::FitPoint(ImPlotPoint(conv(candle.timestamp), candle.low));
                    ImPlot::FitPoint(ImPlotPoint(conv(candle.timestamp), candle.high));
                }
            }

            ImPlot::EndItem();
        }

        ImPlot::EndPlot();
    }

    ImGui::End();
}