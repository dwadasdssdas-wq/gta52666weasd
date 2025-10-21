#include "config.h"

std::string ConfigManager::config_path = "ragemp_config.ini";
RAGEConfig::VisualSettings ConfigManager::visual;
RAGEConfig::AimbotSettings ConfigManager::aimbot;
RAGEConfig::MenuSettings ConfigManager::menu;

bool ConfigManager::LoadConfig() {
    mINI::INIFile file(config_path);
    mINI::INIStructure ini;
    
    if (!file.read(ini)) return false;
    
    try {
        // Загрузка визуальных настроек
        visual.enable_esp = ini.get("Visual").get("enable_esp") == "1";
        visual.show_boxes = ini.get("Visual").get("show_boxes") == "1";
        // ... остальные настройки
        
        // Загрузка aimbot настроек
        aimbot.enable_aimbot = ini.get("Aimbot").get("enable_aimbot") == "1";
        aimbot.smooth_aim = ini.get("Aimbot").get("smooth_aim") == "1";
        // ... остальные настройки
        
        return true;
    }
    catch (...) {
        return false;
    }
}

bool ConfigManager::SaveConfig() {
    mINI::INIFile file(config_path);
    mINI::INIStructure ini;
    
    // Сохранение визуальных настроек
    ini["Visual"]["enable_esp"] = visual.enable_esp ? "1" : "0";
    ini["Visual"]["show_boxes"] = visual.show_boxes ? "1" : "0";
    // ... остальные настройки
    
    // Сохранение aimbot настроек
    ini["Aimbot"]["enable_aimbot"] = aimbot.enable_aimbot ? "1" : "0";
    ini["Aimbot"]["smooth_aim"] = aimbot.smooth_aim ? "1" : "0";
    // ... остальные настройки
    
    return file.write(ini);
}