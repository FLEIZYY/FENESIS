// steam_grabber.h
#pragma once
#include <string>

class SteamGrabber {
public:
    static void grabAll(const std::string& basePath);

private:
    static void processSteamCookies(const std::string& cookiesPath, const std::string& localStatePath, const std::string& basePath);
};