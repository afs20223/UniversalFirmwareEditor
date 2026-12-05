# Universal Firmware Editor (UFE)

A modular, soon to become cross-platform firmware analysis and binary editing tool built with C++20 and Qt 6.

<img width="1920" height="1080" alt="fd236489-468c-4ed4-9a94-1b363a386f89" src="https://github.com/user-attachments/assets/c250ab9c-7d05-413a-b76f-26c7a35a82ce" />

## Features (v0.1.0)
* **Efficient Binary Engine:** Reads files in 64KB chunks with an edit overlay, allowing you to open 500MB+ firmwares without running out of RAM.
* **Hex & ASCII Editor:** Full hex editing with Undo/Redo (`Ctrl+Z` / `Ctrl+Y`) and visual highlighting of modified bytes.
* **Search Engine:** Search for Hex patterns or ASCII strings with cross-chunk boundary support.
* **Format Detection (Plugins):** Extensible `FormatHandler` architecture. Currently supports:
  * Windows PE (.exe/.dll)
  * ELF Executables (Linux)
  * Android Boot Images
  * U-Boot uImage
  * Broadcom TRX
  * SquashFS Filesystems
  * GZIP Compressed
  * ZIP Archives
* **Section Extraction:** Parse and extract specific partitions/payloads from recognized firmwares.
* **String Extraction:** Manually scan for printable ASCII strings (similar to the `strings` command).
* **Inspector:** View detailed data for any selected byte (Hex, Dec, Bin, ASCII).

## Architecture
UFE is designed with a strict separation of concerns:
* `ufe_core`: The binary engine (`BinaryDocument`), independent of the GUI.
* `formats`: The plugin registry and format handlers.
* `ui`: Qt 6 Widgets implementation.

## Building from Source

### Prerequisites
* C++20 compiler (MSVC 2022, GCC, or Clang)
* CMake 3.20+
* Qt 6.5+

### Windows (MSVC)
```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvc2022_64"
cmake --build build --config Release
