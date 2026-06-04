#ifndef APP_CONTROL_H
#define APP_CONTROL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint16_t joy_center;
    uint16_t deadzone;
    uint16_t dev_down;
    uint16_t dev_up;
} AppControlConfig;

#define JOY_CENTER  2048U
#define DEADZONE    150U
#define DEV_DOWN    1500U
#define DEV_UP      500U

typedef struct {
    uint16_t x_raw;
    uint16_t y_raw;
    char command;
    uint8_t gear;
    float speed_ratio;
} AppControlState;

typedef struct {
    uint16_t dac_x;
    uint16_t dac_y;
} AppControlOutput;

void AppControl_init(const AppControlConfig *cfg, AppControlState *state);
void AppControl_handleCommand(AppControlState *state, char cmd);
void AppControl_computeOutput(const AppControlConfig *cfg,
                              const AppControlState *state,
                              AppControlOutput *out);

#ifdef __cplusplus
}
#endif

#endif
