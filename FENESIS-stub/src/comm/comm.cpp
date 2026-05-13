#include "comm.h"

// DLL только подключается к пайпу, который создал KeyDumper
HANDLE comm::connectToPipe() {
    return CreateFile(
        L"\\\\.\\pipe\\ZeroCrumb",
        GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );
}

PBYTE comm::readAppBoundKey(HANDLE hPipe) {
    // ИСПРАВЛЕНИЕ: Выделяем память в куче (new), чтобы данные не терялись при выходе из функции
    PBYTE key = new BYTE[keySize];
    DWORD bytesRead = 0;

    BOOL result = ReadFile(
        hPipe,
        key,
        keySize,
        &bytesRead,
        NULL
    );

    if (!result || bytesRead == 0) {
        delete[] key; // Если не прочитали, чистим память
        return NULL;
    }
    else {
        return key; // Возвращаем валидный указатель
    }
}