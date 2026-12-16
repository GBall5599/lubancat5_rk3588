# Phase 3：设备树与 Linux 内核驱动核心

> **目标**：掌握现代 Linux（Kernel 5.10 / 6.1）驱动开发范式——全面使用 **设备树 + `devm_*` 资源托管 + 子系统标准框架（GPIO/Input/I2C/SPI/Regmap）**，告别过时的裸寄存器写法。

## 学习模块与实验清单

### 3.1 内核模块与字符设备基础
- [ ] 编写 Out-of-tree 模块 `Makefile`（指向已编译的 RK3588 内核源码树），熟练使用 `insmod`/`rmmod`/`modprobe`/`lsmod`/`dmesg`。
- [ ] 字符设备完整模板：`alloc_chrdev_region`、`cdev_init/add`、`class_create`/`device_create`、`file_operations`、`copy_to_user`/`copy_from_user`、`ioctl`（`_IO/_IOR/_IOW/_IOWR`）。
- [ ] 调试手段：`pr_info`/`dev_err`、`dynamic_debug`、`sysfs` 属性节点、`oops` 报错栈反查代码行（`aarch64-linux-gnu-addr2line`）。

### 3.2 Linux 设备模型与设备树（DTS / DTBO）
- [ ] 理解总线（`bus_type`）- 设备（`device`）- 驱动（`device_driver`）匹配模型与 `platform_driver`。
- [ ] 精读 RK3588 真实设备树：`rk3588.dtsi`、`rk3588-pinctrl.dtsi`、`rk3588-lubancat-5.dts`。
- [ ] 实战编写 **设备树插件（`.dts` → `dtc` 编译为 `.dtbo`）**，通过 `/boot/uEnv/uEnv.txt` 动态挂载自定义节点。

### 3.3 8 核 SMP 并发、定时器、中断与 I/O 模型
- [ ] 并发与同步：原子操作（`atomic_t`）、自旋锁（`spin_lock_irqsave`）、互斥锁（`mutex`）、完成量（`completion`）、RCU 的适用边界与死锁排查。
- [ ] 中断子系统：`devm_request_threaded_irq`（线程化中断）、Workqueue 工作队列、内核定时器与 `hrtimer`。
- [ ] I/O 模型：等待队列（`wait_queue_head_t`）实现阻塞/非阻塞读；驱动实现 `.poll` 对接用户态 `epoll`；异步通知 `fasync`。

### 3.4 核心外设子系统实战
- [ ] **Pinctrl & GPIO 子系统**：使用 `devm_gpiod_get` / `gpiod_set_value` 控制 40Pin LED 与按键。
- [ ] **Input 子系统**：将物理按键注册为标准 `input_dev` 并上报键值，用 `evtest` 验证。
- [ ] **I2C / SPI 子系统 + Regmap API**：理解主机控制器驱动与外设驱动分离，用 `devm_regmap_init_i2c` 驱动真实模块（如 OLED / MPU6050 / EEPROM / 温湿度传感器）。
- [ ] **PWM / ADC（IIO）/ RTC / Watchdog**：阅读 RK3588 对应内核驱动源码。

## 阶段实战项目 3：从零手写完整外设驱动栈
- 选一块真实 I2C/SPI 传感器或屏幕，独立完成：
  1. 编写并加载 `.dtbo` 设备树插件；
  2. 编写 `platform`/`i2c`/`spi` + `regmap` + 中断 + `sysfs`/字符设备/IIO 驱动；
  3. 编写用户态测试 App 验证读写、阻塞/poll 与并发安全性。
- **代码目录**：后续放在 `04_实验代码/03_Linux驱动实验/`。
