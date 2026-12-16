# 鲁班猫 5（RK3588 4+32GB）嵌入式 Linux 全栈知识库

本仓库是个人学习 **LubanCat-5（RK3588 4GB RAM + 32GB eMMC）** 与 **M.2 (Key A+E) RTL8822BE 无线网卡** 的全栈学习计划、实验代码库、板端实录与踩坑日记。

- **开发主机**：Windows（串口调试 / RKDevTool 烧录）+ 独立 Ubuntu 22.04 虚拟机 `ubuntu2204_rk`（交叉编译 / NFS / SDK 构建）
- **起点定制**：具备 C 语言、Linux 常用命令、基础进程/线程与设备树概念 → **精简基础语法，直奔工程实战**
- **学习总计划**：[01_RK3588全栈学习总计划（结合网盘资料）.md](01_学习计划/01_RK3588全栈学习总计划（结合网盘资料）.md) ｜ [02_网盘资料索引与学习映射表.md](01_学习计划/02_网盘资料索引与学习映射表.md)
- **知识库联动**：本地仓库存计划、代码、实录与踩坑原记录；跨项目通用知识、学习理解证据与项目停点同步沉淀至 Obsidian 知识库（`E:\Obsidian知识库\obsidian笔记\知识库`）

---

## 项目目录导航（序号 + 中文归档）

```text
lubancat_rk3588/
├── README.md                                  # 总导航与学习进度看板（本文件）
├── 00_网盘资料/                               # 野火教程/硬件原理图/镜像/RK官方文档/SDK（本地大文件，已 .gitignore）
├── 01_学习计划/                               # 结合网盘资料修订的全栈学习总计划、知识库联动规范与资料映射表
│   ├── 01_RK3588全栈学习总计划（结合网盘资料）.md
│   └── 02_网盘资料索引与学习映射表.md
├── 02_硬件与环境/                             # Phase 0：开箱核查指南、真机点亮实录、个人基础评估
│   ├── 01_开箱点亮与RTL8822核查指南.md
│   ├── 02_真机点亮与双网口联调实录.md
│   └── 03_个人基础评估与路线定制.md
├── 03_专题与阶段文档/                         # Phase 1~5 分阶段专题大纲
│   ├── 01_Linux应用工具带/                    # Phase 1：CMake/gdbserver/epoll/libgpiod/systemd
│   ├── 02_系统构建与Bootloader/               # Phase 2：RK3588启动链、U-Boot、Kernel/DTS、RootFS构建
│   ├── 03_Linux驱动参考大纲/                  # Phase 3：字符设备、DTBO、SMP并发中断、I2C/SPI/Regmap
│   ├── 04_PCIe与RTL8822专题/                  # Phase 4：DMA/IOMMU/PCIe/USB/无线栈 & RTL8822BE深度实战
│   └── 05_RK3588特色进阶/                     # Phase 5：MPP硬编解码、RKNN 6T NPU、RT-Linux、综合项目
├── 04_实验代码/                               # 各阶段动手实验代码
│   └── 00_交叉编译验证/                       # Phase 0 交叉编译 + 读取板卡设备树型号验证实验
├── 05_速查手册/                               # 高频命令速查表
│   └── RK3588高频速查表.md
└── 06_踩坑日记/                               # 踩坑日记（报错现象 -> 排查 -> 根因 -> 解决方案）
    └── README.md
```

---

## 学习进度看板（Checklist）

> 结合 `00_网盘资料` 后的路线调整、系统基线二选一（Debian 12 + 6.1.99 vs Debian 11 + Sysroot）及 Obsidian 知识库更新规则，详见 [01_RK3588全栈学习总计划（结合网盘资料）.md](01_学习计划/01_RK3588全栈学习总计划（结合网盘资料）.md)。

### Phase 0：开箱点亮、硬件核查与联调闭环（约 3~5 天，剩余收尾 0.5 天）
> 手册：[01_开箱点亮与RTL8822核查指南.md](02_硬件与环境/01_开箱点亮与RTL8822核查指南.md) ｜ 基线评估：[03_个人基础评估与路线定制.md](02_硬件与环境/03_个人基础评估与路线定制.md) ｜ 点亮实录：[02_真机点亮与双网口联调实录.md](02_硬件与环境/02_真机点亮与双网口联调实录.md)

- [x] 完成个人基础评估与差异化路线定制（详见 [03_个人基础评估与路线定制.md](02_硬件与环境/03_个人基础评估与路线定制.md)）
- [ ] 目视核对板卡 PCB 丝印版本（对照 `00_网盘资料/2-硬件/LubanCat5/` V2R2 硬件变更通知，确认 `V2R0` 还是 `V2R2`）与 12V@2A 电源
- [x] 连接 1.5Mbps Debug 串口（CH343 稳定无乱码），完整看到 TPL/SPL → ATF → U-Boot → Kernel 5.10.160 → Debian 11 Login 日志
- [ ] 使用网盘 `RKDevTool v3.37` 演练一次 Loader / MaskRom 模式烧录（并拍板是否提前升级到网盘 `Debian 12 Lite + Kernel 6.1.99` 新镜像）
- [x] 断电安装 M.2 (Key A+E) RTL8822 网卡与 IPEX4 天线，确认 PCIe Wi-Fi 为 **RTL8822BE `[10ec:b822]`**（`rtw_8822be` 已联网并关闭 ASPM/省电坑）、USB 蓝牙为 **`[0bda:b00b]`**（`hci0` `UP RUNNING`）
- [x] 启动独立 Ubuntu 22.04 VM（`ubuntu2204_rk`），配置桥接与交叉工具链，打通 Windows ↔ VM ↔ 鲁班猫 5（`eth0` `172.16.21.50/24`）的 SSH + NFS 联调（`/mnt/nfs` 已挂载 `172.16.21.35:/srv/nfs/rk3588`）
- [x] 在 Ubuntu 22.04 VM 上交叉编译 [04_实验代码/00_交叉编译验证](04_实验代码/00_交叉编译验证/) 并在板卡通过 NFS 静态运行成功（待通过换刷 Debian 12 或配置 Sysroot 完成动态链接闭环）

### Phase 1：现代 Linux 系统编程与板级应用（加速版，约 1.5~2 周）
> 大纲：[01_Linux应用工具带/README.md](03_专题与阶段文档/01_Linux应用工具带/README.md)（跳过 C 语法与基础命令，聚焦现代工程链）

- [ ] **重点**：掌握 `CMake` 交叉编译工具链 + `Sysroot` + `gdbserver` 远程源码级调试 + `strace`
- [ ] **重点**：实战高并发 `epoll`（LT/ET）TCP 服务与多线程同步（互斥锁 / 条件变量 / 环形队列）
- [ ] **重点**：用户态硬件控制：`libgpiod`、`termios` UART、`i2c-dev`（进阶协议封装）、`spidev`、`input` 事件子系统
- [ ] **重点**：编写常驻型 `systemd` 守护服务管理自己的应用
- [ ] **阶段项目 1**：RK3588 边缘状态监控与远程控制守护进程

### Phase 2：Bootloader、启动全链路与系统构建（约 2~3 周）
> 大纲：[02_系统构建与Bootloader/README.md](03_专题与阶段文档/02_系统构建与Bootloader/README.md)（借力既有固件调试经验，直攻 ARM64/RK3588 链路）

- [ ] **重点**：吃透 RK3588 启动链：`BootROM → TPL(ddrbin) → SPL → ATF(BL31) → U-Boot → uEnv/DTB → Kernel → RootFS`
- [ ] 串口打断 U-Boot，熟练操作环境变量、MMC/EXT4 读取、`fdt` 节点查看与 TFTP 引导
- [ ] **重点**：在 `ubuntu2204_rk` 部署本地网盘 SDK（`Generic_SDK` / `rk3588_SDK`），独立修改并编译 `uboot.img`（自定义 Logo / 命令）
- [ ] **重点**：独立配置编译 Kernel `Image` 与 `.dtb` 并替换验证
- [ ] 体验 Debian（`debootstrap`）与 Buildroot（复用网盘 `Generic_Full_SDK` + `dl.tar.gz`）根文件系统定制，理解 `parameter.txt` 分区表
- [ ] **阶段项目 2**：打造并烧录专属定制版 RK3588 系统镜像

### Phase 3：设备树与 Linux 内核驱动核心（约 3.5~4.5 周）
> 大纲：[03_Linux驱动参考大纲/README.md](03_专题与阶段文档/03_Linux驱动参考大纲/README.md)（跳过已实操的模块入门与空 `kobject`/`bus` 最小链，直攻核心难点）

- [ ] 快速过桥：RK3588 Out-of-tree 模块交叉编译验证 + **重点补齐完整字符设备（`cdev` + `ioctl` + 自动设备节点 + `addr2line` 调试）**
- [ ] **重点**：真实 `platform_driver`、精读 `rk3588-lubancat-5*.dts` 与 RK `IO-DOMAIN`、手写 `.dtbo` 设备树插件
- [ ] **核心攻坚**：8 核 SMP 并发控制（`spin_lock_irqsave` / `mutex` / 原子操作 / RCU）、**中断下半部（共享工作队列 & `devm_request_threaded_irq`）与 GPIO→IRQ 映射**、阻塞/非阻塞与 `.poll`
- [ ] **重点**：核心子系统实战：Pinctrl & GPIO（`devm_gpiod_*`）、Input、I2C/SPI + `Regmap`、PWM/IIO(ADC)
- [ ] **阶段项目 3**：手写完整 I2C/SPI 外设驱动（DTBO + Regmap/中断 + Sysfs + 用户态测试 App）

### Phase 4：高级驱动子系统与 M.2 RTL8822BE 深度实战（约 2~3 周）
> 大纲：[04_PCIe与RTL8822专题/README.md](03_专题与阶段文档/04_PCIe与RTL8822专题/README.md)

- [ ] **重点**：深入理解 DMA/IOMMU/DMA-BUF、PCIe（配置空间 / BAR / MSI）、USB（URB / `btusb`）、网络设备（`sk_buff` / `mac80211`）
- [ ] 结合网盘原理图分析鲁班猫 5 M.2 E-Key 的 PCIe 通道、3.3V 供电、复位与 `W_DISABLE#` 设备树节点
- [ ] **重点**：基于 SDK 内核源码配置/编译 `rtw88` 与 `btusb/btrtl`，部署 firmware 并从源码级剖析 PCIe ASPM 坑
- [ ] **阶段项目 4**：RTL8822BE Wi-Fi + 蓝牙全功能调通、`hostapd` 5G 热点与 `iperf3` 吞吐压测

### Phase 5：RK3588 特色能力与综合毕业项目（长期进阶）
> 大纲：[05_RK3588特色进阶/README.md](03_专题与阶段文档/05_RK3588特色进阶/README.md)

- [ ] MPP 视频硬编解码 + RGA + GStreamer / 硬解 FFmpeg + MediaMTX 低延迟推流
- [ ] RKNN-Toolkit2 + 6 TOPS NPU 边缘 AI 推理（4GB 内存优化）
- [ ] 选修：RT-Linux 实时内核 / Docker 轻量化服务 / A/B OTA 升级 / Qt-DRM 界面
- [ ] **毕业项目**：智能边缘视觉终端 或 高可靠嵌入式工业中控

---

## 核心参考资料

- **本地网盘资料索引**：[02_网盘资料索引与学习映射表.md](01_学习计划/02_网盘资料索引与学习映射表.md)（`00_网盘资料/` 含野火全套 2026 新版 PDF、原理图、Linux 镜像、Rockchip 官方中文指南与离线 SDK）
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
| 2026-12-01 | 克隆仓库到本地、结合既有知识库完成基础评估与路线微调（[03_个人基础评估与路线定制.md](02_硬件与环境/03_个人基础评估与路线定制.md)）、核查 Windows 本机工具与串口/驱动环境 | 启动 Ubuntu 22.04 VM 核查磁盘/网络/交叉工具链，随后进入 Phase 0 上板核查丝印、串口与 M.2 RTL8822 |
| 2026-12-09 | CH343 1.5Mbps 点亮 LubanCat-5 V2（Debian 11 / Kernel 5.10.160）；实锤 M.2 网卡为 **RTL8822BE**（`[10ec:b822]` + `[0bda:b00b]`）并解决 `rtw_8822be` ASPM/省电坑（`[坑 #005]`）；打通 Windows ↔ 独立 `ubuntu2204_rk` VM ↔ 板卡三方网络、免密 SSH 与 NFS；通过 `-static` 跑通 `04_实验代码/00_交叉编译验证` 并排查记录 `GLIBC_2.34` 错配（`[坑 #006]`） | 1. 核对 PCB 丝印并演练 RKDevTool 烧录；2. 解决动态库交叉编译（Sysroot 或升级镜像）；3. 进入 Phase 1 |
| 2026-12-16 | 完成项目目录全量中文序号归档（`00_网盘资料` ~ `06_踩坑日记`）；盘点已下载网盘资料，在 `01_学习计划/` 编写结合本地资料修订后的全栈学习计划、知识库持续更新闭环规范与网盘资料映射表；补齐各文档新路径链接并同步更新 Obsidian 项目档案 | 1. 目视核对 PCB 丝印（`V2R0` vs `V2R2` 硬件变更通知）；2. 拍板路线 A（用 `RKDevTool v3.37` 提前刷 `Debian 12 Lite + 6.1.99`）或路线 B（保留 Debian 11 + 配 `CMAKE_SYSROOT`）并完成动态链接验证；3. 正式启动 Phase 1 |
