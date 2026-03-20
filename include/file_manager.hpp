#pragma once
#include <string>
#include <filesystem>
namespace fs = std::filesystem;
namespace ai_companion {
class FileManager {
public:
    FileManager();
    bool createFile(const std::string& path, const std::string& content);
    bool isSafePath(const std::string& path) const;
private:
    const fs::path SANDBOX = "output";
};
}
