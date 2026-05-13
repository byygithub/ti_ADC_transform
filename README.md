# MSPM0G3507 功能复刻说明

本目录把 STM32 版本核心逻辑完整迁移为 MSPM0 结构化代码：
- 手动摇杆优先（ADC 超出死区则直通 DAC）
- 语音指令控制（`F/B/L/R/S`）
- 三档速度（`D` 降档, `A` 升档）
- 双串口：
  - `UART_CMD_INST` 接收上位机/树莓派指令
  - `UART_DBG_INST` 输出调试日志

## 文件
- `src/main.c`：主循环和中断入口
- `src/app_control.c`：与芯片无关的控制算法
- `src/platform_mspm0.c`：MSPM0 DriverLib 适配层
- `inc/app_control.h`
- `inc/platform_mspm0.h`

## 与 Software_IIC 的对齐方式
代码默认按你提供的 `Software_IIC/ti_msp_dl_config.h` 适配：
- `UART_1` 作为命令串口（接收 `F/B/L/R/S/A/D`）
- `UART_0` 作为调试串口
- `ADC1_INST` 的 `MEM0/MEM1` 作为摇杆 X/Y

这些映射集中在 `inc/wheelchair_ti_port.h`，可按你的引脚改。

## 你还需要在 SysConfig 补的配置
`Software_IIC` 案例目前没有 DAC 实例定义。要复刻 STM32 功能，必须新增 2 路 DAC 输出：
- X 轴输出 DAC（映射为 `WC_DAC_X_INST`）
- Y 轴输出 DAC（映射为 `WC_DAC_Y_INST`）

并在 `inc/wheelchair_ti_port.h` 里把这两个宏改成你新增的 DAC 实例名。

如果你当前板级只用到 1 路 DAC，请告诉我，我可以给你改成“单 DAC + GPIO 模拟开关复用”或“PWM+RC 近似模拟量”方案。

## 关键硬件映射建议
- ADC X/Y：接摇杆 X/Y
- DAC X/Y：接电动轮椅原摇杆模拟量注入点
- CMD UART：接语音模块/树莓派
- DBG UART：接串口助手

## 与 STM32 版本一致的参数
- `JOY_CENTER = 3102`
- `DEADZONE = 200`
- `DEV_DOWN = 2300`
- `DEV_UP = 600`

如果 TI 侧 ADC/DAC 参考电压不是 3.3V，需按实际满量程重标定以上值。
