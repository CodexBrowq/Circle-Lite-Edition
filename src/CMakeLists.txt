cmake_minimum_required(VERSION 3.20)
project(circle_lite CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# Fetch Dear ImGui
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.90.9
)
FetchContent_MakeAvailable(imgui)

# Fetch MinHook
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
    src/Noclip.cpp
    src/UnlockIcons.cpp
    src/Bot.cpp
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_win32.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
    # MinHook sources (no CMakeLists in upstream, so compile inline)
    ${minhook_SOURCE_DIR}/src/hook.c
    ${minhook_SOURCE_DIR}/src/buffer.c
    ${minhook_SOURCE_DIR}/src/trampoline.c
    ${minhook_SOURCE_DIR}/src/hde/hde64.c
)

target_include_directories(circle_lite PRIVATE
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
    ${minhook_SOURCE_DIR}/include
    ${minhook_SOURCE_DIR}/src
)

target_link_libraries(circle_lite PRIVATE opengl32 dwmapi)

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
