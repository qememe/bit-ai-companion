#include "../include/ui_renderer.hpp"
#include <iostream>
namespace ai_companion {
void UIRenderer::drawFace(Mood m) {
    std::string f = "[ o  o ]";
    if(m == Mood::Thinking) f = "[ -  - ]";
    if(m == Mood::Happy) f = "[ ^  ^ ]";
    if(m == Mood::Error) f = "[ x  x ]";
    std::cout << "\n" << f << "\n";
}
void UIRenderer::printAI(const std::string& msg) { std::cout << "AI: " << msg << std::endl; }
}
