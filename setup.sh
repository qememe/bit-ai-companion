# 1. Создаем папки
mkdir -p src include output

# 2. Создаем заголовочные файлы
cat <<EOF > include/api_client.hpp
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
EOF

# 3. Создаем файл реализации API (с твоим жестким промптом)
cat <<EOF > src/api_client.cpp
#include "../include/api_client.hpp"
#include <fstream>
#include <iostream>

namespace ai_companion {
APIClient::APIClient() { curl_global_init(CURL_GLOBAL_DEFAULT); initSystemPrompt(); }
APIClient::~APIClient() { curl_global_cleanup(); }

void APIClient::initSystemPrompt() {
    chat_history.push_back({{"role", "system"}, {"content", "You are a Console AI. ALWAYS end with JSON actions if creating files: {\"actions\": [{\"type\": \"file_operation\", \"command\": \"create_file\", \"path\": \"...\", \"content\": \"...\"}]}"}});
}

bool APIClient::loadConfig(const std::string& path) {
    std::ifstream f(path); if(!f) return false;
    auto j = json::parse(f);
    api_key = j.at("api_key"); proxy_url = j.at("proxy_url");
    model_name = j.value("model", "gemini-1.5-flash");
    return true;
}

size_t APIClient::WriteCallback(void* ptr, size_t size, size_t nmemb, void* data) {
    ((std::string*)data)->append((char*)ptr, size * nmemb); return size * nmemb;
}

Response APIClient::sendQuery(const std::string& input) {
    chat_history.push_back({{"role", "user"}, {"content", input}});
    CURL* curl = curl_easy_init(); std::string buf;
    if(curl) {
        struct curl_slist* hs = curl_slist_append(NULL, "Content-Type: application/json");
        hs = curl_slist_append(hs, ("Authorization: Bearer " + api_key).c_str());
        json body = {{"model", model_name}, {"messages", chat_history}};
        std::string s = body.dump();
        curl_easy_setopt(curl, CURLOPT_URL, proxy_url.c_str());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, s.c_str());
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, hs);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &buf);
        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }
    return parseAIResponse(buf);
}

Response APIClient::parseAIResponse(const std::string& raw) {
    try {
        auto j = json::parse(raw);
        std::string cont = j["choices"][0]["message"]["content"];
        chat_history.push_back({{"role", "assistant"}, {"content", cont}});
        // Тут логика парсинга вложенного JSON (для краткости упрощено)
        return {cont, "neutral", {}}; 
    } catch(...) { return {"Error", "error", {}, true}; }
}
}
EOF

# 4. Создаем заглушку для main.cpp (чтобы скомпилировалось)
cat <<EOF > src/main.cpp
#include "../include/api_client.hpp"
#include <iostream>

int main() {
    std::cout << "Bit Companion OS Loading..." << std::endl;
    return 0;
}
EOF

echo "Файлы созданы! Теперь проверь папку проекта."
