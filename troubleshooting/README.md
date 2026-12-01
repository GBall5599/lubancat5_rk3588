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

### [坑 #00X] 问题简述（YYYY-MM-DD）
- **环境**：板卡镜像版本 / 内核版本 / 相关硬件
- **现象**：贴出关键报错日志（`dmesg` / 编译器输出）
- **排查过程**：执行了哪些命令，排除了哪些假设
- **根因**：
- **解决方案**：
