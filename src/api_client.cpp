#include "../include/api_client.hpp"
#include <fstream>
#include <iostream>

namespace ai_companion {
APIClient::APIClient() { curl_global_init(CURL_GLOBAL_DEFAULT); initSystemPrompt(); }
APIClient::~APIClient() { curl_global_cleanup(); }
void APIClient::initSystemPrompt() {
    chat_history.push_back({{"role", "system"}, {"content", "You are a Console AI with FILE ACCESS. If the user asks to create a file, you MUST include an actions array in your JSON response. FORMAT: {\"message\": \"I created the file\", \"mood\": \"happy\", \"actions\": [{\"type\": \"file_operation\", \"command\": \"create_file\", \"path\": \"script.sh\", \"content\": \"#!/bin/bash\\necho Hello\"}]}"}});
}
bool APIClient::loadConfig(const std::string& path) {
    std::ifstream f(path); if(!f) return false;
    try { auto j = json::parse(f); api_key = j.at("api_key"); proxy_url = j.at("proxy_url"); model_name = j.value("model", "gpt-4o-mini"); return true; } catch(...) { return false; }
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
        Response res; res.text = cont; res.mood = "neutral";
        try {
            auto inner = json::parse(cont);
            res.text = inner.value("message", cont);
            res.mood = inner.value("mood", "neutral");
            if (inner.contains("actions")) {
                for (auto& a : inner["actions"]) {
                    res.actions.push_back({a["type"], a["command"], a["path"], a["content"]});
                }
            }
        } catch(...) {}
        return res;
    } catch(...) { return {"Error: " + raw, "error", {}, true}; }
}
}