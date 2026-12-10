# 个人基础评估与差异化路线调整（Baseline Assessment）

> **评估日期**：2026-12-01  
> **评估依据**：结合本地已有技术笔记、历史板级调试/驱动学习记录，以及当前主机环境核查结果制定（已做脱敏处理，不含任何私有项目或敏感信息）。  
> **状态边界约定**：本评估严格区分 **已有实战经验**、**有概念/局部实验记录（仍需在 RK3588 独立迁移验收）** 与 **薄弱/盲区**；历史笔记或一次问答通过不直接等同于在 RK3588 上已掌握。

---

## 一、个人技术基线评估

| 知识领域 | 当前基础与已有积累 | 明确盲区 / 薄弱项（**重点加粗**） | 路线策略 |
| :--- | :--- | :--- | :--- |
| **C 语言与基础 Linux 操作** | 具备扎实的嵌入式 C、Linux 常用命令、串口日志排查、SSH/SCP 与基础进程/线程认知；有 MobaXterm 串口联调与多平台板卡接口测试经验 | **现代 Linux 应用工程化链路（CMake 交叉工具链文件、`gdbserver` 远程源码级调试、AddressSanitizer/Valgrind）** | 跳过 C 语法与基础命令，直奔工程化实战 |
| **Linux 用户态系统编程** | 接触过网络抓包/UDP 抖动、双网口 Bonding、I2C 用户态 `i2ctransfer`/`i2c-dev`、基本 `systemd` `oneshot` 服务配置 | **`epoll`（LT/ET）高并发模型、多线程同步规范、`libgpiod`（`/dev/gpiochip*`）、`termios` 原始串口协议、常驻型 `systemd` 守护服务设计** | Phase 1 加速版聚焦高并发与现代外设 API |
| **Bootloader 与系统启动** | 有 MIPS/龙芯平台 PMON、UEFI/GRUB、内核启动参数（如 `initcall_blacklist`）及 Buildroot 概念积累；本机已有 Rockchip USB 驱动与 RKDevTool 经验 | **ARM64 / RK3588 启动全链路（`BootROM → TPL(ddrbin) → SPL → ATF(BL31) → U-Boot(FIT) → uEnv/DTB/DTBO → Kernel → RootFS`）、U-Boot 命令行实操与独立编译 `uboot.img` / Kernel / Debian & Buildroot 镜像** | 借力已有固件直觉，重点吃透 RK3588 ARM64 启动链与独立构建 |
| **Linux 内核模块与设备模型** | 已在 RK3566（Linux 6.1）上完成：Out-of-tree 模块构建、`printk`/`module_param`/`EXPORT_SYMBOL`（VM 实验），以及 `kobject`/`kset`/属性、`bus`/`device`/`driver` 匹配与 `probe`/`remove` 最小链板端实操 | **设备模型对象的最终释放追踪、`EXPORT_SYMBOL_GPL`/`modprobe` 依赖管理、`Kconfig` 集成、真实 `platform_driver` + 设备树（DTS/DTBO）落地** | 模块与 kobject/bus 最小概念**标记跳过重复入门**，直接切入 RK3588 真实 DTS/DTBO 与 `platform_driver` |
| **中断、并发与字符设备** | 刚学完中断第一段（能读 `/proc/interrupts`、理解硬中断不能睡眠、了解工作队列提交与“锁内取数、锁外处理”概念） | **中断下半部（`workqueue` / `devm_request_threaded_irq`）代码落地与 `gpio_to_irq`/IRQ 映射关系、8 核 SMP 自旋锁（`spin_lock_irqsave`）与互斥锁实操、完整字符设备（`cdev`/`ioctl`/阻塞/`poll`）从零编写** | **Phase 3 最高优先级攻坚区**：先补齐中断下半部与 SMP 并发代码落地，紧接字符设备与外设子系统 |
| **外设驱动子系统** | 具备 I2C/RTC 分层排查实战经验（分清 `sysfs` 登记、驱动绑定、`i2c-dev` 验证与原生框架） | **现代 `devm_*` 资源托管范式、Pinctrl & `gpiod_*`、Input 子系统、I2C/SPI + `Regmap` 手写驱动** | 结合已有硬件排查直觉，快速从“会排查”升级到“会从零写驱动” |
| **高速总线与无线驱动（PCIe/USB/Wi-Fi）** | 有网卡驱动竞态取证思路（如 `stmmac` 日志分析）与基础设备地址空间认知 | **DMA/IOMMU、PCIe 配置空间/BAR/MSI、USB URB/`btusb`、`sk_buff`/`mac80211` 与 M.2 RTL8822（`rtw88`/固件/ASPM）深度调试** | Phase 4 核心目标，围绕实板 RTL8822 完整打通 |
| **RK3588 特色进阶（MPP / NPU）** | 尚未系统实操 | **Rockchip MPP 硬编解码、RKNN-Toolkit2 模型量化与 6 TOPS NPU 零拷贝推理（4GB 内存优化）** | Phase 5 压轴串联 |

---

## 二、差异化路线调整（相对通用大纲的加速与加粗）

### 可直接跳过 / 极速过桥的内容
1. **Phase 0 工具基础**：Windows 已有 MobaXterm、Rockchip USB 驱动（`rockusb.inf`）与 `RKDevTool` 经验，无需从零学串口软件和驱动安装，直接核对板卡丝印、测 1.5Mbps 串口、验 RTL8822 与跑通三方联调。
2. **Phase 1 入门语法**：跳过 C 语言基础、Shell 常用命令与最基础的文件读写教学。
3. **Phase 3 前置概念**：已在 RK3566 完成 `hello`/`printk`/`module_param`/`EXPORT_SYMBOL` 及 `kobject`/`kset`/`bus-device-driver` 最小链实操；在 RK3588 上不再重复刷一遍空 kobject 实验，直接做一次 **RK3588 内核源码树 Out-of-tree 编译验证** 即可推进。

### 必须重点加粗与实操补齐的内容
1. **Phase 1 核心**：**CMake 交叉编译 + `gdbserver` 远程源码级调试 + `epoll` 高并发 + `libgpiod` + 常驻 `systemd` 服务**。
2. **Phase 2 核心**：**RK3588 启动全链路（TPL/SPL/ATF/U-Boot/FIT/uEnv）+ U-Boot/Kernel 独立编译与单分区替换 + Debian/Buildroot RootFS 对比实操**。
3. **Phase 3 攻坚焦点（承接历史学习停点）**：
   - **彻底打通中断下半部（共享工作队列 & `devm_request_threaded_irq`）与 GPIO→IRQ 映射（告别纯概念，亲自写代码上板验）**；
   - **8 核 SMP 并发锁（`spin_lock_irqsave` / `mutex` / 共享队列锁边界）代码级实操**；
   - **完整字符设备（`cdev` + `ioctl` + 等待队列阻塞/非阻塞 + `.poll` 对接 `epoll`）**；
   - **真实 `rk3588-lubancat-5*.dts` 精读 + 手写 `.dtbo` + `devm_*` + `gpiod_*` + I2C/SPI `Regmap` 驱动**。
4. **Phase 4 攻坚焦点**：**DMA/IOMMU、PCIe（配置空间/BAR/MSI/ASPM）、USB（URB/`btusb`）与 M.2 RTL8822 源码级编译/固件/压测闭环**。

---

## 三、本机开发环境基线快照（2026-12-01）

| 检查项 | 当前状态 | 说明 / 待补齐动作 |
| :--- | :--- | :--- |
| Windows 磁盘空间 | ✅ 充裕 | C 盘可用 281.2 GB、D 盘 354.2 GB、E 盘 734.3 GB |
| 串口终端与硬件 | ✅ 工具齐 / ⚠️ 波特率待上板验证 | 已安装 MobaXterm；检测到 `PL2303GT (COM15)`，需上板实测 `1500000` 波特率是否无乱码 |
| Rockchip 烧录环境 | ✅ 驱动与工具已就绪 | 系统已装 `rockusb.inf` 与 `android_winusb.inf`，本机已有 `RKDevTool v2.96`（刷 RK3588 时核对兼容性，必要时升级野火推荐版本） |
| Ubuntu 22.04 虚拟机 | ✅ 已全部就绪 | Ubuntu 22.04.5 LTS，8 核 / 15 GiB RAM / **384 GB 可用磁盘**；双网卡（桥接 + NAT）；`aarch64-linux-gnu-gcc/g++ 11.4.0`、`gdb-multiarch 12.1`、`cmake 3.22.1`、`ninja`、`pkg-config`、`swig`、`lz4`、`dtc 1.6.1`、`mkimage`、`nfs-kernel-server`（运行中）、`tftpd-hpa` 均已就绪 |

---

## 四、核心自测复习题（云端复习抽查用）

1. 为什么已有笔记或历史问答通过，不能直接等同于“在 RK3588 上已掌握该知识点”？工程验收需要哪几层证据？
2. 硬中断处理函数中为什么既不能调用 `msleep()`，也应尽量避免长时间空转？这两条约束的本质区别是什么？
3. 当工作线程（进程上下文）与硬中断处理函数共享同一个数据队列时，为什么不能用 `mutex`，而需要用 `spin_lock_irqsave()`？这里的“关中断”作用于哪些 CPU？
4. 在 Linux 设备模型中，`sysfs` 目录消失（如 `kobject_del`）与对象内存最终释放（`release` 回调）之间是什么关系？
5. 为什么在 Windows + Ubuntu 22.04 VM + 鲁班猫 5 三方联调中，推荐将 VM 网卡设为桥接模式（或增加桥接网卡），而不是仅靠 VMware NAT？
