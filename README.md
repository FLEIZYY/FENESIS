# ⚡ FENESIS

> Advanced System Analysis & Data Retrieval Tool

![C++](https://img.shields.io/badge/Language-C++20-00599C?style=for-the-badge&logo=c%2B%2B)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows)
![Status](https://img.shields.io/badge/Status-Private-red?style=for-the-badge)

## 📜 Description

**FENESIS** is a modular, high-performance C++ dynamic link library (DLL) designed for comprehensive system diagnostics and local data retrieval. The project utilizes native Windows APIs to minimize dependencies and ensure stealth execution.

Key architecture points:
*   **Multithreaded execution** for rapid data collection.
*   **Zero-dependency** crypto implementation (AES-GCM/DPAPI).
*   **Stealth mechanisms** to evade analysis environments (Sandboxes/VMs).

---

## ✅ Implementation Status

### 🌐 Browser Module
- [x] **Chromium Based** (Chrome, Edge, Brave, Opera/GX, Yandex)
    - [x] Cookies (JSON format)
    - [x] Passwords (Decrypted)
    - [x] Master Key Extraction (Local State)
- [x] **Gecko Based** (Firefox)
    - [x] Profiles scanning
    - [x] Cookies parsing (sqlite3)

### 💬 Messenger Module
- [x] **Discord**
    - [x] All clients support (Stable, Canary, PTB, Lightcord)
    - [x] LevelDB scanning & Regex extraction
    - [x] AES-GCM Decryption
    - [x] Deduplication of tokens
- [x] **Telegram**
    - [x] TData folder extraction
    - [x] Process detection & Session grabbing

### 💻 System & Network
- [x] Screenshot capture (GDI+)
- [x] IP Address (Local & Public)
- [x] Hardware Info (CPU, GPU, RAM)
- [x] OS Version parsing

### 📦 Core
- [x] Multithreading (std::thread)
- [x] Memory compression (Miniz ZIP)
- [x] Exfiltration (Telegram API)
- [ ] Self-delete (In Progress)

---

## 🛠 Build Instructions

1.  Open `FENESIS.sln` in **Visual Studio 2022**.
2.  Select configuration: **Release | x64**.
3.  Ensure `C++17` standard is enabled in project properties.
4.  Build the solution.

## ⚠️ Disclaimer

This software is for **educational purposes and authorized security research only**. The author takes no responsibility for any misuse of this code.
