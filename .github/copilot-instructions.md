<!-- Use this file to provide workspace-specific custom instructions to Copilot. For more details, visit https://code.visualstudio.com/docs/copilot/copilot-customization#_use-a-githubcopilotinstructionsmd-file -->

# C++ Packet Send Project Setup

## Project Overview
C++ проект для отправки пакетов данных, использующий CMake как систему сборки.

## Build Instructions

1. **Install CMake** (if not already installed)
   - Download from https://cmake.org/download/
   - Ensure CMake is in your system PATH

2. **Build the project**
   ```bash
   cd c:\Users\ADMIN\Projects\CplusPacketSend
   mkdir build
   cd build
   cmake ..
   cmake --build .
   ```

3. **Run the executable**
   - Windows: `build\Debug\CplusPacketSend.exe`
   - Linux/Mac: `./build/CplusPacketSend`

## Project Structure
- `src/` - Source files (.cpp)
- `include/` - Header files (.h, .hpp)
- `build/` - Build artifacts (generated, ignored by git)
- `CMakeLists.txt` - CMake configuration

## VS Code Configuration
- Recommended extensions: C/C++ (ms-vscode.cpptools), CMake (twxs.cmake)
