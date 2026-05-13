#include "decrypt.h"

BOOL decryptor::initSodium() {
    return sodium_init() != -1;
}

string decryptor::decrypt(PBYTE key, vector<BYTE>& ciphertext) {
    // Защита от пустых или слишком коротких данных
    if (ciphertext.size() <= 15) {
        return defaultResult;
    }

    SIZE_T ciphertextSize = ciphertext.size() - 15;

    PBYTE nonce = new BYTE[12];
    std::copy_n(ciphertext.begin() + 3, 12, nonce);

    PBYTE outCiphertext = new BYTE[ciphertextSize];
    std::copy_n(ciphertext.begin() + 15, ciphertextSize, outCiphertext);

    // Размер расшифрованных данных будет меньше или равен шифротексту
    PBYTE decrypted = new BYTE[ciphertextSize];
    ULONGLONG decryptedLen = 0;

    // Пытаемся расшифровать
    int result = crypto_aead_aes256gcm_decrypt(decrypted, &decryptedLen, NULL, outCiphertext, ciphertextSize, NULL, 0, nonce, key);

    // Освобождаем временные буферы
    delete[] nonce;
    delete[] outCiphertext;

    if (result != 0) {
        delete[] decrypted;
        return defaultResult; // "N/A"
    }

    string decryptedStr((CHAR*)(decrypted), decryptedLen);
    delete[] decrypted;

    // --- ИСПРАВЛЕНИЕ КРАША ---
    // ZeroCrumb пытается отрезать первые 32 байта (метаданные AppBound).
    // Если строка короче, substr(32) вызывает краш.
    if (decryptedStr.length() > 32) {
        return decryptedStr.substr(32);
    }

    // Если данных мало, возвращаем как есть или N/A, но не крашимся
    return defaultResult;
}