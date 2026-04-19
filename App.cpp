#include "app.h"
#include "implot_internal.h"


App::App() {
    if (!glfwInit()) {
        throw std::runtime_error("Failed to initialize GLFW");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif


    window = glfwCreateWindow(1920, 1080, "StockTradingGame", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        throw std::runtime_error("Failed to initialize GLFW window");
    }

    glfwMakeContextCurrent(window);

    // Инициализация ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // включить управление с клавиатуры

    ImGui::StyleColorsDark();

    // Инициализация бэкендов
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330"); // версия шейдера под ваш OpenGL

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
            PlotWindow();
        }

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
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

    if (ImGui::Button("Parse Input", ImVec2(buttonWidth, 0))) {
        App::ParseInput();
    }

    ImGui::End();
}

void App::ParseInput() {
    std::istringstream ss_start(starting_date);
    ss_start >> std::chrono::parse("%F", startingTP);
    if (ss_start.fail()) {
        std::cout<<"failed starting_date"<<std::endl;
        return;
    }
    std::istringstream ss_end(ending_date);
    ss_end >> std::chrono::parse("%F", endingTP);
    if (ss_end.fail()) {
        std::cout<<"failed ending_date"<<std::endl;
        return;
    }
    symbolStr = std::string(symbol);

    CurlWrapper curlWrapper;
    std::string url = curlWrapper.GenerateURL(symbolStr, startingTP, endingTP, "1d");
    std::cout << "Generated URL: " << url << std::endl;

    curlWrapper.MakeRequest(url);

    std::string response = curlWrapper.GetResponse();
    std::cout << "Response length: " << response.size() << std::endl;
    std::cout << "First 500 chars: " << response.substr(0, 500) << std::endl;

    this->parser.ParseJSON(curlWrapper.GetResponse());
/*    if (this->parser.spots.empty()) {
        std::cout<<"Empty response"<<std::endl;
    } else {
        std::cout<<"spots.size()"<<std::endl;
        int count = 0;
        for (const auto& [time, values] : parser.spots) {
            if (count++ >= 10) {
                break;
            }
            std::cout << " | O:" << values.open
                      << " H:" << values.high
                      << " L:" << values.low
                      << " C:" << values.close
                      << std::endl;

        }
    }*/

    showCandleWindow = true;
}

void App::PlotWindow() {
    if (!showCandleWindow) return;
    ImGui::Begin("Candlestick Chart", &showCandleWindow);

    if (this->parser.spots.empty()) {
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

        int count = this->parser.spots.size();
        auto start_it = this->parser.spots.begin();
        auto second_it = std::next(start_it, 1);

        auto conv = [](const std::chrono::system_clock::time_point& tp) {
            return duration_cast<std::chrono::seconds>(tp.time_since_epoch()).count();
        };

        double half_width =
                count > 1 ? (conv(start_it->first) - conv(second_it->first)) * width_percent : width_percent;

        ImU32 green = IM_COL32(0, 255, 0, 255);
        ImU32 red   = IM_COL32(255, 0, 0, 255);

        if (ImPlot::BeginItem("Graph"))
        {
            for (const auto& [key, value] : this->parser.spots)
            {
                ImVec2 open_pos  = ImPlot::PlotToPixels(conv(key) - half_width, value.open);
                ImVec2 close_pos = ImPlot::PlotToPixels(conv(key) + half_width + 1, value.close);
                ImVec2 low_pos   = ImPlot::PlotToPixels(conv(key), value.low);
                ImVec2 high_pos  = ImPlot::PlotToPixels(conv(key), value.high);

                ImU32 color = ImGui::GetColorU32(value.open > value.close ? green : red);

                draw_list->AddLine(low_pos, high_pos, color);
                draw_list->AddRectFilled(open_pos, close_pos, color);
            }

            if (ImPlot::FitThisFrame())
            {
                for (const auto& [key, value] : this->parser.spots)
                {
                    ImPlot::FitPoint(ImPlotPoint(conv(key), value.low));
                    ImPlot::FitPoint(ImPlotPoint(conv(key), value.high));
                }
            }

            ImPlot::EndItem();
        }

        ImPlot::EndPlot();
    }

    ImGui::End();
}