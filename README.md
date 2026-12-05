\# Universal Firmware Editor (UFE)



A modular, soon to become cross-platform firmware analysis and binary editing tool built with C++20 and Qt 6.



\*(Insert your screenshot here!)\*



\## Features (v0.1.0)

\* \*\*Efficient Binary Engine:\*\* Reads files in 64KB chunks with an edit overlay, allowing you to open 500MB+ firmwares without running out of RAM.

\* \*\*Hex \& ASCII Editor:\*\* Full hex editing with Undo/Redo (`Ctrl+Z` / `Ctrl+Y`) and visual highlighting of modified bytes.

\* \*\*Search Engine:\*\* Search for Hex patterns or ASCII strings with cross-chunk boundary support.

\* \*\*Format Detection (Plugins):\*\* Extensible `FormatHandler` architecture. Currently supports:

&#x20; \* Windows PE (.exe/.dll)

&#x20; \* ELF Executables (Linux)

&#x20; \* Android Boot Images

&#x20; \* U-Boot uImage

&#x20; \* Broadcom TRX

&#x20; \* SquashFS Filesystems

&#x20; \* GZIP Compressed

&#x20; \* ZIP Archives

\* \*\*Section Extraction:\*\* Parse and extract specific partitions/payloads from recognized firmwares.

\* \*\*String Extraction:\*\* Manually scan for printable ASCII strings (similar to the `strings` command).

\* \*\*Inspector:\*\* View detailed data for any selected byte (Hex, Dec, Bin, ASCII).



\## Architecture

UFE is designed with a strict separation of concerns:

\* `ufe\_core`: The binary engine (`BinaryDocument`), independent of the GUI.

\* `formats`: The plugin registry and format handlers.

\* `ui`: Qt 6 Widgets implementation.



\## Building from Source



\### Prerequisites

\* C++20 compiler (MSVC 2022, GCC, or Clang)

\* CMake 3.20+

\* Qt 6.5+



\### Windows (MSVC)

```bash

cmake -S . -B build -DCMAKE\_PREFIX\_PATH="C:/Qt/6.x.x/msvc2022\_64"

cmake --build build --config Release

