#pragma once
#include <windows.h>
#include <string>

namespace zc_utils {
	std::string getEnvVar(LPCSTR name);
}