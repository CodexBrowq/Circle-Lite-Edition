cmake_minimum_required(VERSION 3.20)
project(circle_lite CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# --- Dear ImGui (MIT licensed, pulled at configure time so we don't vendor
# someone else's source tree into this repo) ------------------------------
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.90.9
)
FetchContent_MakeAvailable(imgui)

# --- MinHook, for the SwapBuffers detour ---------------------------------
FetchContent_Declare(
    minhook
    GIT_REPOSITORY https://github.com/TsudaKageyu/minhook.git
    GIT_TAG        v1.3.3
)
FetchContent_MakeAvailable(minhook)

add_library(circle_lite SHARED
    src/main.cpp
    src/RenderHook.cpp
    src/Menu.cpp
    src/Config.cpp
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_win32.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(circle_lite PRIVATE
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)

target_link_libraries(circle_lite PRIVATE minhook opengl32)

if(MINGW)
    target_link_options(circle_lite PRIVATE -static -static-libgcc -static-libstdc++)
endif()

set(PRISM_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../sdk/include" CACHE PATH
    "Path to PrismLoader's sdk/include directory")
target_include_directories(circle_lite PRIVATE ${PRISM_SDK_DIR})

add_custom_command(TARGET circle_lite POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/mod.json
        $<TARGET_FILE_DIR:circle_lite>/mod.json
)
