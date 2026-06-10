# FoF External Overlay Tool

A C++ tool developed for the Source Engine game *Fistful of Frags*, demonstrating low-level Windows process interaction, real-time memory reading, and 3D-to-2D angle computation.

## Technical Skills Demonstrated

### Windows API & Process Interaction
- Process enumeration via `CreateToolhelp32Snapshot` and `Process32Next`
- Module enumeration via `Module32First` / `Module32Next` to resolve base addresses of loaded DLLs (`client.dll`, `engine.dll`)
- Cross-process memory access using `ReadProcessMemory` and `WriteProcessMemory`
- Runtime pointer chain resolution through multi-level offset dereferencing

### C++ & Systems Programming
- Manual memory layout mapping via hardcoded offset tables
- Struct-based entity modeling with runtime state tracking
- Use of `uintptr_t` for safe pointer arithmetic
- Dynamic allocation and management of entity vectors
- Commented-out multithreaded GUI subsystem using `std::thread`

### 3D Mathematics & Trigonometry
- Real-time 3D coordinate reading from a live game process
- Euclidean distance computation in 3D space
- Conversion from world-space coordinates to camera view angles using `asin` and degree/radian conversion
- Handling of quadrant-based angle correction for full 360° coverage
- Vertical angle computation accounting for height differential (`zpos`)

### Reverse Engineering Concepts
- Source Engine entity list structure traversal
- Memory offset identification for player state (health, team, alive status, render state)
- Engine view angle address resolution from `engine.dll`

## Build

Compiled with MSVC on Windows. Requires the target game process to be running.

```
cl app.cpp /Fe:FoFAimbot.exe
```

## Notes

Developed as a personal low-level programming exercise to explore Windows internals, reverse engineering, and real-time 3D math. Intended for educational and research purposes on a self-owned game installation.
