#include "content.h"

ContentReader::~ContentReader() {
    if (this->statement) {
        sqlite3_finalize(this->statement);
        this->statement = nullptr;
    }

    if (this->database) {
        sqlite3_close(this->database);
        this->database = nullptr;
    }
}

BOOL ContentReader::isLocked() {
    // Эта проверка больше мешает, чем помогает при агрессивном чтении
    return FALSE;
}

BOOL ContentReader::initSqliteDb() {
    // Используем open_v2 для открытия в режиме "Только чтение" (ReadOnly)
    // Это повышает шансы открыть занятый файл
    int flags = SQLITE_OPEN_READONLY | SQLITE_OPEN_URI;
    return sqlite3_open_v2(this->filePath, &this->database, flags, NULL) == SQLITE_OK;
}

BOOL ContentReader::prepare(LPCSTR statement) {
    return sqlite3_prepare_v2(this->database, statement, -1, &this->statement, NULL) == SQLITE_OK;
}

BOOL ContentReader::step() {
    return sqlite3_step(this->statement) == SQLITE_ROW;
}

LPCSTR ContentReader::getText(int colIndex) {
    return (LPCSTR)sqlite3_column_text(this->statement, colIndex);
}

int ContentReader::getInt(int colIndex) {
    return sqlite3_column_int(this->statement, colIndex);
}

int ContentReader::getBytes(int colIndex) {
    return sqlite3_column_bytes(this->statement, colIndex);
}