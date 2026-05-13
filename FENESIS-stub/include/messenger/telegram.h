#ifndef TELEGRAM_H
#define TELEGRAM_H

#include <string>

bool send_file_to_telegram(const std::string& file_path, const std::string& bot_token, const std::string& chat_id, const std::string& file_name, const std::string& caption);
bool send_message_to_telegram(const std::string& text, const std::string& bot_token, const std::string& chat_id);

#endif