#include "network.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <windows.h>
#include <winhttp.h>
#include <dxgi.h>
#include <fstream>
#include <sstream>
#include "utils/utils.h"
#include "xorstr.h"

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "iphlpapi.lib")
#pragma comment(lib, "dxgi.lib")

std::string get_external_ip() {
    HINTERNET hSession = WinHttpOpen(string_to_wstring(xorstr("UserAgent")).c_str(),
        WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
        WINHTTP_NO_PROXY_NAME,
        WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return xorstr("Failed to initialize WinHTTP");

    HINTERNET hConnect = WinHttpConnect(hSession,
        string_to_wstring(xorstr("api.ipify.org")).c_str(),
        INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (!hConnect) {
        WinHttpCloseHandle(hSession);
        return xorstr("Failed to connect to ipify");
    }

    HINTERNET hRequest = WinHttpOpenRequest(hConnect,
        string_to_wstring(xorstr("GET")).c_str(),
        string_to_wstring(xorstr("/")).c_str(),
        nullptr, nullptr, nullptr,
        WINHTTP_FLAG_SECURE);
    if (!hRequest) {
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return xorstr("Failed to create request");
    }

    std::string ip;
    if (WinHttpSendRequest(hRequest, nullptr, 0, nullptr, 0, 0, 0)) {
        if (WinHttpReceiveResponse(hRequest, nullptr)) {
            char buffer[4096];
            DWORD bytesRead = 0;
            while (WinHttpReadData(hRequest, buffer, sizeof(buffer), &bytesRead) && bytesRead > 0) {
                ip.append(buffer, static_cast<size_t>(bytesRead));
            }
        }
    }

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);

    return ip.empty() ? xorstr("Failed to get external IP") : ip;
}

std::string get_local_ips() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        return xorstr("WSAStartup failed");
    }

    char hostname[256];
    if (gethostname(hostname, sizeof(hostname))) {
        WSACleanup();
        return xorstr("Failed to get hostname");
    }

    struct addrinfo hints = {};
    struct addrinfo* result = nullptr;
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    if (getaddrinfo(hostname, nullptr, &hints, &result) != 0) {
        WSACleanup();
        return xorstr("Failed to get address info");
    }

    std::stringstream ss;

    for (auto p = result; p != nullptr; p = p->ai_next) {
        char ip[INET6_ADDRSTRLEN];
        void* addr;

        if (p->ai_family == AF_INET) {
            auto ipv4 = reinterpret_cast<sockaddr_in*>(p->ai_addr);
            addr = &(ipv4->sin_addr);
            inet_ntop(AF_INET, addr, ip, sizeof(ip));
            ss << ip << " ";
        }
    }

    freeaddrinfo(result);
    WSACleanup();

    std::string ips = ss.str();
    if (!ips.empty()) ips.pop_back();
    return ips.empty() ? xorstr("No local IPs found") : ips;
}


std::string get_gpu_info() {
    IDXGIFactory* pFactory = nullptr;
    if (FAILED(CreateDXGIFactory(__uuidof(IDXGIFactory), (void**)(&pFactory)))) {
        return "";
    }

    std::string gpuName;
    IDXGIAdapter* pAdapter = nullptr;

    for (UINT i = 0; pFactory->EnumAdapters(i, &pAdapter) != DXGI_ERROR_NOT_FOUND; ++i) {
        DXGI_ADAPTER_DESC desc;
        if (SUCCEEDED(pAdapter->GetDesc(&desc))) {
            char buffer[128];
            WideCharToMultiByte(CP_UTF8, 0, desc.Description, -1, buffer, sizeof(buffer), nullptr, nullptr);
            gpuName = buffer;
            break;
        }
        if (pAdapter) {
            pAdapter->Release();
            pAdapter = nullptr;
        }
    }

    if (pFactory) {
        pFactory->Release();
    }

    return gpuName;
}

std::string get_windows_version() {
    std::stringstream ss;

    typedef LONG(NTAPI* RtlGetVersionPtr)(PRTL_OSVERSIONINFOW);
    HMODULE hNtDll = GetModuleHandleA(xorstr("ntdll.dll"));

    if (hNtDll) {
        RtlGetVersionPtr RtlGetVersion = (RtlGetVersionPtr)GetProcAddress(hNtDll, xorstr("RtlGetVersion"));

        if (RtlGetVersion) {
            RTL_OSVERSIONINFOW osInfo = {};
            osInfo.dwOSVersionInfoSize = sizeof(osInfo);

            if (RtlGetVersion(&osInfo) == 0) {
                ss << xorstr("Windows version: ");
                if (osInfo.dwMajorVersion == 10 && osInfo.dwBuildNumber >= 22000) {
                    ss << xorstr("11 (Windows 11)");
                }
                else {
                    ss << osInfo.dwMajorVersion << "." << osInfo.dwMinorVersion;
                }
                ss << "\n" << xorstr("Build: ") << osInfo.dwBuildNumber;
            }
        }
    }

    return ss.str();
}

std::string get_cpu_info() {
    std::string cpuName = xorstr("Unknown CPU");

    HKEY hKey;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
        L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",
        0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        wchar_t processorName[256] = { 0 };
        DWORD size = sizeof(processorName);
        if (RegQueryValueExW(hKey, L"ProcessorNameString", nullptr, nullptr,
            (LPBYTE)processorName, &size) == ERROR_SUCCESS) {
            char buffer[256];
            WideCharToMultiByte(CP_UTF8, 0, processorName, -1, buffer, sizeof(buffer), nullptr, nullptr);
            cpuName = std::string(buffer);
        }
        RegCloseKey(hKey);
    }

    return cpuName;
}

std::string get_ram_info() {
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(memInfo);
    GlobalMemoryStatusEx(&memInfo);

    return std::to_string(memInfo.ullTotalPhys / (1024 * 1024));
}

bool save_network_info(const std::string& file_path) {
    std::ofstream outFile(file_path);
    if (!outFile.is_open()) {
        return false;
    }

    // Получаем имя ПК и пользователя для заголовка
    std::string user = get_username();
    std::string comp = get_computer_name();

    outFile << xorstr("--- PC Information ---") << "\n";
    outFile << xorstr("Hostname:    ") << comp << "\n";
    outFile << xorstr("Username:    ") << user << "\n";
    outFile << xorstr("OS System:   ") << get_windows_version() << "\n";

    outFile << "\n" << xorstr("--- Hardware ---") << "\n";
    outFile << xorstr("CPU:         ") << get_cpu_info() << "\n";
    outFile << xorstr("GPU:         ") << get_gpu_info() << "\n";
    outFile << xorstr("RAM:         ") << get_ram_info() << xorstr(" MB") << "\n";

    outFile << "\n" << xorstr("--- Network ---") << "\n";
    outFile << xorstr("External IP: ") << get_external_ip() << "\n";
    outFile << xorstr("Local IPs:   ") << get_local_ips() << "\n";

    outFile.close();
    return true;
}