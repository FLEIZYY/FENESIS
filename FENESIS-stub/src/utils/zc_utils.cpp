#include "utils/zc_utils.h"

std::string zc_utils::getEnvVar(LPCSTR name) {
	CHAR envVar[MAX_PATH];
	GetEnvironmentVariableA(name, envVar, MAX_PATH);
	return std::string(envVar);
}