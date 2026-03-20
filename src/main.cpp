#include "../include/api_client.hpp"
#include "../include/file_manager.hpp"
#include "../include/ui_renderer.hpp"
#include <iostream>

using namespace ai_companion;

int main() {
    APIClient api;
    FileManager files;
    UIRenderer ui;

    if (!api.loadConfig("config.json")) {
        std::cerr << "Error: Create config.json!" << std::endl;
        return 1;
    }

    ui.drawFace(UIRenderer::Mood::Happy);
    std::string input;
    
    while(true) {
        std::cout << "\nYou > ";
        if(!std::getline(std::cin, input) || input == "exit") break;
        if(input.empty()) continue;
        
        ui.drawFace(UIRenderer::Mood::Thinking);
        Response res = api.sendQuery(input);
        
        // 1. Отрисовка лица и текста
        UIRenderer::Mood m = UIRenderer::Mood::Neutral;
        if(res.mood == "happy") m = UIRenderer::Mood::Happy;
        if(res.mood == "error") m = UIRenderer::Mood::Error;
        
        ui.drawFace(m);
        ui.printAI(res.text);

        // 2. ВЫПОЛНЕНИЕ ДЕЙСТВИЙ (Вот чего не хватало!)
        for (const auto& action : res.actions) {
            if (action.type == "file_operation" && action.command == "create_file") {
                if (files.createFile(action.path, action.content)) {
                    std::cout << "[System] File created: output/" << action.path << std::endl;
                } else {
                    std::cerr << "[System] Security Error: Failed to create " << action.path << std::endl;
                }
            }
        }
    }
    return 0;
}
