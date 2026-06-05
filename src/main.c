#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>

#include "platform_mspm0.h"
#include "app_control.h"

static void dbg_printf(const char *fmt, ...)
{
    char buf[128];
    va_list ap;

    // 把可变参数格式化到本地缓冲区，再统一走 UART0 打印。
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    Platform_uartDebugPrint(buf);
}

static const char *cmdDirString(char cmd)
{
    switch (cmd) {
    case 'F': return "F(CMD)";
    case 'B': return "B(CMD)";
    case 'L': return "L(CMD)";
    case 'R': return "R(CMD)";
    case 'S':
    default:  return "S(CMD)";
    }
}

int main(void)
{
    PlatformAdcSample sample;
    AppControlConfig cfg = {
        .joy_center = JOY_CENTER,
        .deadzone = DEADZONE,
        .dev_down = DEV_DOWN,
        .dev_up = DEV_UP,
    };
    AppControlState state;
    AppControlOutput out;
    char cmd;
    const char *dir_str;
    char forced_cmd = 'S';
    uint8_t forced_ticks = 0U;
    uint16_t filt_x = JOY_CENTER;
    uint16_t filt_y = JOY_CENTER;
    char last_joy_dir = 'S';

    Platform_init();

    // 初始化控制状态：默认停止、最高档、摇杆中位。
    AppControl_init(&cfg, &state);
    Platform_delayMs(100U);
    dbg_printf("START\r\n");

    while (1) {
        bool force_active;

        // 取出 UART 中断收到的命令字符。F/B/L/R/S 会强制输出 0.5s。
        while (Platform_popCommand(&cmd)) {
            AppControl_handleCommand(&state, cmd);
            if ((cmd == 'F') || (cmd == 'B') || (cmd == 'L') ||
                (cmd == 'R') || (cmd == 'S')) {
                forced_cmd = cmd;
                forced_ticks = 5U; // 主循环 100ms 一次，持续 0.5s。
            }
        }

        // ADC 采样：保持原通道和原读取方式。
        if (Platform_adcRead(&sample) == false) {
            dbg_printf("adc read failed\r\n");
            Platform_delayMs(100U);
            continue;
        }

        // 一阶低通滤波：新值权重 1/4，用于摇杆模式抗抖。
        filt_x = (uint16_t)(((uint32_t)filt_x * 3U + sample.adc_x) / 4U);
        filt_y = (uint16_t)(((uint32_t)filt_y * 3U + sample.adc_y) / 4U);

        force_active = (forced_ticks > 0U);
        if (force_active) {
            // 强制命令期间忽略摇杆，把输入置中后只按命令计算 PWM 输出。
            state.x_raw = cfg.joy_center;
            state.y_raw = cfg.joy_center;
            state.command = forced_cmd;
            forced_ticks--;
        } else {
            // 正常模式使用摇杆输入。
            state.x_raw = filt_x;
            state.y_raw = filt_y;
        }

        AppControl_computeOutput(&cfg, &state, &out);

        // 输出到双路 PWM，外接 RC 后可视作模拟电压。
        Platform_dacWrite(out.dac_x, out.dac_y);

        if (force_active) {
            // 强制命令优先显示，避免日志看起来像仍然被 JOY 接管。
            last_joy_dir = 'S';
            dir_str = cmdDirString(forced_cmd);
        } else if ((filt_x > (cfg.joy_center + cfg.deadzone) ||
                    filt_x < (cfg.joy_center - cfg.deadzone)) ||
                   (filt_y > (cfg.joy_center + cfg.deadzone) ||
                    filt_y < (cfg.joy_center - cfg.deadzone))) {
            int32_t dx = (int32_t) filt_x - (int32_t) cfg.joy_center;
            int32_t dy = (int32_t) filt_y - (int32_t) cfg.joy_center;
            int32_t adx = (dx >= 0) ? dx : -dx;
            int32_t ady = (dy >= 0) ? dy : -dy;
            int32_t axis_margin = 120;

            // 轴向滞回：只有某轴明显更大时才切换方向，减少 F/L、B/R 抖动。
            if ((ady - adx) > axis_margin) {
                last_joy_dir = (dy < 0) ? 'F' : 'B';
            } else if ((adx - ady) > axis_margin) {
                last_joy_dir = (dx < 0) ? 'L' : 'R';
            }

            switch (last_joy_dir) {
            case 'F': dir_str = "F(JOY)"; break;
            case 'B': dir_str = "B(JOY)"; break;
            case 'L': dir_str = "L(JOY)"; break;
            case 'R': dir_str = "R(JOY)"; break;
            default:
                if (ady >= adx) {
                    dir_str = (dy < 0) ? "F(JOY)" : "B(JOY)";
                    last_joy_dir = (dy < 0) ? 'F' : 'B';
                } else {
                    dir_str = (dx < 0) ? "L(JOY)" : "R(JOY)";
                    last_joy_dir = (dx < 0) ? 'L' : 'R';
                }
                break;
            }
        } else {
            last_joy_dir = 'S';
            dir_str = cmdDirString(state.command);
        }

        dbg_printf("adc_x:%u,adc_y:%u,dac_x:%u,dac_y:%u,dir:%s\r\n",
                   sample.adc_x, sample.adc_y, out.dac_x, out.dac_y, dir_str);

        if ((force_active == true) && (forced_ticks == 0U)) {
            state.command = 'S';
            forced_cmd = 'S';
        }

        Platform_delayMs(100U);
    }
}
