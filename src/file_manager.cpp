#include "../include/file_manager.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>

namespace ai_companion {

FileManager::FileManager() { 
    if(!fs::exists(SANDBOX)) fs::create_directories(SANDBOX); 
}

bool FileManager::isSafePath(const std::string& p) const {
    try {
        // Получаем абсолютный путь к песочнице
        fs::path base = fs::absolute(SANDBOX);
        // Получаем каноничный путь к целевому файлу (даже если его нет)
        fs::path target = fs::weakly_canonical(base / p);

        // Превращаем в строки для простого сравнения
        std::string baseStr = base.string();
        std::string targetStr = target.string();

        // Проверяем, что целевой путь начинается с пути песочницы
        return targetStr.substr(0, baseStr.size()) == baseStr;
    } catch(...) { 
        return false; 
    }
}

bool FileManager::createFile(const std::string& p, const std::string& c) {
    if(!isSafePath(p)) {
        return false;
    }
    
    fs::path fullPath = fs::absolute(SANDBOX) / p;
    
    // Создаем подпапки, если путь типа "scripts/test.sh"
    if (fullPath.has_parent_path()) {
        fs::create_directories(fullPath.parent_path());
    }

    std::ofstream f(fullPath);
    if(f.is_open()) { 
        f << c; 
        return true; 
    }
    return false;
}

}
