#ifndef UTILS_H
#define UTILS_H

#include <string>

std::string get_username();

std::string get_computer_name();

std::string get_system_language();

std::string get_current_time();

std::string generate_random_folder_name(size_t length = 8);

std::string get_temp_path();

std::wstring string_to_wstring(const std::string& str);
std::wstring sstring_to_wstring(const std::string& str);
std::string wstring_to_string(const std::wstring& wstr);


#endif