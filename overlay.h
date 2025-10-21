#pragma once
#include "includes.h"
#include "menu.h"
#include "esp.h"
#include "aimbot.h"

class RAGEOverlay {
private:
    HWND overlay_window;
    HWND target_window;
    ID3D11Device* d3d_device;
    ID3D11DeviceContext* d3d_context;
    IDXGISwapChain* swap_chain;
    ID3D11RenderTargetView* main_render_target_view;
    WNDCLASSEX window_class;
    
    std::shared_ptr<RAGECore> core;
    std::unique_ptr<RAGEESP> esp;
    std::unique_ptr<RAGEAimbot> aimbot;
    std::unique_ptr<RAGEMenu> menu;
    
public:
    static RAGEOverlay* get_instance();
    bool initialize(HINSTANCE hInstance);
    void shutdown();
    void render_loop();
    
private:
    bool create_window(HINSTANCE hInstance);
    bool create_d3d_device();
    void cleanup_d3d_device();
    void create_render_target();
    void cleanup_render_target();
    static LRESULT WINAPI wnd_proc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
};