cmake_minimum_required(VERSION 3.2)
project(StockTradingGame)

set(FETCHCONTENT_QUIET OFF)
set(CMAKE_CXX_STANDARD 23)

include(FetchContent)

find_package(OpenGL REQUIRED)
find_package(PostgreSQL REQUIRED)

FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
)
FetchContent_MakeAvailable(glfw)

FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG v1.91.9b-docking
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
        GIT_TAG curl-8_15_0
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
        GIT_TAG v0.16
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


FetchContent_Declare(
        httplib
        GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
        GIT_TAG v0.24.0
)
FetchContent_MakeAvailable(httplib)




## ОБЩИЕ ДАННЫЕ В ЛИБЕ

add_library(stock_common STATIC
        shared/net/CurlWrapper.cpp
        shared/data/CandleJSONSerializer.cpp
        server/data/CurlDataFetcher.cpp
)

target_include_directories(stock_common PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(stock_common PUBLIC
        CURL::libcurl
        nlohmann_json::nlohmann_json
)

## СЕРВЕР

add_library(stock_server_lib STATIC
        server/PostgresCandlesRepository.cpp
        server/CandlesService.cpp
        server/data/YahooDataParser.cpp
        server/data/CurlDataFetcher.cpp
        server/ServerLoop.cpp
)

target_include_directories(stock_server_lib PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${PostgreSQL_INCLUDE_DIRS}
)

target_link_libraries(stock_server_lib PUBLIC
        stock_common
        PostgreSQL::PostgreSQL
        httplib::httplib
)


add_executable(StockTradingGameServer
        server/main.cpp
)

target_include_directories(StockTradingGameServer PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(StockTradingGameServer PRIVATE
        stock_server_lib
)

## КЛИЕНТ

add_executable(StockTradingGame
        main.cpp
        client/App.cpp
        client/ClientController.cpp
        ${IMGUI_SOURCES}
        ${IMPLOT_SOURCES}
)

target_include_directories(StockTradingGame PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${imgui_SOURCE_DIR}
        ${imgui_SOURCE_DIR}/backends
        ${glfw_SOURCE_DIR}/include
        ${implot_SOURCE_DIR}
)

target_link_libraries(StockTradingGame PRIVATE
        stock_common
        glfw
        OpenGL::GL
)

## ТЕСТЫ

add_executable(StockTradingGame_tests
        shared/net/CurlWrapper.cpp
        tests/curl_wrapper_tests.cpp
        tests/main.cpp
        tests/test_server.cpp
        tests/yahoo_parser_test.cpp
)

target_include_directories(StockTradingGame_tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${catch2_SOURCE_DIR}/src
)

target_link_libraries(StockTradingGame_tests PRIVATE
        stock_common
        Catch2::Catch2
        stock_server_lib
)



