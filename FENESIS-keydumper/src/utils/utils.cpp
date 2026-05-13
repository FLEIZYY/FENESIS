#include "utils.h"
#include "../dumper/dumper.h"
#include <algorithm>

PPEB utils::getPeb() {
    return (PPEB)__readgsqword(0x60);
}

wstring utils::getMainModuleName() {
    PPEB peb = getPeb();
    LIST_ENTRY moduleList = peb->Ldr->InMemoryOrderModuleList;

    // Получаем имя модуля (например, msedge.exe)
    wstring fullName = wstring(((PLDR_DATA_TABLE_ENTRY)moduleList.Flink)->FullDllName.Buffer);

    // Оставляем только имя файла
    size_t lastSlash = fullName.find_last_of(L"\\");
    if (lastSlash != wstring::npos) {
        fullName = fullName.substr(lastSlash + 1);
    }

    // Переводим в нижний регистр для надежности
    std::transform(fullName.begin(), fullName.end(), fullName.begin(), ::towlower);

    return fullName;
}

BrowserLocalStateConfig utils::getBrowserConfig() {
    wstring browserModName = getMainModuleName();
    wstring appData = getAppDataPath();

    // !!! ВАЖНО: Имя процесса Edge — msedge.exe, а не edge.exe !!!
    if (browserModName == L"chrome.exe") {
        return BrowserLocalStateConfig{ BrowserType::Chrome, appData + dumper::configs::chrome.localState };
    }
    else if (browserModName == L"brave.exe") {
        return BrowserLocalStateConfig{ BrowserType::Brave, appData + dumper::configs::brave.localState };
    }
    else if (browserModName == L"msedge.exe") { // ИСПРАВЛЕНО
        return BrowserLocalStateConfig{ BrowserType::Edge, appData + dumper::configs::edge.localState };
    }

    // Если не распознали, пробуем Chrome по умолчанию (на всякий случай)
    return BrowserLocalStateConfig{ BrowserType::Chrome, appData + dumper::configs::chrome.localState };
}

wstring utils::getAppDataPath() {
    wchar_t appDataPath[MAX_PATH];
    if (SHGetFolderPathW(NULL, CSIDL_LOCAL_APPDATA, NULL, 0, appDataPath) != S_OK) {
        return L"";
    }
    return wstring(appDataPath);
}