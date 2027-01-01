//
// Created by hubert on 12/31/26.
//

#ifndef STM_CODE_BASICS_H
#define STM_CODE_BASICS_H

#include "main.h"
#include <stdbool.h>

#define EFFECTS_COUNT 8
#define VALUES_PER_EFFECT 8

#define ENCODER_PIN_A GPIO_PIN_12
#define ENCODER_PORT_A GPIOB

#define ENCODER_PIN_B GPIO_PIN_11
#define ENCODER_PORT_B GPIOB

#define DEBOUNCE_TIME_RATE_MS 25
#define SENDING_CYCLE_RATE 50
#define EFFECT_SIZE_IN_BYTES 11
#define MAX_SHOWN_EFFECTS_COUNT 3

typedef struct {
    GPIO_TypeDef* port;
    const char* name;
    uint32_t last_time;
    uint16_t pin;
    uint8_t last_state;
} Button_t;

typedef struct {
    GPIO_TypeDef* port;
    const char* name;
    uint16_t pin;
    uint8_t current_state;
} Footswitch_t;

typedef struct {
    GPIO_TypeDef* cs_port;
    const char* name;
    uint16_t cs_pin;
    SPI_HandleTypeDef* spi_handle;
} SpiDev_t;

typedef struct {
    GPIO_TypeDef* port_a;
    uint16_t pin_a;

    GPIO_TypeDef* port_b;
    uint16_t pin_b;

    uint8_t value;
    uint8_t last_a;
} Encoder_t;

extern Encoder_t encoder;

typedef struct {
    const char* name;
    uint8_t is_active;
    uint8_t is_shown;
    uint8_t uses_expression;
    uint8_t values[VALUES_PER_EFFECT];
} Effect_t;

extern Effect_t effects[EFFECTS_COUNT];

extern SPI_HandleTypeDef hspi1;
extern SPI_HandleTypeDef hspi2;
extern SpiDev_t spi_device;

enum MOVEMENT_BUTTONS {
    MOVE_PRESS = 0, MOVE_DOWN = 1,
    MOVE_UP = 2,    MOVE_LEFT = 3,
    MOVE_RIGHT = 4, MOVE_NEXT = 5,
    MOVEMENT_BUTTONS_COUNT    = 6,
};

extern Button_t movement_buttons[MOVEMENT_BUTTONS_COUNT];

enum QUICK_ACTION_BUTTONS {
    MENU, EXIT, SAVE, QUICK_ACTION_BUTTONS_COUNT
};

extern Button_t quick_actions_buttons[QUICK_ACTION_BUTTONS_COUNT];

enum FOOTSWITCHES {
    FS_0, FS_1, FS_2, FOOTSWITCHES_COUNT
};

extern Footswitch_t footswitches[FOOTSWITCHES_COUNT];

#endif //STM_CODE_BASICS_H
