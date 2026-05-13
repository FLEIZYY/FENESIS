#include "utils/utils.h"
#include <windows.h>
#include <shlobj.h>
#include <random>
#include <chrono>
#include "xorstr.h"


std::wstring string_to_wstring(const std::string& str) {
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), NULL, 0);
    std::wstring wstrTo(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), &wstrTo[0], size_needed);
    return wstrTo;
}

std::wstring sstring_to_wstring(const std::string& str) {
    if (str.empty())
        return std::wstring();

    int size_needed = MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), NULL, 0);
    std::wstring wstr(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), &wstr[0], size_needed);
    return wstr;
}

std::string wstring_to_string(const std::wstring& wstr) {
    if (wstr.empty())
        return std::string();

    int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), NULL, 0, NULL, NULL);
    std::string str(size_needed, 0);
    WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &str[0], size_needed, NULL, NULL);
    return str;
}

std::string get_username() {
    char username[256];
    DWORD size = sizeof(username);
    GetUserNameA(username, &size);
    return std::string(username);
}

std::string get_computer_name() {
    char computer[256];
    DWORD size = sizeof(computer);
    GetComputerNameA(computer, &size);
    return std::string(computer);
}

std::string get_system_language() {
    wchar_t locale[LOCALE_NAME_MAX_LENGTH];
    GetSystemDefaultLocaleName(locale, LOCALE_NAME_MAX_LENGTH);

    char localeStr[LOCALE_NAME_MAX_LENGTH];
    wcstombs(localeStr, locale, LOCALE_NAME_MAX_LENGTH);

    return std::string(localeStr);
}

std::string get_current_time() {
    time_t now = time(0);
    char buf[80];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return std::string(buf);
}



std::string generate_random_folder_name(size_t length) {
    const std::string chars =
        "0123456789"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz";

    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937 generator(seed);
    std::uniform_int_distribution<> dist(0, chars.size() - 1);

    std::string result;
    result.reserve(length);
    for (size_t i = 0; i < length; ++i) {
        result += chars[dist(generator)];
    }

    return result;
}

std::string get_temp_path() {
    wchar_t path[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_LOCAL_APPDATA, NULL, 0, path))) {
        char pathStr[MAX_PATH];
        wcstombs(pathStr, path, MAX_PATH);
        std::string result = std::string(pathStr) + xorstr("\\Temp");
        return result;
    }

    return std::string(xorstr("C:\\Users\\")) + get_username() + xorstr("\\AppData\\Local\\Temp");
}