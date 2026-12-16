# 鲁班猫 5（RK3588）高频速查表

## 1. 硬件与串口参数
- **供电**：`DC 12V @ 2A`
- **Debug 串口**：`1500000 - 8 - N - 1`（无流控；不要接 VCC）
- **默认登录**：`cat / temppwd` 或 `root / root`
- **烧录模式**：
  - 按住 `REC` + 按 `RST`（或插电）→ **Loader 模式**
  - 按住 `MR` + 插电 → **MaskRom 模式**（万能救砖）

---

## 2. 常用系统与硬件诊断命令
```bash
# 查看内核、架构与设备树型号
uname -a
cat /proc/device-tree/model; echo

# 查看 CPU 温度与频率
cat /sys/class/thermal/thermal_zone*/type
cat /sys/class/thermal/thermal_zone*/temp
cat /sys/devices/system/cpu/cpu*/cpufreq/scaling_cur_freq

# 查看内存、存储与分区
free -h && lsblk -f && df -h

# 排查 PCIe / M.2 RTL8822 / USB 设备
lspci -nn
lspci -nn -vvv -d 10ec:
lsusb
rfkill list
dmesg -T | grep -iE "pcie|rtw|rtl|8822|btusb|firmware"
```

---

## 3. 设备树与设备树插件（DTS / DTBO）
```bash
# 修改野火配置文件（生效前务必执行 sync 再 reboot！）
sudo vim /boot/uEnv/uEnv.txt
sync && sudo reboot

# 反编译 .dtb 查看当前生效设备树
dtc -I dtb -O dts -o current.dts /boot/dtb/rk3588-lubancat-5.dtb

# 查看运行中内核解析后的设备树节点
ls /proc/device-tree/
hexdump -C /proc/device-tree/model

# 手动编译一个设备树插件 (.dts -> .dtbo)
dtc -@ -I dts -O dtb -o my_overlay.dtbo my_overlay.dts
```

---

## 4. U-Boot 常用命令（串口打断进入）
```text
help                     # 查看支持的所有命令
printenv                 # 打印环境变量
setenv bootdelay 5       # 修改变量
saveenv                  # 保存环境变量到存储
mmc list                 # 列出 MMC/eMMC/SD 设备
mmc part                 # 查看分区表
ext4ls mmc 0:2 /         # 列出第 0 个 mmc 设备第 2 分区根目录
fdt addr ${fdt_addr_r}   # 指定内存中的 DTB 地址
fdt print /              # 打印设备树根节点
reset                    # 重启板卡
```

---

## 5. 交叉编译与远程调试（Ubuntu 22.04 VM）
```bash
# 常用环境变量
export ARCH=arm64
export CROSS_COMPILE=aarch64-linux-gnu-

# 检查编译产物是否为 ARM64
file ./app_bin
aarch64-linux-gnu-readelf -h ./app_bin | head -n 15

# gdbserver 远程调试
# [板卡端]
gdbserver :2345 ./app_bin
# [Ubuntu 22.04 VM 端]
gdb-multiarch ./app_bin -ex "target remote <BOARD_IP>:2345"

# 内核 Oops 栈地址反查源码行号
aarch64-linux-gnu-addr2line -e vmlinux -f -i <address>
```

---

## 6. 内核模块与驱动调试
```bash
lsmod                           # 查看已加载模块
modinfo rtw88_8822be            # 查看模块信息、依赖与参数
sudo insmod my_drv.ko           # 插入模块
sudo rmmod my_drv               # 卸载模块
dmesg -wH                       # 实时跟踪内核打印（带人类可读时间）
cat /proc/interrupts            # 查看中断计数
cat /proc/devices               # 查看主设备号分配
ls -l /sys/class/ /sys/bus/platform/devices/
```
