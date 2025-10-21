#include "includes.h"
#include "core.h"
#include "menu.h"
#include "overlay.h"
#include "config.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // Инициализация конфигурации
    if (!ConfigManager::LoadConfig()) {
        ConfigManager::CreateDefaultConfig();
    }

    // Инициализация драйвера
    if (!driver::initialize()) {
        MessageBoxA(NULL, "Driver initialization failed", "Error", MB_ICONERROR);
        return 1;
    }

    // Инициализация ядра
    auto core_instance = core::get_instance();
    if (!core_instance->initialize()) {
        MessageBoxA(NULL, "Core initialization failed", "Error", MB_ICONERROR);
        return 1;
    }

    // Запуск оверлея
    overlay::initialize(hInstance);
    std::cout << "Нажмите Enter для выхода...";
    std::cin.get();
    return 0;
}