cmake_minimum_required(VERSION 3.2)
project(StockTradingGame)

set(FETCHCONTENT_QUIET OFF)

set(CMAKE_CXX_STANDARD 23)

find_package(OpenGL REQUIRED)
include(FetchContent)

FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
)
FetchContent_MakeAvailable(glfw)

FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
)
FetchContent_MakeAvailable(imgui)

set(IMGUI_SOURCES
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_demo.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)



FetchContent_Declare(
        curl
        GIT_REPOSITORY https://github.com/curl/curl.git
)

set(BUILD_CURL_EXE OFF CACHE BOOL "" FORCE)
set(CURL_USE_OPENSSL OFF CACHE BOOL "" FORCE)
set(CURL_USE_SCHANNEL ON CACHE BOOL "" FORCE)
set(CURL_DISABLE_LDAP ON CACHE BOOL "" FORCE)

set(CURL_USE_LIBPSL OFF CACHE BOOL "" FORCE)
set(CURL_USE_BROTLI OFF CACHE BOOL "" FORCE)
set(CURL_USE_ZSTD OFF CACHE BOOL "" FORCE)
set(CURL_USE_LIBIDN2 OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(curl)



FetchContent_Declare(
        implot
        GIT_REPOSITORY https://github.com/epezent/implot.git
)
FetchContent_MakeAvailable(implot)

set(IMPLOT_SOURCES
        ${implot_SOURCE_DIR}/implot.cpp
        ${implot_SOURCE_DIR}/implot_items.cpp
)


FetchContent_Declare(
        catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.4.0
)
FetchContent_MakeAvailable(catch2)


FetchContent_Declare(
        json
        URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FetchContent_MakeAvailable(json)








add_executable(StockTradingGame
        main.cpp
        ${IMGUI_SOURCES}
        DataParser.cpp
        App.cpp
        CurlWrapper.cpp
        ${IMPLOT_SOURCES}
)

target_include_directories(StockTradingGame PRIVATE
        ${imgui_SOURCE_DIR}
        ${imgui_SOURCE_DIR}/backends
        ${glfw_SOURCE_DIR}/include
        ${implot_SOURCE_DIR}
)

target_link_libraries(StockTradingGame
        glfw
        OpenGL::GL
        CURL::libcurl
        nlohmann_json::nlohmann_json
)


add_executable(StockTradingGame_tests
        tests/curl_wrapper_tests.cpp
        CurlWrapper.cpp
        tests/main.cpp
        DataParser.cpp
        tests/parser_test.cpp
)

target_include_directories(StockTradingGame_tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${catch2_SOURCE_DIR}/src
)

target_link_libraries(StockTradingGame_tests
        CURL::libcurl
        Catch2::Catch2
        nlohmann_json::nlohmann_json
)



