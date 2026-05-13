#pragma once
#pragma once
#include <string>
#include <windows.h>
#include <vector>
#include <filesystem>

// Конвертация строк
std::wstring s2ws_std(const std::string& str);
std::string json_escape_std(const std::string& s);
std::string clean_cookie_value(const std::string& name, const std::string& val);

// Работа с файлами (копирование заблокированных)
bool CopyFileViaMapping_Std(HANDLE hFile, const std::wstring& destPath);
bool CopyLockedFile_Std(const std::wstring& srcPath, const std::wstring& destPath);
std::string copy_db_with_wal(const std::string& srcPath);
