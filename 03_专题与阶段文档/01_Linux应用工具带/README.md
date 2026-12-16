# Phase 1：现代 Linux 系统编程与板级应用（加速版）

> 你已有 C 语言、Linux 命令和基础进程/线程功底，因此本阶段**跳过入门语法**，直接对标真实嵌入式 Linux 应用工程师的日常工作流。

## 学习模块与实战清单

### 1. 工程化构建与远程调试（2~3 天）
- [ ] **Makefile & CMake 交叉编译**：掌握 `toolchain-aarch64.cmake` 管理多文件工程与第三方库链接（`pkg-config` / `sysroot`）。
- [ ] **远程源码级调试**：板卡端运行 `gdbserver :2345 ./app`，Ubuntu 22.04 VM 运行 `gdb-multiarch` 断点单步调试。
- [ ] **运行时诊断利器**：`strace` 追踪系统调用、`ldd`/`readelf` 查动态库依赖、`valgrind`/`AddressSanitizer` 查内存泄漏、`htop`/`iotop` 看性能。

### 2. 高可靠并发与网络编程（4~5 天）
- [ ] **文件 I/O 深度**：`open`/`ioctl`/`fcntl`（非阻塞模式）、`mmap` 零拷贝内存映射。
- [ ] **多线程同步规范**：`pthread_mutex`、`pthread_cond`、生产者-消费者队列、优雅退出（`signalfd` 或 `sigaction` 拦截 `SIGINT`/`SIGTERM`）。
- [ ] **I/O 多路复用**：重点吃透 **`epoll`**（LT 水平触发 vs ET 边缘触发），写出单线程高并发 TCP 服务端。

### 3. RK3588 板级外设用户态编程（4~5 天）
- [ ] **现代 GPIO（`libgpiod`）**：使用 `/dev/gpiochip*` 与 `gpiod` C API 控制 LED、监听按键边沿事件（替代已废弃的 `/sys/class/gpio`）。
- [ ] **串口 UART**：基于 `termios` 编写原始二进制收发程序（配置波特率、非规范模式、超时与 `epoll` 监听）。
- [ ] **I2C & SPI 用户态**：使用 `i2c-tools`（`i2cdetect`/`i2cget`/`i2cset`）探测外设，通过 `/dev/i2c-*`（`I2C_RDWR` ioctl）与 `/dev/spidev*` 编写传感器驱动原型。
- [ ] **Input 子系统**：读取 `/dev/input/event*` 中的 `struct input_event` 结构体。
- [ ] **Systemd 服务化**：编写 `.service` 文件实现开机自启、崩溃自动拉起（`Restart=always`）与 `journalctl` 日志查询。

## 阶段实战项目 1：RK3588 边缘监控与控制守护进程
- **需求**：
  1. 采集线程：定时读取 `/sys/class/thermal/thermal_zone*/temp`（RK3588 CPU/GPU/NPU 温度）、CPU 频率、内存占用及一路 GPIO/I2C 状态。
  2. 网络线程：基于 `epoll` 提供 TCP/命令行协议接口，支持查询状态、远程控制 LED/PWM 风扇。
  3. 部署方式：CMake 交叉编译 + `systemd` 托管运行 + `gdbserver` 实测调试。
- **代码目录**：后续放在 `04_实验代码/01_现代应用实战/`。
