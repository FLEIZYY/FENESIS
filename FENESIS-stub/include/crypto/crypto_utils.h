#pragma once
#include <vector>
#include <string>
#include <windows.h>

// Основная функция (использует Windows API)
std::vector<BYTE> base64_decode(const std::string& in);

// Дополнительная функция (чистый C++, ручная реализация)
std::vector<BYTE> base64_decode_manual(const std::string& in);

std::vector<BYTE> get_master_key_chromium(const std::string& localStatePath);
std::string AESGCMDecrypt(const std::vector<BYTE>& encryptedData, const std::vector<BYTE>& key);