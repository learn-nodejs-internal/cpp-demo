# 项目说明
nodejs内部机制实示例demo


快速安装（在libnode-dev 18.19.1 运行成功）

```bash
sudo apt-get update
sudo apt-get install -y build-essential curl pkg-config libnode-dev

```

编译与运行

```bash
mkdir -p build && cd build
cmake ..
cmake --build . -- -j$(nproc)
```

运行生成的可执行文件（在 `build/`）：

```bash
./embed_node   # 使用c++ 调用nodejs api执行js
./simple_node  # 简化版本的nodejs
./uv_demo      # libuv 事件循环示例
./v8_demo      # c++ 直接使用 V8 API 的示例
```

说明：四个 demo 的功能如上，具体实现请查看 `src/*.cpp`。

