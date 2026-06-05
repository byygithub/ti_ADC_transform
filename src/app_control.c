#include "app_control.h"

void AppControl_init(const AppControlConfig *cfg, AppControlState *state)
{
    state->x_raw = cfg->joy_center;
    state->y_raw = cfg->joy_center;
    state->command = 'S';
    state->gear = 3U;
    state->speed_ratio = 1.0f;
}

void AppControl_handleCommand(AppControlState *state, char cmd)
{
    if (cmd == 'D') {
        if (state->gear > 1U) {
            state->gear--;
        }
    } else if (cmd == 'A') {
        if (state->gear < 3U) {
            state->gear++;
        }
    } else if ((cmd == 'F') || (cmd == 'B') || (cmd == 'L') ||
               (cmd == 'R') || (cmd == 'S')) {
        state->command = cmd;
    } else {
        return;
    }

    switch (state->gear) {
    case 1U:
        state->speed_ratio = 0.3f;
        break;
    case 2U:
        state->speed_ratio = 0.6f;
        break;
    default:
        state->speed_ratio = 1.0f;
        break;
    }
}

void AppControl_computeOutput(const AppControlConfig *cfg,
                              const AppControlState *state,
                              AppControlOutput *out)
{
    const uint16_t x_raw = state->x_raw;
    const uint16_t y_raw = state->y_raw;

    out->dac_x = cfg->joy_center;
    out->dac_y = cfg->joy_center;

    // 摇杆离开死区时直接接管输出。
    if (((x_raw > (cfg->joy_center + cfg->deadzone)) ||
         (x_raw < (cfg->joy_center - cfg->deadzone))) ||
        ((y_raw > (cfg->joy_center + cfg->deadzone)) ||
         (y_raw < (cfg->joy_center - cfg->deadzone)))) {
        out->dac_x = x_raw;
        out->dac_y = y_raw;
        return;
    }

    // 摇杆在死区内时使用串口命令输出。
    {
        uint16_t val_fast_side = (uint16_t) (cfg->dev_down * state->speed_ratio);

        switch (state->command) {
        case 'F':
            out->dac_x = cfg->joy_center;
            out->dac_y = cfg->joy_center - val_fast_side;
            break;
        case 'B':
            out->dac_x = cfg->joy_center;
            out->dac_y = cfg->joy_center + cfg->dev_up;
            break;
        case 'L':
            out->dac_x = cfg->joy_center - val_fast_side;
            out->dac_y = cfg->joy_center;
            break;
        case 'R':
            out->dac_x = cfg->joy_center + cfg->dev_up;
            out->dac_y = cfg->joy_center;
            break;
        case 'S':
        default:
            out->dac_x = cfg->joy_center;
            out->dac_y = cfg->joy_center;
            break;
        }
    }
}
