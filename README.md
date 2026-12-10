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
> 手册：[docs/00-hardware-setup/01-board-and-rtl8822-guide.md](docs/00-hardware-setup/01-board-and-rtl8822-guide.md) ｜ 基线评估：[docs/00-hardware-setup/baseline-assessment.md](docs/00-hardware-setup/baseline-assessment.md) ｜ 点亮实录：[docs/00-hardware-setup/02-board-bringup-record.md](docs/00-hardware-setup/02-board-bringup-record.md)

- [x] 完成个人基础评估与差异化路线定制（详见 `baseline-assessment.md`）
- [ ] 核对板卡丝印版本（当前 DTB 已确认 `Embedfire LubanCat-5 V2`，待目视核对 PCB 丝印 `EBF410149V2R0`）与 12V@2A 电源
- [x] 连接 1.5Mbps Debug 串口（CH343 稳定无乱码），完整看到 TPL/SPL → ATF → U-Boot → Kernel 5.10.160 → Debian 11 Login 日志
- [ ] 核对 Windows RKDriver（已装）& RKDevTool，演练一次 Loader / MaskRom 模式烧录（掌握救砖）
- [x] 断电安装 M.2 (Key A+E) RTL8822 网卡与 IPEX4 天线，确认 PCIe Wi-Fi 为 **RTL8822BE `[10ec:b822]`**（`rtw_8822be` 已联网）、USB 蓝牙为 **`[0bda:b00b]`**（`hci0` `UP RUNNING`）
- [x] 启动独立 Ubuntu 22.04 VM，配置桥接与交叉工具链，打通 Windows ↔ VM ↔ 鲁班猫 5（`eth0` `172.16.21.50/24`）的 SSH + NFS 联调（`/mnt/nfs` 已挂载 `172.16.21.35:/srv/nfs/rk3588`）
- [x] 在 Ubuntu 22.04 VM 上交叉编译 [labs/00-hello-cross](labs/00-hello-cross/) 并在板卡通过 NFS 运行成功（实测 8 核 aarch64 / 3901 MiB / `LubanCat-5 V2`；已记录 `GLIBC_2.34` 错配，待下次配 Sysroot 治本动态链接）

### Phase 1：现代 Linux 系统编程与板级应用（加速版，约 1.5~2 周）
> 大纲：[docs/01-linux-app/README.md](docs/01-linux-app/README.md)（跳过 C 语法与基础命令，聚焦现代工程链）

- [ ] **重点**：掌握 `CMake` 交叉编译工具链 + `gdbserver` 远程源码级调试 + `strace`
- [ ] **重点**：实战高并发 `epoll`（LT/ET）TCP 服务与多线程同步（互斥锁 / 条件变量 / 环形队列）
- [ ] **重点**：用户态硬件控制：`libgpiod`、`termios` UART、`i2c-dev`（进阶协议封装）、`spidev`、`input` 事件子系统
- [ ] **重点**：编写常驻型 `systemd` 守护服务管理自己的应用
- [ ] **阶段项目 1**：RK3588 边缘状态监控与远程控制守护进程

### Phase 2：Bootloader、启动全链路与系统构建（约 2~3 周）
> 大纲：[docs/02-bootloader-sys/README.md](docs/02-bootloader-sys/README.md)（借力既有固件调试经验，直攻 ARM64/RK3588 链路）

- [ ] **重点**：吃透 RK3588 启动链：`BootROM → TPL(ddrbin) → SPL → ATF(BL31) → U-Boot → uEnv/DTB → Kernel → RootFS`
- [ ] 串口打断 U-Boot，熟练操作环境变量、MMC/EXT4 读取、`fdt` 节点查看与 TFTP 引导
- [ ] **重点**：在 Ubuntu 22.04 VM 搭建野火 SDK 环境，独立修改并编译 `uboot.img`（自定义 Logo / 命令）
- [ ] **重点**：独立配置编译 Kernel `Image` 与 `.dtb` 并替换验证
- [ ] 体验 Debian（`debootstrap`）与 Buildroot 根文件系统定制，理解 `parameter.txt` 分区表
- [ ] **阶段项目 2**：打造并烧录专属定制版 RK3588 系统镜像

### Phase 3：设备树与 Linux 内核驱动核心（约 3.5~4.5 周）
> 大纲：[docs/03-linux-driver/README.md](docs/03-linux-driver/README.md)（跳过已实操的模块入门与空 `kobject`/`bus` 最小链，直攻核心难点）

- [ ] 快速过桥：RK3588 Out-of-tree 模块交叉编译验证 + **重点补齐完整字符设备（`cdev` + `ioctl` + 自动设备节点 + `addr2line` 调试）**
- [ ] **重点**：真实 `platform_driver`、精读 `rk3588-lubancat-5*.dts`、手写 `.dtbo` 设备树插件
- [ ] **核心攻坚**：8 核 SMP 并发控制（`spin_lock_irqsave` / `mutex` / 原子操作 / RCU）、**中断下半部（共享工作队列 & `devm_request_threaded_irq`）与 GPIO→IRQ 映射**、阻塞/非阻塞与 `.poll`
- [ ] **重点**：核心子系统实战：Pinctrl & GPIO（`devm_gpiod_*`）、Input、I2C/SPI + `Regmap`、PWM/IIO(ADC)
- [ ] **阶段项目 3**：手写完整 I2C/SPI 外设驱动（DTBO + Regmap/中断 + Sysfs + 用户态测试 App）

### Phase 4：高级驱动子系统与 M.2 RTL8822 深度实战（约 2~3 周）
> 大纲：[docs/04-pcie-wifi-rtl8822/README.md](docs/04-pcie-wifi-rtl8822/README.md)

- [ ] **重点**：深入理解 DMA/IOMMU、PCIe（配置空间 / BAR / MSI）、USB（URB / `btusb`）、网络设备（`sk_buff` / `mac80211`）
- [ ] 结合原理图分析鲁班猫 5 M.2 E-Key 的 PCIe 通道、3.3V 供电、复位与 `W_DISABLE#` 设备树节点
- [ ] **重点**：源码级配置/移植 `rtw88`（或 RK SDK 厂商驱动）与 `btusb/btrtl`，部署 firmware 并排查 PCIe ASPM 坑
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

---

## 最近学习日志

| 日期 | 学了什么 / 完成了什么 | 下一步计划 |
| :--- | :--- | :--- |
| 2026-12-01 | 克隆仓库到本地、结合既有知识库完成基础评估与路线微调（`baseline-assessment.md`）、核查 Windows 本机工具与串口/驱动环境 | 启动 Ubuntu 22.04 VM 核查磁盘/网络/交叉工具链，随后进入 Phase 0 上板核查丝印、串口与 M.2 RTL8822 |
| 2026-12-09 | CH343 1.5Mbps 点亮 LubanCat-5 V2（Debian 11 / Kernel 5.10.160）；实锤 M.2 网卡为 **RTL8822BE**（`[10ec:b822]` + `[0bda:b00b]`）并解决 `rtw_8822be` ASPM/省电坑（`[坑 #005]`）；打通 Windows ↔ 独立 `ubuntu2204_rk` VM ↔ 板卡三方网络、免密 SSH 与 NFS；通过 `-static` 跑通 `labs/00-hello-cross` 并排查记录 `GLIBC_2.34` 错配（`[坑 #006]`） | 1. 核对 PCB 丝印并按需演练 RKDevTool Loader/MaskRom 烧录；2. 配好目标板 Debian 11 Sysroot（或确定换刷/自裁剪系统方案）实现动态库交叉编译；3. 正式进入 Phase 1（`CMake` + `gdbserver` + `epoll` + `libgpiod`） |
