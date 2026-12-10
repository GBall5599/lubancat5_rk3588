# 踩坑日记（Troubleshooting Log）

> 嵌入式开发 70% 的成长来自解 Bug。每次遇到报错，按下方模板记录 **现象 → 排查命令 → 根因 → 解决方案**，避免下次再掉同一个坑。

---

## 预置高频坑点速查

### [坑 #001] Debug 串口全乱码或只能收不能发
- **现象**：串口终端输出乱码，或能看到启动日志但键盘敲不进去。
- **根因**：
  1. 波特率设成了 `115200`（RK3588 默认是 **`1500000`**）。
  2. 廉价 CH340G / PL2303 芯片在 1.5Mbps 下时钟误差过大。
  3. 终端开启了硬件流控（RTS/CTS）。
- **解决**：改用 `1500000-8-N-1`、关闭所有流控；更换 **CH343 / CH340C / FT232 / CP2104** 模块；检查 TX/RX 是否交叉接反、是否共地。

### [坑 #002] 修改 `/boot/uEnv/uEnv.txt` 后直接断电重启导致修改丢失
- **现象**：改完设备树插件配置，拔插电源重启后发现文件恢复原样或内容变空。
- **根因**：Linux 页缓存（Page Cache）尚未刷回 eMMC。
- **解决**：修改完配置务必执行 `sync && sudo reboot`，严禁直接拔电重启。

### [坑 #003] M.2 RTL8822 无线网卡 `D3hot` 电源状态报错或频繁断流
- **现象**：`dmesg` 报 `can't change power state from D3hot to D0` 或 `mac power on failed` / 高负载掉线。
- **根因**：RTL8822BE/CE 与部分 ARM PCIe 控制器的 ASPM（Active State Power Management）节能状态兼容性不佳。
- **解决**：
  ```bash
  echo "options rtw88_pci disable_aspm=y" | sudo tee /etc/modprobe.d/rtw88.conf
  sync && sudo reboot
  ```

### [坑 #004] Ubuntu 22.04 虚拟机与鲁班猫 5 无法互通或 NFS 挂载超时
- **现象**：VM 能上网但 `ping` 不通板卡，或 `mount -t nfs` 卡死。
- **根因**：VM 网卡处于 NAT 模式（和板卡不在同网段），或 Ubuntu 防火墙（`ufw`）拦截了 NFS 端口，或未指定 `nfsvers=3`。
- **解决**：将 VMware/VirtualBox 网卡改为 **桥接模式**；检查 `sudo ufw status`；板卡挂载命令加上 `-o nolock,nfsvers=3`。

---

## 我的踩坑记录模板（后续新增请复制）

### [坑 #005] RTL8822BE 出现 `firmware failed to restore hardware setting` 与断连重连（2026-12-09，排查中）
- **环境**：LubanCat-5 V2 / Debian 11 / Linux `5.10.160` / M.2 RTL8822BE `[10ec:b822]` (`rtw_8822be`)
- **现象**：连接手机热点后短暂离开返回或空闲期间，内核日志报：
  ```text
  rtw_8822be 0002:21:00.0: firmware failed to restore hardware setting
  rtw_8822be 0002:21:00.0: sta <AP_MAC> with macid 0 left
  ```
  随后触发多次 `authentication ... timed out` 后重新关联。
- **疑似根因**：与 [坑 #003] 同源，RTL8822BE 在 RK3588 PCIe 上进入 **LPS 深度省电 / PCIe ASPM** 后唤醒恢复固件寄存器失败（此外手机热点远离导致的临时信号中断会触发断连重连，但 `firmware failed to restore hardware setting` 明确指向省电恢复异常）。
- **排查过程**：
  - `lsmod | grep rtw` 确认 `rtw88_8822be` / `rtw88_8822b` / `rtw88_pci` / `rtw88_core` 均为动态加载模块。
  - `grep . /sys/module/rtw88_*/parameters/*` 确认 `rtw88_pci/parameters/disable_aspm` 为 `N`、`rtw88_core/parameters/lps_deep_mode` 已为 `0`（注意：5.10 内核无 `disable_lps_deep` 参数，不要盲写）。
- **解决方案（已配置并重启验证生效）**：
  ```bash
  cat <<'EOF' > /etc/modprobe.d/rtw88.conf
  options rtw88_pci disable_aspm=y
  EOF
  cat <<'EOF' > /etc/NetworkManager/conf.d/wifi-powersave-off.conf
  [connection]
  wifi.powersave = 2
  EOF
  sync && reboot
  ```
  重启后实测验证：`/sys/module/rtw88_pci/parameters/disable_aspm` = `Y`，`iw dev wlan0 get power_save` = `Power save: off`（后续持续观察是否再出现同类报错）。

### [坑 #006] 交叉编译程序上板报 `libc.so.6: version 'GLIBC_2.34' not found`（2026-12-09）
- **环境**：宿主机 Ubuntu 22.04 (`aarch64-linux-gnu-gcc 11.4.0` + `libc6-dev-arm64-cross 2.35`)；目标板 LubanCat-5 V2 Debian 11 (`glibc 2.31`)
- **现象**：在 Ubuntu 22.04 交叉编译 `labs/00-hello-cross` 后通过 NFS 在板端运行，报错：
  ```text
  /mnt/nfs/hello_rk3588: /lib/aarch64-linux-gnu/libc.so.6: version `GLIBC_2.34' not found (required by /mnt/nfs/hello_rk3588)
  ```
- **排查过程**：
  - 板端 `ldd --version` 实测为 `Debian GLIBC 2.31-13+deb11u13`。
  - 宿主机 `readelf -V hello_rk3588` 显示程序动态依赖高版本 `GLIBC_2.34` 符号（Ubuntu 22.04 的 `libc6-dev-arm64-cross` 为 2.35）。
- **根因**：glibc **向下兼容、不向上兼容**——用高版本 glibc（2.35）交叉工具链动态编译的程序，无法直接运行在低版本 glibc（2.31）的目标板系统上。（注意：在 Ubuntu 22.04 上仅换装 `apt` 的 `gcc-9`/`gcc-10` 交叉编译器无效，它们共享同一份 `2.35` 的 `libc6-dev-arm64-cross`。）
- **解决方案**：
  - **临时验证（已实测通过）**：加 `-static` 静态链接（`CFLAGS="-Wall -Wextra -O2 -g -static"`），已在板端通过 `/mnt/nfs/hello_rk3588` 跑通（仅用于无复杂三方库的小程序快速验证）。
  - **工程治本方案（推荐）**：从目标板用 `rsync` 同步一份 Debian 11 Sysroot（`/lib`、`/usr/lib`、`/usr/include`）到 VM，编译/CMake 时指定 `--sysroot=<SYSROOT_DIR>`（或下载内置 glibc ≤ 2.31 的 ARM 官方工具链，如 `gcc-arm-10.2-2020.11`）；或者将板卡镜像升级/自裁剪为高版本 glibc 系统（Debian 12 / Ubuntu 22.04 / Buildroot）。

### [坑 #00X] 问题简述（YYYY-MM-DD）
- **环境**：板卡镜像版本 / 内核版本 / 相关硬件
- **现象**：贴出关键报错日志（`dmesg` / 编译器输出）
- **排查过程**：执行了哪些命令，排除了哪些假设
- **根因**：
- **解决方案**：
