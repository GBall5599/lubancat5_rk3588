# Phase 0：鲁班猫 5（4+32GB）开箱点亮、M.2 RTL8822 核查与联调环境搭建

> **本阶段目标**：用 3~5 天时间建立一套 **Windows（串口/烧录）+ Ubuntu 22.04 虚拟机（交叉编译/NFS）+ 鲁班猫 5** 的丝滑工程联调环境，确认 M.2 8822 网卡硬件状态，并掌握救砖方法。

---

## 1. 上电前必做的硬件核查

### 1.1 核对板卡丝印版本（关系到设备树选择）
查看主板 PCB 丝印，记录下你的具体版本号：

| 常见板卡型号 | PCB 丝印 | 对应主设备树（`.dtb`） | 对应配置文件（`/boot/uEnv/`） |
| :--- | :--- | :--- | :--- |
| **LubanCat-5** | `EBF410149` / `EBF410149V1R0` | `rk3588-lubancat-5.dtb` | `uEnvLubanCat5.txt` |
| **LubanCat-5-V2** | `EBF410149V2R0` | `rk3588-lubancat-5-v2.dtb` | `uEnvLubanCat5-V2.txt` |
| **LubanCat-5IO** | `EBF410153V1R0` | `rk3588-lubancat-5io.dtb` | `uEnvLubanCat5IO.txt` |

### 1.2 供电与按键认识
- **供电**：必须使用 **DC 12V @ 2A** 电源适配器。
- **关键按键**：
  - `ON/OFF`：开关机
  - `RST`：硬件复位
  - `REC`（Recovery）：上电/复位时按住，进入 **Loader 烧录模式**
  - `MR`（MaskRom）：上电/复位时按住，强制从片内 BootROM 启动进入 **MaskRom 模式**（**只要硬件没烧毁，按住 MR 永远能救砖**）

### 1.3 Debug 串口接线（1500000 波特率坑点）
- RK3588 默认串口参数：**`1500000 - 8 - N - 1`**，流控全部关闭（None）。
- **接线原则**：`TX ↔ RX` 交叉接，`GND ↔ GND` 共地，**绝对不要接 VCC（5V/3.3V）**，避免倒灌电源！
- **USB 转 TTL 芯片选择**：
  - 推荐：**CH343 / CH340C / FT232RL / CP2104**（稳定跑 1.5Mbps）
  - 避坑：老旧或山寨 CH340G / PL2303 在 1.5M 下极易乱码或无法输入字符。
- **Windows 终端工具推荐**：MobaXterm 或 WindTerm（支持自定义波特率 `1500000`）。

### 1.4 M.2（Key A+E）RTL8822 无线网卡安装核查
> **安全红线：PCIe / M.2 接口严禁带电插拔！**

1. **辨认插槽**：
   - 你手上的 M.2 8822 网卡金手指有 **两个缺口（Key A+E，2230 规格）**。
   - 找到板卡上标有 **M.2 E-Key** 的窄口卡槽（注意区分：单缺口长条位是给 2280 NVMe 固态的 **M.2 M-Key**，更宽的单缺口是 **Mini-PCIe**，千万别强插错槽）。
2. **安装步骤**：
   - 彻底断电（拔掉 12V 电源与 Type-C 线）。
   - 将网卡以约 30° 角斜插入 M.2 E-Key 插槽，轻轻下压平贴铜柱，拧上固定螺丝。
   - 扣上 **IPEX4（MHF4）** 无线天线（建议同时接主副双天线，否则 Wi-Fi/蓝牙信号会极弱甚至搜不到热点）。

---

## 2. 首次启动、登录与固件烧录演练

### 2.1 首次启动与默认账号
接好串口和网线（连路由器）后插上 12V 电源，观察串口输出，看到登录提示后登录：
- 常见野火默认账户：
  - 普通用户：`cat` / 密码：`temppwd`
  - 超级用户：`root` / 密码：`root`（或登录后 `sudo -i`）
- 首次拿到板子建议立刻在 Windows 下演练一次 **RKDevTool 烧录**（从野火百度网盘下载对应 `LubanCat-5` 的最新 Debian 或 Ubuntu 镜像，建议优先选 **Debian 11/12 或 Ubuntu 22.04，Kernel 5.10 或 6.1**）：
  1. Windows 安装 `DriverAssitant_v5.x` 驱动。
  2. 用支持数据传输的 **Type-C 线** 连接电脑与板卡 **USB3.0 Type-C（OTG 烧录口）**。
  3. 按住 `REC` 键再按一下 `RST`（或直接插电），RKDevTool 显示 **“发现一个 LOADER 设备”** 即可烧录。
  4. 若系统已损坏无法进 Loader，则按住 `MR` 键上电进入 **MASKROM 设备**，直接整包重刷即可救活。

### 2.2 首次上电体检脚本（含 M.2 RTL8822 识别）
串口或 SSH 登录后，依次执行以下命令并把结果记录到本仓库（方便我们后续定制 Phase 4 计划）：

```bash
# 1. 查看系统、内核版本与设备树型号
uname -a
cat /proc/device-tree/model; echo
cat /etc/os-release | head -n 4

# 2. 查看内存与 eMMC 分区占用（确认 4+32GB）
free -h
lsblk -f
df -h

# 3. 关键：检测 M.2 RTL8822 网卡 PCIe (Wi-Fi) 与 USB (蓝牙) 枚举情况
lspci -nn
lsusb

# 4. 查看无线驱动与固件加载日志
dmesg | grep -iE "pcie|rtw|rtl|8822|bluetooth|btusb|firmware" | tail -n 50

# 5. 查看网络接口与射频开关状态
ip a
rfkill list
hciconfig -a 2>/dev/null || bluetoothctl list
```

**如何解读 `lspci -nn` 结果？**
- 看到 `[10ec:b822]` → 芯片是 **RTL8822BE**（Phase 4 重点走 `rtw88_8822be` / RK 驱动移植实战）。
- 看到 `[10ec:c822]` → 芯片是 **RTL8822CE**（野火官方镜像通常已预适配，若能直接看到 `wlan0` 则开箱即用；Phase 4 我们从源码深度剖析并重编）。
- 如果 `lspci -nn` 里完全没有 Realtek 设备 → 立刻排查：网卡是否插紧到 M.2 E-Key、当前 `.dtb` 是否匹配你的板卡版本（V1 vs V2）、`dmesg | grep -i pcie` 是否报链路训练失败。

---

## 3. Windows + Ubuntu 22.04 VM + 鲁班猫 5 三方联调环境

### 3.1 网络拓扑建议（最省心方案）
- 将 **Ubuntu 22.04 虚拟机网卡设为「桥接模式（Bridged）」**（并勾选复制物理网络连接状态），鲁班猫 5 网线接同一台路由器。
- 这样 **Windows、Ubuntu 22.04 VM、鲁班猫 5 三者在同一个局域网网段**（例如 `192.168.1.x`），三方可以互相 `ping`、SSH、SCP、NFS、GDB 远程调试，无任何 NAT 转发烦恼！

### 3.2 Ubuntu 22.04 虚拟机基础工具链安装
在你的 Ubuntu 22.04 虚拟机中执行：

```bash
sudo apt update
sudo apt install -y \
    build-essential git vim curl wget tmux \
    gcc-aarch64-linux-gnu g++-aarch64-linux-gnu gdb-multiarch \
    cmake ninja-build pkg-config device-tree-compiler \
    u-boot-tools bison flex libssl-dev bc libncurses-dev \
    nfs-kernel-server openssh-client

# 验证 ARM64 交叉编译器
aarch64-linux-gnu-gcc --version
```

> **关于 4+32GB 板卡与 VM 硬盘的黄金法则**：
> - 后续 Phase 2/3 拉取 RK3588 Linux SDK（U-Boot + Kernel + RootFS）编译时，**请给 Ubuntu 22.04 虚拟机预留至少 120GB 磁盘和 8GB~16GB 内存**。
> - 鲁班猫 5 的 32GB eMMC 用来跑系统和放编译好的程序/驱动模块（`.ko` / `.dtbo`）绰绰有余；如想保护 eMMC 或加速测试，优先使用下面的 **NFS 挂载**！

### 3.3 配置 Ubuntu 22.04 NFS 服务（主机编译，板子秒运行）
在 Ubuntu 22.04 VM 上：

```bash
mkdir -p ~/rk3588_nfs
echo "$HOME/rk3588_nfs *(rw,sync,no_subtree_check,no_root_squash)" | sudo tee -a /etc/exports
sudo exportfs -rav
sudo systemctl enable --now nfs-kernel-server
```

在鲁班猫 5 上挂载测试（将 `<UBUNTU_VM_IP>` 替换为虚拟机 IP）：

```bash
sudo apt update && sudo apt install -y nfs-common
sudo mkdir -p /mnt/nfs
sudo mount -t nfs -o nolock,nfsvers=3 <UBUNTU_VM_IP>:/home/<你的VM用户名>/rk3588_nfs /mnt/nfs
ls /mnt/nfs
```

### 3.4 4GB 内存实用优化（可选：开启 zRAM）
如果在板卡上偶尔运行桌面环境或较大编译任务，可以检查或启用 `zram-tools`：

```bash
free -h
swapon --show
# 若无 swap，可安装轻量内存压缩交换区：
# sudo apt install -y zram-tools
```

---

## 4. Phase 0 验收实验：交叉编译并读取板卡设备树

进入本仓库的第一个实验目录 [`labs/00-hello-cross/`](../../labs/00-hello-cross/)：

```bash
cd labs/00-hello-cross

# 1. 在 Ubuntu 22.04 VM 上交叉编译 ARM64 可执行文件
make CROSS_COMPILE=aarch64-linux-gnu-

# 2. 确认产物架构为 ARM aarch64
file hello_rk3588

# 3. 拷贝到 NFS 共享目录或直接 scp 到板卡
scp hello_rk3588 cat@<BOARD_IP>:~/
# 或 cp hello_rk3588 ~/rk3588_nfs/
```

在鲁班猫 5 上运行 `./hello_rk3588`，若能正确打印出 `aarch64` 架构、8 核 CPU、4GB 内存以及从 `/proc/device-tree/model` 读出的 **LubanCat-5** 型号，**Phase 0 正式通关！**
