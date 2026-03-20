#pragma once
#include <string>
#include <vector>
#include <nlohmann/json.hpp>
#include <curl/curl.h>

namespace ai_companion {
using json = nlohmann::json;
struct AIAction { std::string type, command, path, content; };
struct Response { std::string text, mood; std::vector<AIAction> actions; bool is_error = false; };

class APIClient {
public:
    APIClient(); ~APIClient();
    bool loadConfig(const std::string& path = "config.json");
    Response sendQuery(const std::string& input);
private:
    std::string api_key, proxy_url, model_name;
    float temperature = 0.7;
    std::vector<json> chat_history;
    static size_t WriteCallback(void*, size_t, size_t, void*);
    Response parseAIResponse(const std::string& raw);
    void initSystemPrompt();
};
}
