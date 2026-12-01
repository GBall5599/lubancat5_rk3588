# Phase 4：高级驱动子系统与 M.2 RTL8822（BE / CE）深度实战

> **目标**：从低速字符/I2C 驱动跃升至高速总线（PCIe / USB）与复杂网络协议栈，亲手吃透你板上的 **M.2 (Key A+E) RTL8822 无线网卡（Wi-Fi + 蓝牙）**。

## 1. 高级子系统原理
- [ ] **DMA 与 IOMMU**：一致性 DMA（`dma_alloc_coherent`）vs 流式 DMA（`dma_map_single`），理解 RK3588 IOMMU 页表映射。
- [ ] **PCIe 子系统**：Root Complex（RK3588）vs Endpoint（RTL8822 Wi-Fi）、配置空间（Vendor/Device ID）、BAR 空间、MSI/MSI-X 中断；熟练使用 `lspci -vvv`、`setpci`。
- [ ] **USB 子系统**：枚举、设备/配置/接口/端点描述符、URB 提交模型、USB 蓝牙驱动 `btusb` + `btrtl`。
- [ ] **网络设备与无线框架**：`struct net_device`、`struct sk_buff`、NAPI 轮询、`cfg80211` / `mac80211` 分层。

## 2. 核心实战：彻底玩透 M.2 RTL8822（Wi-Fi + Bluetooth）

### Step 1：硬件、原理图与设备树核查
- 核对鲁班猫 5 原理图中的 M.2 E-Key 接口信号：
  - **PCIe 通道**：RK3588 `pcie2x1l*` 控制器节点（`status = "okay"`）
  - **供电与控制脚**：`vcc3v3_pcie`、`reset-gpios`（`PERST#`）、`M2_E_KEY_nWDISABLE`（注意 V1 与 V2 引脚差异！）
  - **USB 蓝牙通道**：M.2 E-Key 槽内引出的 USB2.0 D+/D- 引脚
- 命令行核实枚举：
  ```bash
  lspci -nn -vvv -d 10ec:        # 10ec:b822 (8822BE) 或 10ec:c822 (8822CE)
  lsusb | grep -i realtek        # 确认蓝牙 USB 控制器已枚举
  ```

### Step 2：内核驱动路线对比与源码编译
| 路线 | 对应驱动 | 关键配置项 | 适用场景 |
| :--- | :--- | :--- | :--- |
| **路线 A：主线开源 `rtw88`** | `drivers/net/wireless/realtek/rtw88/` | `CONFIG_RTW88=m`<br>`CONFIG_RTW88_PCI=m`<br>`CONFIG_RTW88_8822BE=m` / `8822CE=m` | Kernel 6.1 强烈推荐；代码规范，适合学 `mac80211` 架构 |
| **路线 B：RK SDK 厂商驱动 / `lwfinger/rtw88`** | `drivers/net/wireless/rockchip_wlan/rtl8822*` 或 Out-of-tree `lwfinger/rtw88` | 对应 `Kconfig` 或外部模块编译 | Kernel 5.10 常用；适合体验真实厂商驱动移植与内核 API 适配 |
| **蓝牙驱动** | `drivers/bluetooth/btusb.c` + `btrtl.c` | `CONFIG_BT_HCIBTUSB=m`<br>`CONFIG_BT_RTL=m` | Wi-Fi 与蓝牙共享 M.2 槽，蓝牙走 USB 通道 |

### Step 3：固件部署与经典坑点排查
- **Wi-Fi 固件路径**：`/lib/firmware/rtw88/rtw8822b_fw.bin`（或 `rtw8822c_fw.bin`）
- **蓝牙固件路径**：`/lib/firmware/rtl_bt/rtl8822b_fw.bin` & `rtl8822b_config.bin`（或 `rtl8822cs_*` / `rtl8822cu_*`）
- **经典 PCIe ASPM 坑**：若 `dmesg` 出现 `can't change power state from D3hot to D0` 或断流卡死：
  ```bash
  echo "options rtw88_pci disable_aspm=y" | sudo tee /etc/modprobe.d/rtw88.conf
  ```

### Step 4：功能与性能验收
- [ ] `nmcli` 连接 2.4G / 5G 路由器并测稳定性
- [ ] `hostapd` + `dnsmasq` / `nmcli` 开启 5G Wi-Fi AP 热点并配置 NAT 转发
- [ ] `iperf3` 实测 TCP/UDP 上下行吞吐率并分析瓶颈
- [ ] `bluetoothctl` 扫描、配对、连接蓝牙外设（耳机/串口透传）
