#include "RenderHook.hpp"
#include "Menu.hpp"
#include "Bot.hpp"

#include <MinHook.h>
#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_opengl3.h>

#include <atomic>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(
    HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace circle::render {

namespace {

using SwapBuffers_t = BOOL(WINAPI*)(HDC);
SwapBuffers_t g_originalSwapBuffers = nullptr;

HWND      g_hwnd = nullptr;
WNDPROC   g_originalWndProc = nullptr;
bool      g_imguiReady = false;
std::atomic<bool> g_menuOpen{false};

bool g_prevTab = false;

LRESULT CALLBACK wndProcHook(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (g_imguiReady) {
        ImGui_ImplWin32_WndProcHandler(hwnd, msg, wParam, lParam);
    }

    // Eat mouse/keyboard input while the menu is open so it doesn't also
    // reach the game underneath.
    bool isMouseMsg = (msg >= WM_MOUSEFIRST && msg <= WM_MOUSELAST);
    bool isKeyMsg = (msg == WM_KEYDOWN || msg == WM_KEYUP ||
                      msg == WM_CHAR || msg == WM_SYSKEYDOWN);

    if (g_menuOpen.load() && (isMouseMsg || isKeyMsg)) {
        return true;
    }

    return CallWindowProc(g_originalWndProc, hwnd, msg, wParam, lParam);
}

void ensureImguiInit(HDC hdc) {
    if (g_imguiReady) return;

    g_hwnd = WindowFromDC(hdc);
    if (!g_hwnd) return;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();

    ImGui_ImplWin32_Init(g_hwnd);
    ImGui_ImplOpenGL3_Init("#version 130");

    g_originalWndProc = reinterpret_cast<WNDPROC>(
        SetWindowLongPtr(g_hwnd, GWLP_WNDPROC,
                          reinterpret_cast<LONG_PTR>(wndProcHook)));

    g_imguiReady = true;
}

void pollToggleHotkey() {
    bool tab = (GetAsyncKeyState(VK_TAB) & 0x8000) != 0;
    if (tab && !g_prevTab) {
        g_menuOpen.store(!g_menuOpen.load());
        ImGui::GetIO().MouseDrawCursor = g_menuOpen.load();
    }
    g_prevTab = tab;
}

BOOL WINAPI hookedSwapBuffers(HDC hdc) {
    ensureImguiInit(hdc);

    if (g_imguiReady) {
        pollToggleHotkey();

        circle::bot::update();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        if (g_menuOpen.load()) {
            circle::menu::draw();
        }

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    return g_originalSwapBuffers(hdc);
}

} // namespace

void install() {
    if (MH_Initialize() != MH_OK) return;

    // wglSwapBuffers lives in opengl32.dll and is what cocos2d-x's GL
    // backend calls every frame to present -- hooking it here is
    // renderer-generic and doesn't depend on any GD-specific offset.
    HMODULE gl = GetModuleHandleA("opengl32.dll");
    if (!gl) return;

    void* target = reinterpret_cast<void*>(GetProcAddress(gl, "wglSwapBuffers"));
    if (!target) return;

    if (MH_CreateHook(target, reinterpret_cast<void*>(&hookedSwapBuffers),
                       reinterpret_cast<void**>(&g_originalSwapBuffers)) != MH_OK) {
        return;
    }

    MH_EnableHook(target);
}

void uninstall() {
    MH_DisableHook(MH_ALL_HOOKS);
    MH_Uninitialize();

    if (g_imguiReady) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();

        if (g_hwnd && g_originalWndProc) {
            SetWindowLongPtr(g_hwnd, GWLP_WNDPROC,
                              reinterpret_cast<LONG_PTR>(g_originalWndProc));
        }
        g_imguiReady = false;
    }
}

bool isMenuOpen() {
    return g_menuOpen.load();
}

} // namespace circle::render
