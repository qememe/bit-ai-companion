#pragma once
#include <string>
namespace ai_companion {
class UIRenderer {
public:
    enum class Mood { Neutral, Thinking, Happy, Error };
    void drawFace(Mood m);
    void printAI(const std::string& msg);
};
}
