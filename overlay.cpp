#include "overlay.h"

RAGEOverlay* RAGEOverlay::get_instance() {
    static RAGEOverlay instance;
    return &instance;
}

bool RAGEOverlay::initialize(HINSTANCE hInstance) {
    // Инициализация ядра
    core = std::make_shared<RAGECore>();
    if (!core->initialize()) {
        return false;
    }
    
    // Инициализация компонентов
    esp = std::make_unique<RAGEESP>();
    esp->initialize(core);
    
    aimbot = std::make_unique<RAGEAimbot>();
    aimbot->initialize(core);
    
    menu = std::make_unique<RAGEMenu>();
    
    // Создание окна
    if (!create_window(hInstance)) {
        return false;
    }
    
    // Инициализация DirectX
    if (!create_d3d_device()) {
        cleanup_d3d_device();
        return false;
    }
    
    // Инициализация ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.IniFilename = nullptr;
    
    ImGui::StyleColorsDark();
    
    // Инициализация бэкендов ImGui
    ImGui_ImplWin32_Init(overlay_window);
    ImGui_ImplDX11_Init(d3d_device, d3d_context);
    
    return true;
}

bool RAGEOverlay::create_window(HINSTANCE hInstance) {
    window_class = { sizeof(WNDCLASSEX), CS_CLASSDC, wnd_proc, 0L, 0L, hInstance, NULL, NULL, NULL, NULL, _T("RAGEOverlay"), NULL };
    RegisterClassEx(&window_class);
    
    target_window = FindWindow(NULL, _T("Grand Theft Auto V"));
    if (!target_window) {
        return false;
    }
    
    RECT target_rect;
    GetWindowRect(target_window, &target_rect);
    
    overlay_window = CreateWindowEx(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST,
        window_class.lpszClassName,
        _T("RAGE Overlay"),
        WS_POPUP,
        target_rect.left, target_rect.top, target_rect.right - target_rect.left, target_rect.bottom - target_rect.top,
        NULL, NULL, window_class.hInstance, NULL
    );
    
    if (!overlay_window) {
        return false;
    }
    
    // Установка прозрачности
    SetLayeredWindowAttributes(overlay_window, RGB(0, 0, 0), 0, LWA_COLORKEY);
    
    ShowWindow(overlay_window, SW_SHOW);
    UpdateWindow(overlay_window);
    
    return true;
}

bool RAGEOverlay::create_d3d_device() {
    DXGI_SWAP_CHAIN_DESC sd;
    ZeroMemory(&sd, sizeof(sd));
    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = overlay_window;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
    
    UINT createDeviceFlags = 0;
    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0, };
    
    if (D3D11CreateDeviceAndSwapChain(
        NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION,
        &sd, &swap_chain, &d3d_device, &featureLevel, &d3d_context) != S_OK) {
        return false;
    }
    
    create_render_target();
    return true;
}

void RAGEOverlay::create_render_target() {
    ID3D11Texture2D* pBackBuffer;
    swap_chain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    if (pBackBuffer) {
        d3d_device->CreateRenderTargetView(pBackBuffer, NULL, &main_render_target_view);
        pBackBuffer->Release();
    }
}

void RAGEOverlay::cleanup_render_target() {
    if (main_render_target_view) {
        main_render_target_view->Release();
        main_render_target_view = NULL;
    }
}

void RAGEOverlay::cleanup_d3d_device() {
    cleanup_render_target();
    if (swap_chain) {
        swap_chain->Release();
        swap_chain = NULL;
    }
    if (d3d_context) {
        d3d_context->Release();
        d3d_context = NULL;
    }
    if (d3d_device) {
        d3d_device->Release();
        d3d_device = NULL;
    }
}

void RAGEOverlay::shutdown() {
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    
    cleanup_d3d_device();
    DestroyWindow(overlay_window);
    UnregisterClass(window_class.lpszClassName, window_class.hInstance);
}

void RAGEOverlay::render_loop() {
    MSG msg;
    ZeroMemory(&msg, sizeof(msg));
    
    while (msg.message != WM_QUIT) {
        if (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
            continue;
        }
        
        // Обновление данных
        core->update_entities();
        core->update_local_player();
        core->update_view_matrix();
        
        // Обновление aimbot
        aimbot->update();
        
        // Начало рендера
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
        
        // Рендер ESP
        esp->render();
        
        // Рендер меню
        menu->render();
        
        // Рендер ImGui
        ImGui::Render();
        
        // Отрисовка DirectX
        const float clear_color_with_alpha[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        d3d_context->OMSetRenderTargets(1, &main_render_target_view, NULL);
        d3d_context->ClearRenderTargetView(main_render_target_view, clear_color_with_alpha);
        
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        
        swap_chain->Present(1, 0);
    }
}

LRESULT WINAPI RAGEOverlay::wnd_proc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;
        
    switch (msg) {
    case WM_SIZE:
        if (RAGEOverlay::get_instance()->d3d_device != NULL && wParam != SIZE_MINIMIZED) {
            RAGEOverlay::get_instance()->cleanup_render_target();
            RAGEOverlay::get_instance()->swap_chain->ResizeBuffers(0, (UINT)LOWORD(lParam), (UINT)HIWORD(lParam), DXGI_FORMAT_UNKNOWN, 0);
            RAGEOverlay::get_instance()->create_render_target();
        }
        return 0;
    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU) // Disable ALT application menu
            return 0;
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_KEYDOWN:
        if (wParam == ConfigManager::menu.toggle_key) {
            RAGEOverlay::get_instance()->menu->toggle();
        }
        break;
    }
    
    return DefWindowProc(hWnd, msg, wParam, lParam);
}