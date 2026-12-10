# Phase 0 真机点亮、硬件体检与双网口联调实录

> **实测日期**：2026-12-09  
> **目标板卡**：野火鲁班猫 5（LubanCat-5 V2，RK3588 4GB RAM + 32GB eMMC）+ M.2 (Key A+E) RTL8822BE 无线网卡

---

## 1. 串口点亮与启动链摘要

- **USB 转 TTL 适配器**：`CH343`（`1500000 - 8 - N - 1`，无流控，不接 VCC），启动日志全程无乱码。
- **启动链版本（实测日志提取）**：
  - **TPL (DDR)**：`DDR 3488111f83 ... fwver: v1.17`，LPDDR4X `1848MHz`，4 通道 × `1024MB` = **4GB RAM**
  - **SPL**：`U-Boot SPL 2017.09 ... fwver: v1.13`，检测 `MMC2`（TF 卡）无卡后从 `MMC1`（eMMC）引导 FIT 镜像
  - **ATF / TEE**：`BL31 v1.46` + `OP-TEE (bl32 v1.16)`
  - **U-Boot**：`U-Boot 2017.09-231011`，从 `mmc 0:2` 读取 `/boot.scr` 与 `/uEnv/uEnv.txt`，加载 `rk-kernel.dtb` 及 3 个显示 `.dtbo` overlay
  - **Kernel / OS**：`Linux 5.10.160 #16 SMP aarch64` / `Debian GNU/Linux 11 (bullseye)`
  - **DTB 机型**：`/proc/device-tree/model` = **`Embedfire LubanCat-5 V2`**

---

## 2. 硬件与存储体检结果

| 项目 | 实测结果 | 备注 |
| :--- | :--- | :--- |
| 内存 (`free -h`) | `3.8Gi` 总量（可用 `3.3Gi`），Swap `0B` | Kernel 预留 `256MiB` CMA |
| eMMC (`lsblk -f` / `df -h`) | `mmcblk0` `29.3 GiB`：`p2` `/boot` (`ext2`, `124M`, 用 44%)；`p3` `/` (`ext4`, `29G`, 余 `24G`) | `p1` 为启动相关分区 |
| 有线网卡 | 双千兆 GMAC (`fe1c0000` `eth0` / `fe1b0000` `eth1`)，PHY 均为 `RTL8211F` | `eth0` 直连主机 USB 千兆网口 (`1Gbps/Full`) |
| **M.2 Wi-Fi（PCIe）** | `0002:21:00.0` **`Realtek RTL8822BE [10ec:b822]`**（挂载在 `fe170000.pcie`，Root Port `1d87:3588`） | 驱动 `rtw_8822be` 自动绑定，固件 `27.2.0` / `H2C v13`，接口 `wlan0` (`phy0`)，2.4G/5G 扫描与联网正常 |
| **M.2 蓝牙（USB）** | `Bus 002 Device 003` **`ID 0bda:b00b`**（挂在板载 `1a86:8091` USB HUB 下） | `btusb` 已加载 `rtl_bt/rtl8822b_fw.bin` + `rtl8822b_config.bin`，`hci0` `UP RUNNING`（BT 4.2，fw `0xab6b705c`） |
| 射频状态 (`rfkill list`) | `hci0` / `phy0` 均 `Soft blocked: no`、`Hard blocked: no` | 未被软硬开关禁用 |

> **Phase 4 方向已锁定**：实测 PCI ID 为 **`[10ec:b822]`（RTL8822BE）**，蓝牙 USB ID 为 **`[0bda:b00b]`**。当前镜像已自带 `rtw_8822be` + `btusb` 开箱可用，Phase 4 将从源码剖析 PCIe 枚举、`rtw88` 驱动框架与固件加载，并做重编、热点和吞吐测试。

---

## 3. 双网口隔离配置（直连调试 + Wi-Fi 上网）

采用双网卡职责分离方案，避免有线直连抢占默认路由导致无法访问外网：

- **`wlan0`（Wi-Fi）**：DHCP 获取地址并承载**默认路由（`default via ... dev wlan0`）**，负责外网下载与 `apt` 安装。
- **`eth0`（千兆有线）**：直连主机有线口，配置静态 IP **`172.16.21.50/24`**（与主机侧 `172.16.21.10/24` 同网段），且显式禁用默认路由，专门走 SSH / SCP / NFS / GDB 远程调试。

### 核心配置命令（`NetworkManager` / `nmcli`）

```bash
# 1. 查看网卡托管状态与扫描附近 Wi-Fi（nmcli con show 只列已保存连接，不会列出未连过的热点）
nmcli device status
nmcli device wifi rescan 2>/dev/null; nmcli device wifi list

# 2. 连接 Wi-Fi 热点（自动保存连接配置）
nmcli device wifi connect "<SSID>" password "<PASSWORD>"

# 3. 为 eth0 创建持久化静态 IP 配置（关键：ipv4.never-default yes 不生成默认路由）
nmcli con add type ethernet con-name eth0-static ifname eth0 \
    ipv4.method manual ipv4.addresses 172.16.21.50/24 \
    ipv4.never-default yes autoconnect yes

# 4. 清掉先前手动 ip addr add 挂载的临时地址，再由 NetworkManager 接管激活
ip addr flush dev eth0
nmcli con up eth0-static

# 5. 核对持久化配置与路由表
nmcli -f connection.autoconnect,ipv4.method,ipv4.addresses,ipv4.never-default con show eth0-static
ip route
```

### 验证现象（实测路由表特征）

- `eth0-static` 持久化与重启实测均通过：`connection.autoconnect: 是`、`ipv4.method: manual`、`ipv4.addresses: 172.16.21.50/24`、`ipv4.never-default: 是`；`sync && reboot` 重启后 `eth0` 自动拉起 `172.16.21.50/24`、`wlan0` 自动回连。
- `default via <Wi-Fi网关> dev wlan0 proto dhcp metric 600` → **默认路由（`0.0.0.0/0`）** 是路由表按**最长前缀匹配**未命中任何具体网段时的兜底出口，日常承担全部外网及跨网段流量（`ping mirrors.ustc.edu.cn` 0% 丢包）。
- `172.16.21.0/24 dev eth0 proto kernel scope link src 172.16.21.50 metric 100` → 仅 `172.16.21.0/24` 直连网段走 `eth0`（`ping 172.16.21.10` ~2ms，0% 丢包）。
- 实测期间捕获到 `rtw_8822be 0002:21:00.0: firmware failed to restore hardware setting`（PCIe ASPM / Wi-Fi 省电恢复异常），已通过 `/etc/modprobe.d/rtw88.conf`（`options rtw88_pci disable_aspm=y`）与 `/etc/NetworkManager/conf.d/wifi-powersave-off.conf`（`wifi.powersave = 2`）关闭，重启验证 `disable_aspm=Y`、`Power save: off`，后续 SSH 复检无同类报错（详见 [troubleshooting/README.md](../../troubleshooting/README.md) `[坑 #005]`）。
- 主机通过 `eth0`（`cat@172.16.21.50`）免密 SSH 已打通（不使用 root SSH 登录）。
- 三方网络互通实测通过（2026-12-09）：
  - `ubuntu2204_rk` `ens37`（VMware NAT，`192.168.146.131`）承载 `default` 路由负责宿主机 SSH 与外网；
  - `ubuntu2204_rk` `ens33`（VMware 桥接至主机 USB 千兆网口，`172.16.21.35/24`，`never-default=yes`）与 Windows（`172.16.21.10`）、LubanCat-5（`172.16.21.50`）三方 0% 丢包互通；
  - VM 侧 `/srv/nfs/rk3588` 已对 `172.16.21.0/24` 导出（`ufw` 关闭，TCP 2049/111 监听正常）。
  - 板端安装 `nfs-common` 客户端工具并成功挂载：`172.16.21.35:/srv/nfs/rk3588 → /mnt/nfs`（NFSv3, TCP, rw, `380G` 可用）。

---

## 4. Phase 0 验收实验：`labs/00-hello-cross` 交叉编译与上板运行

1. **首次动态链接踩坑（[坑 #006]）**：Ubuntu 22.04 `apt` 交叉工具链（`libc6-dev-arm64-cross 2.35`）动态编出的程序要求 `GLIBC_2.34`，而板端 Debian 11 实测为 `Debian GLIBC 2.31`，直接运行报 `version 'GLIBC_2.34' not found`。
2. **静态链接快验通过**：
   ```bash
   # ubuntu2204_rk
   make clean
   make CROSS_COMPILE=aarch64-linux-gnu- CFLAGS="-Wall -Wextra -O2 -g -static"
   cp hello_rk3588 /srv/nfs/rk3588/
   ```
3. **板端 `/mnt/nfs/hello_rk3588` 实测输出**：
   ```text
   Kernel            : Linux 5.10.160
   Architecture      : aarch64
   Hostname          : lubancat
   Online CPUs       : 8
   RAM               : 3901 MiB (free: 2606 MiB)
   DT Model          : Embedfire LubanCat-5 V2
   DT Compatible     : embedfire,rk3588-lubancat-5-v2, rockchip,rk3588
   ```
4. **后续动态库治本方向**：下次课通过 `rsync` 拉取目标板 Sysroot（或配合 Phase 2 换刷/自裁剪更高版本根文件系统），在 `toolchain-aarch64.cmake` 中配置 `CMAKE_SYSROOT`，彻底解决动态库交叉编译与链接问题。

---

## 5. 核心自测复习题（云端复习抽查用）

1. **为什么 `nmcli con show` 里看不到周围的 Wi-Fi，而必须用 `nmcli device wifi list`？** `nmcli device` 和 `nmcli connection` 分别管理什么对象？
2. **双网卡场景下，如果给直连主机的 `eth0` 配了静态 IP 和网关（或不加 `ipv4.never-default yes`），通常会导致什么网络故障？** 结合 `ip route` 中有线（`metric 100`）和无线（`metric 600`）的优先级解释。
3. **为什么已经用 `ip addr add 172.16.21.50/24 dev eth0` 临时配通了，后面还要先 `ip addr flush dev eth0` 再 `nmcli con up eth0-static`？** 两者在持久化和托管状态上有什么区别？
4. **M.2 Key A+E 的 RTL8822BE 为什么在系统里同时出现在 `lspci -nn`（`[10ec:b822]`）和 `lsusb`（`[0bda:b00b]`）两个总线里？** 这对 Phase 4 驱动排查有什么指导意义？
5. **为什么 Ubuntu 22.04 上用 `aarch64-linux-gnu-gcc` 动态编译的程序在 Debian 11 板子上报 `GLIBC_2.34 not found`，且在 Ubuntu 22.04 上改用 `apt` 装 `gcc-9`/`gcc-10` 交叉编译器依然无法解决？** 工程上有哪些治本方案？
