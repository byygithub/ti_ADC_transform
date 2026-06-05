#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>

#include "platform_mspm0.h"
#include "app_control.h"
#include "ti_msp_dl_config.h"

#define ULTRASONIC_COUNT    4U

#define US1_TRIG_PORT       GPIOA
#define US1_TRIG_PIN        DL_GPIO_PIN_16
#define US1_TRIG_IOMUX      IOMUX_PINCM38
#define US1_ECHO_PORT       GPIOA
#define US1_ECHO_PIN        DL_GPIO_PIN_17
#define US1_ECHO_IOMUX      IOMUX_PINCM39

#define US2_TRIG_PORT       GPIOA
#define US2_TRIG_PIN        DL_GPIO_PIN_21
#define US2_TRIG_IOMUX      IOMUX_PINCM46
#define US2_ECHO_PORT       GPIOA
#define US2_ECHO_PIN        DL_GPIO_PIN_22
#define US2_ECHO_IOMUX      IOMUX_PINCM47

#define US3_TRIG_PORT       GPIOA
#define US3_TRIG_PIN        DL_GPIO_PIN_23
#define US3_TRIG_IOMUX      IOMUX_PINCM53
#define US3_ECHO_PORT       GPIOA
#define US3_ECHO_PIN        DL_GPIO_PIN_24
#define US3_ECHO_IOMUX      IOMUX_PINCM54

#define US4_TRIG_PORT       GPIOA
#define US4_TRIG_PIN        DL_GPIO_PIN_26
#define US4_TRIG_IOMUX      IOMUX_PINCM59
#define US4_ECHO_PORT       GPIOA
#define US4_ECHO_PIN        DL_GPIO_PIN_27
#define US4_ECHO_IOMUX      IOMUX_PINCM60

#define ULTRASONIC_STOP_CM  10U
#define ECHO_TIMEOUT_US     30000U
#define ECHO_IDLE_TIMEOUT_US 3000U

typedef struct {
    GPIO_Regs *trig_port;
    uint32_t trig_pin;
    uint32_t trig_iomux;
    GPIO_Regs *echo_port;
    uint32_t echo_pin;
    uint32_t echo_iomux;
} UltrasonicSensor;

static const UltrasonicSensor g_ultrasonic[ULTRASONIC_COUNT] = {
    { US1_TRIG_PORT, US1_TRIG_PIN, US1_TRIG_IOMUX,
      US1_ECHO_PORT, US1_ECHO_PIN, US1_ECHO_IOMUX },
    { US2_TRIG_PORT, US2_TRIG_PIN, US2_TRIG_IOMUX,
      US2_ECHO_PORT, US2_ECHO_PIN, US2_ECHO_IOMUX },
    { US3_TRIG_PORT, US3_TRIG_PIN, US3_TRIG_IOMUX,
      US3_ECHO_PORT, US3_ECHO_PIN, US3_ECHO_IOMUX },
    { US4_TRIG_PORT, US4_TRIG_PIN, US4_TRIG_IOMUX,
      US4_ECHO_PORT, US4_ECHO_PIN, US4_ECHO_IOMUX },
};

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

static void delay_us(uint32_t us)
{
    delay_cycles((CPUCLK_FREQ / 1000000U) * us);
}

static void Ultrasonic_init(void)
{
    uint32_t i;

    for (i = 0U; i < ULTRASONIC_COUNT; i++) {
        DL_GPIO_initDigitalOutput(g_ultrasonic[i].trig_iomux);
        DL_GPIO_initDigitalInputFeatures(g_ultrasonic[i].echo_iomux,
            DL_GPIO_INVERSION_DISABLE,
            DL_GPIO_RESISTOR_NONE,
            DL_GPIO_HYSTERESIS_ENABLE,
            DL_GPIO_WAKEUP_DISABLE);

        DL_GPIO_clearPins(g_ultrasonic[i].trig_port,
                          g_ultrasonic[i].trig_pin);
        DL_GPIO_enableOutput(g_ultrasonic[i].trig_port,
                             g_ultrasonic[i].trig_pin);
    }
}

static bool Ultrasonic_readDistanceCm(const UltrasonicSensor *sensor,
                                      uint16_t *distance_cm,
                                      uint32_t *echo_us_out,
                                      const char **error)
{
    uint32_t wait_us = 0U;
    uint32_t echo_us = 0U;

    if ((sensor == NULL) || (distance_cm == NULL) ||
        (echo_us_out == NULL) || (error == NULL)) {
        return false;
    }

    *distance_cm = 0U;
    *echo_us_out = 0U;
    *error = "OK";

    while ((DL_GPIO_readPins(sensor->echo_port, sensor->echo_pin) != 0U) &&
           (wait_us < ECHO_IDLE_TIMEOUT_US)) {
        delay_us(1U);
        wait_us++;
    }

    if (wait_us >= ECHO_IDLE_TIMEOUT_US) {
        *error = "ECHO_STUCK_HIGH";
        return false;
    }

    DL_GPIO_clearPins(sensor->trig_port, sensor->trig_pin);
    delay_us(2U);
    DL_GPIO_setPins(sensor->trig_port, sensor->trig_pin);
    delay_us(20U);
    DL_GPIO_clearPins(sensor->trig_port, sensor->trig_pin);

    wait_us = 0U;
    while ((DL_GPIO_readPins(sensor->echo_port, sensor->echo_pin) == 0U) &&
           (wait_us < ECHO_TIMEOUT_US)) {
        delay_us(1U);
        wait_us++;
    }

    if (wait_us >= ECHO_TIMEOUT_US) {
        *error = "WAIT_HIGH_TIMEOUT";
        return false;
    }

    while ((DL_GPIO_readPins(sensor->echo_port, sensor->echo_pin) != 0U) &&
           (echo_us < ECHO_TIMEOUT_US)) {
        delay_us(1U);
        echo_us++;
    }

    if (echo_us >= ECHO_TIMEOUT_US) {
        *echo_us_out = echo_us;
        *error = "ECHO_HIGH_TIMEOUT";
        return false;
    }

    *echo_us_out = echo_us;
    *distance_cm = (uint16_t)(echo_us / 58U);
    return true;
}

static bool joystickActive(uint16_t x, uint16_t y, const AppControlConfig *cfg)
{
    return ((x > (cfg->joy_center + cfg->deadzone)) ||
            (x < (cfg->joy_center - cfg->deadzone)) ||
            (y > (cfg->joy_center + cfg->deadzone)) ||
            (y < (cfg->joy_center - cfg->deadzone)));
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
    uint16_t distance_cm[ULTRASONIC_COUNT] = { 0U, 0U, 0U, 0U };
    uint32_t echo_us[ULTRASONIC_COUNT] = { 0U, 0U, 0U, 0U };
    bool distance_valid[ULTRASONIC_COUNT] = { false, false, false, false };
    const char *us_error[ULTRASONIC_COUNT] = { "OK", "OK", "OK", "OK" };
    const char *us_state;
    char last_joy_dir = 'S';

    Platform_init();
    Ultrasonic_init();

    // 初始化控制状态：默认停止、最高档、摇杆中位。
    AppControl_init(&cfg, &state);
    Platform_delayMs(100U);
    dbg_printf("START\r\n");

    while (1) {
        uint32_t i;
        bool force_active;
        bool joy_active;
        bool any_distance_valid = false;
        bool any_ultrasonic_close = false;
        bool obstacle_stop;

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

        joy_active = joystickActive(filt_x, filt_y, &cfg);
        for (i = 0U; i < ULTRASONIC_COUNT; i++) {
            distance_valid[i] = Ultrasonic_readDistanceCm(
                &g_ultrasonic[i], &distance_cm[i], &echo_us[i],
                &us_error[i]);
            if (distance_valid[i]) {
                any_distance_valid = true;
                if (distance_cm[i] < ULTRASONIC_STOP_CM) {
                    any_ultrasonic_close = true;
                }
            }
            delay_us(60000U);
        }

        obstacle_stop = (any_ultrasonic_close && (joy_active == false));
        if (any_distance_valid == false) {
            us_state = "NO_ECHO";
        } else if (joy_active) {
            us_state = "JOY_MANUAL";
        } else if (any_ultrasonic_close) {
            us_state = "ULTRASONIC_STOP";
        } else {
            us_state = "CMD_ALLOWED";
        }

        if (joy_active) {
            // 手动摇杆接管时取消未完成的串口强制命令，避免松开摇杆后旧命令继续执行。
            state.command = 'S';
            forced_cmd = 'S';
            forced_ticks = 0U;
        }

        force_active = ((forced_ticks > 0U) && (joy_active == false));
        if (obstacle_stop) {
            // 超声波只拦截串口/语音控制；摇杆离开死区时允许人工接管。
            state.x_raw = cfg.joy_center;
            state.y_raw = cfg.joy_center;
            state.command = 'S';
            forced_cmd = 'S';
            forced_ticks = 0U;
            out.dac_x = cfg.joy_center;
            out.dac_y = cfg.joy_center;
        } else if (force_active) {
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

        if (obstacle_stop == false) {
            AppControl_computeOutput(&cfg, &state, &out);
        }

        // 输出到双路 PWM，外接 RC 后可视作模拟电压。
        Platform_dacWrite(out.dac_x, out.dac_y);

        if (obstacle_stop) {
            last_joy_dir = 'S';
            dir_str = "S(US)";
        } else if (force_active) {
            // 强制命令优先显示，避免日志看起来像仍然被 JOY 接管。
            last_joy_dir = 'S';
            dir_str = cmdDirString(forced_cmd);
        } else if (joy_active) {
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
                   sample.adc_x, sample.adc_y, out.dac_x, out.dac_y,
                   dir_str);
        dbg_printf("us_dist1:%u,us_dist2:%u,us_dist3:%u,us_dist4:%u,us_state:%s\r\n",
                   distance_valid[0] ? distance_cm[0] : 0U,
                   distance_valid[1] ? distance_cm[1] : 0U,
                   distance_valid[2] ? distance_cm[2] : 0U,
                   distance_valid[3] ? distance_cm[3] : 0U,
                   us_state);
        dbg_printf("us_err1:%s,us_err2:%s,us_err3:%s,us_err4:%s\r\n",
                   us_error[0], us_error[1], us_error[2], us_error[3]);

        if ((force_active == true) && (forced_ticks == 0U)) {
            state.command = 'S';
            forced_cmd = 'S';
        }

        Platform_delayMs(100U);
    }
}
