#ifndef NETWORK_H
#define NETWORK_H

#include <string>

std::string get_external_ip();

std::string get_local_ips();


std::string get_cpu_info();

std::string get_ram_info();

std::string get_gpu_info();

std::string get_windows_version();

std::string generate_compact_system_report();

bool save_network_info(const std::string& file_path);

#endif