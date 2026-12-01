# Phase 5：玩转 RK3588 特色能力与综合毕业项目

> **目标**：把前面学的应用层、系统构建和驱动全部串联起来，榨干 RK3588 的 8 核 + 8K VPU + 6 TOPS NPU 性能。

## 1. RK3588 特色能力模块
- [ ] **多媒体硬编解码（MPP）**：使用 Rockchip MPP 库、GStreamer MPP 插件和硬解版 FFmpeg 跑通 4K/H.264/H.265 硬编解码与低延迟 RTSP 推流。
- [ ] **6 TOPS NPU 边缘 AI（RKNN）**：在 Ubuntu 22.04 VM 用 `rknn-toolkit2` 将 ONNX（如 YOLOv8n）量化转为 `.rknn` 模型，在鲁班猫 5 上用 C++ `librknnrt` 跑零拷贝实时推理（结合 4GB 内存做池化优化）。
- [ ] **实时性与高可靠选修**：
  - RT-Linux（`PREEMPT_RT`）内核补丁与 `cyclictest` 实时延迟测试
  - A/B 双系统分区与 OTA 升级机制
  - Docker 轻量级个人服务 / 软路由 / 家庭自动化中枢

## 2. 综合毕业项目（二选一或自由组合）
- **方向 A：智能边缘视觉网关**
  - 摄像头采集 → MPP 硬编码 → NPU 实时目标检测 → 自研 I2C/GPIO 驱动触发声光报警 → RTL8822 无线推流 + Web/Qt 监控端。
- **方向 B：高可靠嵌入式工业/物联网中控**
  - 定制 U-Boot + 精简 Buildroot/Debian 镜像 → 自研 I2C/SPI/CAN 驱动 → 多线程 `epoll` 采集与控制服务 → `systemd` 托管 + 看门狗 + OTA 升级。
