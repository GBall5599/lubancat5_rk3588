# 鲁班猫 5（RK3588 4+32GB）嵌入式 Linux 全栈知识库

本仓库是个人学习 **LubanCat-5（RK3588 4GB RAM + 32GB eMMC）** 与 **M.2 (Key A+E) RTL8822 无线网卡** 的全栈知识库、实验代码库与踩坑日记。

- **开发主机**：Windows（串口调试 / RKDevTool 烧录）+ Ubuntu 22.04 虚拟机（交叉编译 / NFS / SDK 构建）
- **起点定制**：具备 C 语言、Linux 常用命令、基础进程/线程与设备树概念 → **精简基础语法，直奔工程实战**
- **核心主线**：开箱与联调 → 现代 Linux 应用编程 → Bootloader 与系统构建 → 设备树与内核驱动 → PCIe/USB/无线驱动（RTL8822 实战）→ RK3588 特色进阶（MPP / NPU）

---

## 知识库目录导航

```text
lubancat5_rk3588/
├── README.md                          # 总导航与学习进度看板（本文件）
├── docs/
│   ├── 00-hardware-setup/             # Phase 0：硬件防坑、串口/烧录、M.2 RTL8822核查、VM联调
│   ├── 01-linux-app/                  # Phase 1：现代Linux应用实战（CMake/gdbserver/epoll/libgpiod/systemd）
│   ├── 02-bootloader-sys/             # Phase 2：RK3588启动全链路、U-Boot、Kernel/DTS、RootFS构建
│   ├── 03-linux-driver/               # Phase 3：字符设备、设备树插件、并发中断、I2C/SPI/Input驱动
│   ├── 04-pcie-wifi-rtl8822/          # Phase 4：DMA/PCIe/USB/网络子系统 & RTL8822(BE/CE)深度实战
│   └── 05-rk3588-advanced/            # Phase 5：MPP硬编解码、RKNN 6T NPU、RT-Linux、综合项目
├── labs/
│   └── 00-hello-cross/                # Phase 0 交叉编译 + 读取板卡设备树型号验证实验
├── cheatsheets/
│   └── rk3588-quick-ref.md            # 高频速查表（串口、U-Boot、DTBO、PCIe/USB、GDB）
└── troubleshooting/
    └── README.md                      # 踩坑日记（报错现象 -> 根因 -> 解决方案）
```

---

## 学习进度看板（Checklist）

### Phase 0：开箱点亮、硬件核查与联调闭环（约 3~5 天）
> 手册：[docs/00-hardware-setup/01-board-and-rtl8822-guide.md](docs/00-hardware-setup/01-board-and-rtl8822-guide.md)

- [ ] 核对板卡丝印版本（`EBF410149` V1 / V2 / 5IO / 5-BTB）与 12V@2A 电源
- [ ] 连接 1.5Mbps Debug 串口，完整看到 U-Boot → Kernel → Login 日志
- [ ] 安装 Windows RKDriver & RKDevTool，演练一次 Loader / MaskRom 模式烧录（掌握救砖）
- [ ] 断电安装 M.2 (Key A+E) RTL8822 网卡与 IPEX4 天线，运行 `lspci -nn` 确认芯片型号（`10ec:b822` BE 或 `10ec:c822` CE）
- [ ] 打通 Windows ↔ Ubuntu 22.04 VM（桥接网络）↔ 鲁班猫 5 的 SSH + NFS 联调
- [ ] 在 Ubuntu 22.04 VM 上交叉编译 [labs/00-hello-cross](labs/00-hello-cross/) 并在板卡运行成功

### Phase 1：现代 Linux 系统编程与板级应用（加速版，约 1.5~2 周）
> 大纲：[docs/01-linux-app/README.md](docs/01-linux-app/README.md)

- [ ] 掌握 `CMake` 交叉编译工具链 + `gdbserver` 远程源码级调试 + `strace`
- [ ] 实战高并发 `epoll` TCP 服务与多线程同步（互斥锁 / 条件变量 / 无锁环形队列）
- [ ] 用户态硬件控制：`libgpiod`、`termios` UART、`i2c-dev`、`spidev`、`input` 事件子系统
- [ ] 编写 `systemd` 守护服务管理自己的应用
- [ ] **阶段项目 1**：RK3588 边缘状态监控与远程控制守护进程

### Phase 2：Bootloader、启动全链路与系统构建（约 2~3 周）
> 大纲：[docs/02-bootloader-sys/README.md](docs/02-bootloader-sys/README.md)

- [ ] 吃透 RK3588 启动链：`BootROM → TPL(ddrbin) → SPL → ATF(BL31) → U-Boot → uEnv/DTB → Kernel → RootFS`
- [ ] 串口打断 U-Boot，熟练操作环境变量、MMC/EXT4 读取、`fdt` 节点查看与 TFTP 引导
- [ ] 在 Ubuntu 22.04 VM 搭建野火 SDK 环境，独立修改并编译 `uboot.img`（自定义 Logo / 命令）
- [ ] 独立配置编译 Kernel `Image` 与 `.dtb` 并替换验证
- [ ] 体验 Debian（`debootstrap`）与 Buildroot 根文件系统定制，理解 `parameter.txt` 分区表
- [ ] **阶段项目 2**：打造并烧录专属定制版 RK3588 系统镜像

### Phase 3：设备树与 Linux 内核驱动核心（约 4~5 周）
> 大纲：[docs/03-linux-driver/README.md](docs/03-linux-driver/README.md)

- [ ] Out-of-tree 内核模块编译、字符设备（`cdev` + `ioctl` + 自动设备节点）与内核调试
- [ ] 总线-设备-驱动模型、`platform` 驱动、精读 `rk3588-lubancat-5.dts`、手写 `.dtbo` 设备树插件
- [ ] 8 核 SMP 并发控制（自旋锁 / 互斥锁 / 原子操作 / RCU）、内核定时器、线程化中断、阻塞/非阻塞与 `poll`
- [ ] 核心子系统实战：Pinctrl & GPIO（`gpiod_*`）、Input、I2C/SPI + `Regmap`、PWM/IIO(ADC)
- [ ] **阶段项目 3**：手写完整 I2C/SPI 外设驱动（DTBO + Regmap/中断 + Sysfs + 用户态测试 App）

### Phase 4：高级驱动子系统与 M.2 RTL8822 深度实战（约 2~3 周）
> 大纲：[docs/04-pcie-wifi-rtl8822/README.md](docs/04-pcie-wifi-rtl8822/README.md)

- [ ] 深入理解 DMA/IOMMU、PCIe（配置空间 / BAR / MSI）、USB（URB / `btusb`）、网络设备（`sk_buff` / `mac80211`）
- [ ] 结合原理图分析鲁班猫 5 M.2 E-Key 的 PCIe 通道、3.3V 供电、复位与 `W_DISABLE#` 设备树节点
- [ ] 源码级配置/移植 `rtw88`（或 RK SDK 厂商驱动）与 `btusb/btrtl`，部署 firmware 并排查 PCIe ASPM 坑
- [ ] **阶段项目 4**：RTL8822 Wi-Fi + 蓝牙全功能调通、`hostapd` 5G 热点与 `iperf3` 吞吐压测

### Phase 5：RK3588 特色能力与综合毕业项目（长期进阶）
> 大纲：[docs/05-rk3588-advanced/README.md](docs/05-rk3588-advanced/README.md)

- [ ] MPP 视频硬编解码 + GStreamer / FFmpeg 硬解推流
- [ ] RKNN-Toolkit2 + 6 TOPS NPU 边缘 AI 推理（4GB 内存优化）
- [ ] 选修：RT-Linux 实时内核 / Docker 轻量化服务 / A/B OTA 升级 / Qt-DRM 界面
- [ ] **毕业项目**：智能边缘视觉终端 或 高可靠嵌入式工业中控

---

## 核心参考资料

- **野火官方资料中心**：<https://doc.embedfire.com/products/link/zh/latest/linux/ebf_lubancat.html>
- **野火 RK3588 快速使用手册**：<https://doc.embedfire.com/linux/rk3588/quick_start/zh/latest/README.html>
- **野火应用开发指南**：<https://doc.embedfire.com/linux/rk356x/linux_base/zh/latest/index.html>
- **野火镜像构建与部署**：<https://doc.embedfire.com/linux/rk356x/build_and_deploy/zh/latest/index.html>
- **野火驱动开发指南**：<https://doc.embedfire.com/linux/rk356x/driver/zh/latest/index.html>
- **野火配套源码仓**：<https://github.com/LubanCat/lubancat_rk_code_storage>
- **Bootlin 现代嵌入式 Linux / 内核驱动讲义**：<https://bootlin.com/docs/>
- **Linux 内核官方文档**：<https://docs.kernel.org/>
