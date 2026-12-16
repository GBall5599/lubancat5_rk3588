# Phase 2：Bootloader、RK3588 启动全链路与系统构建

> **目标**：彻底搞懂 RK3588 从上电复位到登录 Shell 的每一个二进制文件从哪来、放在 eMMC 哪个偏移、谁加载谁，并能独立修改、编译和烧录 U-Boot、Kernel、DTB 与 RootFS。

## 1. RK3588 完整启动链路全景

```text
[上电复位]
   │
   ▼
1. 片内 BootROM (固化在芯片内，按住 MR 键停留在 MaskRom 等待 USB 烧录)
   │  加载 idbloader (eMMC 0x40 扇区偏移)
   ▼
2. TPL (rk3588_ddr_lp4_*.bin) ──► 初始化 4GB LPDDR4X 内存
   │
   ▼
3. SPL (rk3588_spl_*.bin / MiniLoader) ──► 初始化存储与基础外设，加载 FIT 镜像 (uboot.img)
   │
   ▼
4. ATF (ARM Trusted Firmware BL31, EL3) + OP-TEE (BL32, 可选) ──► 安全世界与 PSCI 电源管理
   │
   ▼
5. U-Boot (BL33, EL2) ──► 串口命令行、显示开机 Logo、解析 extlinux.conf / uEnv.txt
   │  加载 Kernel (Image) + 主设备树 (.dtb) + 设备树插件 (.dtbo) + initrd
   ▼
6. Linux Kernel (EL1) ──► 解析 DTB、初始化驱动子系统、挂载根文件系统
   │
   ▼
7. RootFS (/sbin/init → systemd) ──► 启动系统服务、网络、登录终端
```

## 2. 核心实操清单

### 2.1 U-Boot 命令行与引导机制
- [ ] 上电串口打断进入 U-Boot Shell，实操：`printenv`、`mmc list/part`、`ext4ls`、`fdt addr/print`、`md`/`mw`、`boot`。
- [ ] 分析野火 `/boot/uEnv/uEnv.txt` 如何动态指定 `.dtb` 和加载多个 `dtoverlay`。
- [ ] 了解 RK3588 的 `parameter.txt` 分区布局（`uboot`、`misc`、`boot`、`recovery`、`rootfs`）。

### 2.2 独立编译 U-Boot 与 Linux Kernel（在 Ubuntu 22.04 VM）
- [ ] 对比野火 `LubanCat_Gen_SDK`（简洁易上手）与 `LubanCat_Chip_SDK`（Rockchip 原厂完整 SDK）。
- [ ] 阅读 `u-boot` 源码中的 `configs/`、`board/rockchip/evb_rk3588/`，修改开机倒计时/自定义一条 U-Boot 命令/替换开机 Logo，独立编译 `uboot.img` 并单分区烧录验证。
- [ ] 熟悉内核 `make ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu- menuconfig`，独立编译 `Image`、`modules` 和 `rk3588-lubancat-5*.dtb` 并部署到板卡 `/boot`。

### 2.3 根文件系统（RootFS）构建与整包部署
- [ ] 使用 `debootstrap` + `qemu-aarch64-static` + `chroot` 构建最小 Debian 根文件系统。
- [ ] 体验 **Buildroot** 构建一个极简工业级 RootFS（几十 MB、秒级开机），对比 Debian 与 Buildroot 的设计哲学。
- [ ] 掌握整包镜像 `update.img` 的解包、修改与重新打包。

## 阶段实战项目 2：打造专属定制镜像
- 定制开机 Logo + 新增个人 U-Boot Shell 命令 + 自己编译的 Kernel/DTB + 预装调试工具链的定制 RootFS，完整烧录点亮。
