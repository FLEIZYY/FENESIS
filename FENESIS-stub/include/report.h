#ifndef REPORT_H
#define REPORT_H

#include <string>
#include <map>
#include <mutex>

// Класс для сбора статистики
class ReportStats {
public:
    static void addCookies(const std::string& browserName, int count);
    static std::string getBrowserReport();
    static void clear(); // Очистка перед новым запуском (на всякий случай)

private:
    static std::map<std::string, int> cookieCounts;
    static std::mutex mtx;
};

std::string generate_compact_system_report();
std::string get_messenger_status();

#endif