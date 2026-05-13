#include "protection/antivm.h"
#include "xorstr.h"
#include <algorithm>

namespace AntiVM {

    // Функция для получения вендора гипервизора через CPUID leaf 0x40000000
    std::string get_hypervisor_vendor() {
        int cpuInfo[4] = { 0 };
        __cpuid(cpuInfo, 0x40000000);

        // Если гипервизора нет, этот лист может вернуть нули или мусор, 
        // но на реальном железе обычно 0x40000000 не возвращает валидную строку вендора в этом месте так же явно.
        // Однако, корректная проверка наличия гипервизора - бит 31 в ECX при leaf 1.

        int cpuInfoLeaf1[4] = { 0 };
        __cpuid(cpuInfoLeaf1, 1);
        if (!(cpuInfoLeaf1[2] & (1 << 31))) {
            return ""; // Гипервизор не обнаружен (бит hypervisor present = 0)
        }

        // Читаем вендора из EBX, ECX, EDX
        char vendor[13];
        memcpy(vendor, &cpuInfo[1], 4);     // EBX
        memcpy(vendor + 4, &cpuInfo[2], 4); // ECX
        memcpy(vendor + 8, &cpuInfo[3], 4); // EDX
        vendor[12] = '\0';

        return std::string(vendor);
    }

    bool check() {
        std::string vendor = get_hypervisor_vendor();

        // Список известных вендоров VM
        std::vector<std::string> blacklist = {
            xorstr("VMwareVMware"),
            xorstr("VBoxVBoxVBox"),
            xorstr("KVMKVMKVM\0\0\0"),
            xorstr("XenVMMXenVMM"),
            xorstr("prl hyperv"),   // Parallels
            xorstr("bhyve bhyve")
        };

        for (const auto& blocked : blacklist) {
            if (vendor == blocked) {
                return true; // VM обнаружена
            }
        }

        return false;
    }
}