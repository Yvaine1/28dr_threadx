

# VERSION

[1.12] - 2025-05-30

[1.11] - 2025-04-30

[1.10] - 2025-03-17

[1.09] - 2025-02-24

[1.08] - 2025-01-17

[1.07] - 2024-12-26

[1.06] - 2024-11-15

[1.05] - 2024-10-29

[1.04] - 2024-10-18

[1.03] - 2024-09-29

[1.02] - 2024-09-25

[1.01] - 2024-09-14

[1.00] - 2024-09-06



---



# Change Log



## [1.12] - 2025-05-30

### Fixed

- 修复FSBL_CA53工程中由于TCM地址映射错误导致无法将RPU程序加载到TCM中执行的问题。
- 修复sd驱动中由于类型错误导致emmc器件大小计算错误的问题。
- 修复编译错误： --删除mailbox IPI中error handle中断，IPI不会发生error。

### Changed

- 优化freertos bsp

### Added

- 增加RFDC工程
- 进入EL2前设置non-secure位，A53中EL2不支持secure模式，会发生异常。



## [1.11] - 2025-04-30

### Fixed

- 修改qspi phy的wr_clk_delay配置，修复在SS corner下时序不满足的问题。
- 修复FreeRTOS_CR5中断嵌套错误（嵌套时LR丢失）。
- 修复FSBL_CR5编译报错

### Changed

- 在工程选项中增加PS_PREINITED宏，优化psu_init.mac的使用

### Added

- 增加libmetal代码
- 增加rtos_benchmark代码
- 增加爱OpenAMP代码
- 增加PUFgen工程
- FSBL增加DDR自刷新相关代码



## [1.10] - 2025-03-17

### Fixed

- 修复pmufw中ddr相关已知问题
- 修复gtr驱动中已知问题

### Changed

- 将freertos中gic结构体改为外部的IntcInstance，防止用户在不知情的情况下重复初始化gic。
- 消除fmsh_sdmmc_example.c编译时的warning
- 删除无效的lwip库

### Added

- 增加gpio，can，usb，ttc外设测试
- 增加Lwip工程



## [1.09] - 2025-02-24

### Fixed

### Changed

- PMUFW消除warning；增加LPD_DMA；修改ddr相关电源管理代码
- FSBL统一长度参数为byte为单位
- FSBL判断芯片idcode为28dr或2eg以及通过reg init写入的一个寄存器有效时，向pmufw发送ipi令其写入cci所需的寄存器，然后pmufw POR A核；
  pmufw增加一个mod，接收ipi，写入cci所需寄存器，然后por 复位A核；

### Added

- 增加GtrEyescan和DdrEyescan工程
- 增加AXI DMA外设测试



## [1.08] - 2025-01-17

### Fixed

- FSBL修复程序放tcm且lovec时，由于rpu复位提前释放，导致切换lovec失败无法启动的问题
- FSBL修复清位流关闭lvlshifter操作不能使用再发服务请求的方式
- FSBL修复usb启动bug修复

### Changed

- PMUfw下完位流打开lvlshifter
- FSBL修改初始化GIC前 判断位流则打开lvl否则关掉
- FSBL屏蔽FIQ和IRQ中断
- FSBL部分加载前不关lvlshifter

### Added

- FreeRTOS支持Letter Shell控制台



## [1.07] - 2024-12-26

### Fixed

- 修复devc中dummy字段未下载成功的问题

### Changed

- 更新PCAP驱动
- 消除代码warning
- nand驱动中reset控制器之后将原先等待1000us改为轮询STATUS寄存器的INIT_COMP位，超时时间为1000us。
- 消除工程中的warning
- nand驱动中reset控制器之后将原先等待1000us改为轮询STATUS寄存器的INIT_COMP位，超时时间为1000us。

### Added

- 新PMUFW增加FPGA LOAD功能

- eMMC 8bit操作失败后，可自动切换为4bit（该功能默认被注释，不使用）。由vulture配置决定eMMC位宽
- 添加spi nor flash驱动，更新spi外设测试
- 增加pmu回读FPGA功能
- 增加部分位流加载功能



## [1.06] - 2024-11-15

### Fixed

- 修复FSBL中RSA签名BUG。
- 修复FSBL中SHA256计算，先查两个done信号再读寄存器。
- 修复FSBL问题，修改DUNMY CLOCK COUNT为10000，原来10可能不够导致位流加载不成功
- 修复NAND烧写时全片擦除越界的Bug

### Changed

- 删除FSBL代码中一些乱码注释

- 修改FSBL和关联BSP中违背以下准则的代码

  GJB_8114 R-1-1-14

  GJB_8114 R-1-1-23

  GJB_8114 R-1-2-1

  GJB_8114 R-1-2-2

  GJB_8114 R-1-2-4

  GJB_8114 R-1-4-1

  GJB_8114 R-1-4-6

  GJB_8114 R-1-7-11

  GJB_8114 R-1-12-5

- 消除FSBL中断Warning

### Added

- 增加NAND烧写脚本，nand_8kpagesize
- QSPI，NAND，SDMMC外设测试增加性能测试选项



## [1.05] - 2024-10-29

### Fixed

- 修复FSBL secondboot问题
- 修复SD驱动中sdma64和adma64模式下无法访问大于4G空间的问题

### Changed

- 删除FSBL冗余代码

### Added

- 增加FSBL板级支持代码
- 增加FSBL USB加载功能



## [1.04] - 2024-10-18

### Fixed

### Changed

- 更新gtr初始化，去除gtr配置计算代码，通过vulture计算出配置值，写入寄存器。

### Added

- 新增驱动使qspi控制器支持spi nand器件。外设测试中添加spi nand example。
- 新增LWIP工程。



## [1.03] - 2024-09-29

### Fixed

- 修复FSBL加载partition attribute错误的问题。
- 修复FSBL引导pmufw错误的问题。

### Changed
- 更新axidma驱动
- 更新i2c example

### Added



## [1.02] - 2024-09-25

### Fixed

- 修复spi低速下数据来不及从发出，spi控制器提前disable的问题。

### Changed

- 将ddr_init_data和fmsh_gtr链接到FSBL最后，用户程序可以覆盖这一部分代码，在SRAM上执行。

### Added

- 增加PowerManage_CA53和PowerManage_CR5工程。



## [1.01] - 2024-09-14

### Fixed

- 修复GMAC example中cache使用问题。
- 修复调试RPU时，init.mac重复加载导致报警告的问题。
- 修复pm_common中pm_write(p, v)指针和值写反的问题
- rpu初始化脚本中添加释放halt，解决jtag启动模式下执行完fsbl没有释放halt导致rpu无法调试的问题

### Changed

- PeripheralTest中将gic_selftest的初始化和自测试功能分开，初始化包成FGicPs_CommonInit函数。

### Added

- FSBL增加初始化DDR ECC功能
- 在Bist_CA53工程中添加了CAN0的测试工程
- 添加PCIE驱动
- 在Bist_CA53工程中添加了SDI的测试工程
- 增加通过脚本完成ps初始化功能（需要vulture配合）

- 在PmuFw工程中PmConfigObjectMulti预配置部分增加APU对VPU、GPU的requirement
- Bist_CA53工程添加memtest和ps button bist



## [1.00] - 2024-09-06

### Fixed

### Changed

### Added



---

