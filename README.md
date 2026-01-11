# v8_demo (using libnode-dev)

This project shows a minimal example that uses V8 (via headers from `libnode-dev`) to run a small JavaScript snippet from C++.

Prerequisites
- A system with `libnode-dev` installed (provides Node and V8 headers/libs).
- CMake >= 3.10 and a C++17 compiler.

Build

```bash
mkdir -p build && cd build
cmake ..
cmake --build . -- -j
```

Run

```bash
./v8_demo
```

Notes
- The project uses pkg-config to find `node` includes/libs. If your distro provides `node.pc` via `libnode-dev`, CMake should pick it up.
- If linking fails, you may need to adjust `CMakeLists.txt` to point to the correct include/library paths or install additional development packages (e.g. `libv8-dev`).
