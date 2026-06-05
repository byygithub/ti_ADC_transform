# MSPM0G3507 电动轮椅控制工程

本工程基于 TI MSPM0G3507 开发板，实现摇杆优先、串口/语音指令控制、PWM 模拟摇杆电压输出，以及 4 路 HC-SR04 超声波避障。

## 核心功能

- 手动摇杆优先：ADC 摇杆输入离开死区后，直接接管输出。
- 串口/语音控制：支持 `F/B/L/R/S` 方向命令。
- 三档速度：`D` 降档，`A` 升档。
- 双串口：
  - `UART_1`：命令串口，接收 `F/B/L/R/S/A/D`
  - `UART_0`：调试串口，输出状态日志
- 4 路 HC-SR04 避障：任意一路测距小于 `10cm` 时，打断串口/语音控制并停车。
- 摇杆可覆盖避障停车：摇杆离开死区时允许人工接管。

## 主要文件

- `src/main.c`：主循环、4 路超声波测距、控制仲裁、调试打印
- `src/app_control.c`：与芯片无关的方向/档位/输出计算
- `src/platform_mspm0.c`：MSPM0 DriverLib 适配层
- `inc/app_control.h`：控制参数与数据结构
- `inc/platform_mspm0.h`：平台层接口
- `inc/wheelchair_ti_port.h`：串口、ADC 等工程映射
- `Config/ti_msp_dl_config.c/.h`：SysConfig/DriverLib 外设配置

## 已使用引脚

### 控制核心

| 功能 | 引脚 | 说明 |
| --- | --- | --- |
| PWM_DAC_X | PA18 | X 轴 PWM 模拟输出，TIMG7 CCP1 |
| PWM_DAC_Y | PB18 | Y 轴 PWM 模拟输出，TIMA1 CCP1 |
| ADC X | PA25 | 摇杆 X，ADC MEM0 |
| ADC Y | PB24 | 摇杆 Y，ADC MEM1 |
| UART0 TX | PA10 | 调试串口发送 |
| UART0 RX | PA11 | 调试串口接收 |
| UART1 TX | PB6 | 命令串口发送 |
| UART1 RX | PB7 | 命令串口接收 |

### 4 路超声波

| 超声波 | TRIG | ECHO | 说明 |
| --- | --- | --- | --- |
| US1 | PA16 | PA17 | 前方或主避障方向 |
| US2 | PA21 | PA22 | 可按车体方向布置 |
| US3 | PA23 | PA24 | 可按车体方向布置 |
| US4 | PA26 | PA27 | 可按车体方向布置 |

### 其它已配置引脚

| 功能组 | 引脚 |
| --- | --- |
| HFXT | PA5, PA6 |
| I2C0 定义 | PA28, PA31 |
| DAC0/DAC1 定义 | PA20, PA19 |
| LED | PB22 |
| 左侧控制 GPIO | PA12, PA13, PA14, PA7 |
| 右侧控制 GPIO | PB4, PB12, PB15, PB13 |
| 灰度/循迹输入 | PA15, PB11, PA4, PB5, PB10 |
| 灰度地址 | PB0, PB1, PB2 |
| Serial DAT/CLK | PB8, PB9 |
| Software IIC | PA1, PA0 |
| 4 路超声波 | PA16, PA17, PA21, PA22, PA23, PA24, PA26, PA27 |

新增模块时不要复用以上引脚。

## 超声波避障逻辑

每轮主循环依次触发 4 个 HC-SR04，读取距离：

- 有任意一路有效距离 `< 10cm`
- 且摇杆没有离开死区
- 则进入 `ULTRASONIC_STOP`，输出回中位，清除当前串口强制命令

如果摇杆离开死区，状态为 `JOY_MANUAL`，摇杆直接接管输出，超声波不强制停车。

## 调试输出

主日志：

```text
adc_x:...,adc_y:...,dac_x:...,dac_y:...,dir:...
```

超声波距离与状态：

```text
us_dist1:...,us_dist2:...,us_dist3:...,us_dist4:...,us_state:...
```

测距错误原因：

```text
us_err1:...,us_err2:...,us_err3:...,us_err4:...
```

`us_state` 含义：

| 状态 | 含义 |
| --- | --- |
| NO_ECHO | 4 路都没有有效回波 |
| JOY_MANUAL | 摇杆正在人工接管 |
| ULTRASONIC_STOP | 至少一路小于 10cm，当前应停车 |
| CMD_ALLOWED | 距离安全，允许串口/语音控制 |

`us_err` 含义：

| 错误 | 含义 |
| --- | --- |
| OK | 测距成功 |
| WAIT_HIGH_TIMEOUT | 触发后没有等到 ECHO 变高 |
| ECHO_STUCK_HIGH | 测距前 ECHO 一直是高电平 |
| ECHO_HIGH_TIMEOUT | ECHO 高电平持续过久 |

## 当前控制参数

参数位于 `inc/app_control.h`：

```c
#define JOY_CENTER  2048U
#define DEADZONE    150U
#define DEV_DOWN    1500U
#define DEV_UP      500U
```

如果实际摇杆中位或输出电压不同，需要按实测 ADC/DAC 值重新标定。

## 硬件注意事项

- HC-SR04 的 `VCC`、MSPM0G3507 开发板、轮椅控制电路必须共地。
- 常见 HC-SR04 的 `ECHO` 是 5V 高电平，MSPM0G3507 GPIO 是 3.3V 逻辑，ECHO 必须经过分压或电平转换后再接入。
- 4 个超声波不要同时触发，本工程采用顺序触发并留出间隔，减少串扰。
- 如果某一路持续 `WAIT_HIGH_TIMEOUT`，重点检查该路 ECHO 接线、电平转换和共地。
