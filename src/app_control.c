#include "app_control.h"

void AppControl_init(const AppControlConfig *cfg, AppControlState *state)
{
    state->x_raw = JOY_CENTER;
    state->y_raw = JOY_CENTER;
    state->command = 'S';
    state->gear = 3;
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
    } else if (cmd == 'F' || cmd == 'B' || cmd == 'L' || cmd == 'R' || cmd == 'S') {
        state->command = cmd;
    } else {
        return;
    }

    switch (state->gear) {
        case 1: state->speed_ratio = 0.3f; break;
        case 2: state->speed_ratio = 0.6f; break;
        default: state->speed_ratio = 1.0f; break;
    }
}

void AppControl_computeOutput(const AppControlConfig *cfg,
                              const AppControlState *state,
                              AppControlOutput *out)
{
    const uint16_t x_raw = state->x_raw;
    const uint16_t y_raw = state->y_raw;

    out->dac_x = JOY_CENTER;
    out->dac_y = JOY_CENTER;

    // 安全仲裁逻辑：检查摇杆是否在死区外
    if ((x_raw > JOY_CENTER + DEADZONE || x_raw < JOY_CENTER - DEADZONE) ||
        (y_raw > JOY_CENTER + DEADZONE || y_raw < JOY_CENTER - DEADZONE))
    {
        // 状态A：人工接管
        out->dac_x = x_raw;
        out->dac_y = y_raw;
        return;
    }
    else
    {
        // 状态B：语音/命令控制
        uint16_t val_fast_side = (uint16_t)(DEV_DOWN * state->speed_ratio);

        switch (state->command)
        {
            case 'F': // 前进
                out->dac_x = JOY_CENTER; 
                out->dac_y = JOY_CENTER - val_fast_side; 
                break;

            case 'B': // 后退
                out->dac_x = JOY_CENTER; 
                out->dac_y = JOY_CENTER + DEV_UP; 
                break;

            case 'L': // 左转
                out->dac_x = JOY_CENTER - val_fast_side; 
                out->dac_y = JOY_CENTER; 
                break;

            case 'R': // 右转
                out->dac_x = JOY_CENTER + DEV_UP; 
                out->dac_y = JOY_CENTER; 
                break;

            case 'S': // 停止
            default:
                out->dac_x = JOY_CENTER; 
                out->dac_y = JOY_CENTER; 
                break;
        }
    }
}