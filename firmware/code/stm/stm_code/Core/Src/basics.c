//
// Created by hubert on 12/31/26.
//

#include "basics.h"

Button_t movement_buttons[MOVEMENT_BUTTONS_COUNT] = {
        [MOVE_PRESS] = {
            .port=GPIOA,
            .name="PRESS",
            .pin=GPIO_PIN_1,
            .last_time=0,
            .last_state=GPIO_PIN_SET
        },

        [MOVE_DOWN] = {
            .port=GPIOA,
            .name="DOWN",
            .pin=GPIO_PIN_2,
            .last_time=0,
            .last_state=GPIO_PIN_SET
        },

        [MOVE_UP] = {
            .port=GPIOA,
            .name="UP",
            .pin=GPIO_PIN_3,
            .last_time=0,
            .last_state=GPIO_PIN_SET
        },

        [MOVE_LEFT] = {
            .port=GPIOA,
            .name="LEFT",
            .pin=GPIO_PIN_4,
            .last_time=0,
            .last_state=GPIO_PIN_SET
        },

        [MOVE_RIGHT] = {
            .port=GPIOA,
            .name="RIGHT",
            .pin=GPIO_PIN_5,
            .last_time=0,
            .last_state=GPIO_PIN_SET
        },

        [MOVE_NEXT] = {
            .port=GPIOB,
            .name="NEXT",
            .pin=GPIO_PIN_10,
            .last_time=0,
            .last_state=GPIO_PIN_SET
        }
};

Button_t quick_actions_buttons[QUICK_ACTION_BUTTONS_COUNT] = {
        [MENU] = {
            .port=GPIOF,
            .name="MENU",
            .pin=GPIO_PIN_0,
            .last_time=0,
            .last_state=GPIO_PIN_SET
        },

        [EXIT] = {
            .port=GPIOF,
            .name="EXIT",
            .pin=GPIO_PIN_1,
            .last_time=0,
            .last_state=GPIO_PIN_SET
        },

        [SAVE] = {
            .port=GPIOA,
            .name="SAVE",
            .pin=GPIO_PIN_0,
            .last_time=0,
            .last_state=GPIO_PIN_SET
        }
};

Footswitch_t footswitches[FOOTSWITCHES_COUNT] = {
        [FS_0] = {
            .port=GPIOA,
            .name="FS_0",
            .pin=GPIO_PIN_7,
            .current_state=GPIO_PIN_SET
        },

        [FS_1] = {
            .port=GPIOA,
            .name="FS_1",
            .pin=GPIO_PIN_6,
            .current_state=GPIO_PIN_SET
        },

        [FS_2] = {
            .port=GPIOA,
            .name="FS_2",
            .pin=GPIO_PIN_8,
            .current_state=GPIO_PIN_SET
        }
};

Encoder_t encoder = {
        .port_b=ENCODER_PORT_B,
        .port_a=ENCODER_PORT_A,

        .pin_a=ENCODER_PIN_A,
        .pin_b=ENCODER_PIN_B,

        .value=0,
        .last_a=GPIO_PIN_SET
};

SPI_HandleTypeDef hspi1;
SPI_HandleTypeDef hspi2;

SpiDev_t spi_device = {
    .cs_port=GPIOD,
    .cs_pin=GPIO_PIN_0,
    .name="DaisySeed",
    .spi_handle=&hspi2
};

Effect_t effects[EFFECTS_COUNT] = {
        {
            .name="FUZZ",
            .is_active=false,
            .uses_expression=false,
            .values={
                    { .name="FUZZ" },
                    },
            .is_shown=false
        },

        {
            .name="DISTORTION",
            .is_active=false,
            .uses_expression=false,
            .values={
                    { .name="DISTORTION" },
                    },
            .is_shown=false
        },

        {
            .name="OVERDRIVE",
            .is_active=false,
            .uses_expression=false,
            .values={
                    { .name="DRIVE" },
                    },
            .is_shown=false
        },

        {
            .name="VOLUME",
            .is_active=true,
            .uses_expression=true,
            .values={
                    { .name="VOLUME", .value=100 }
                    },
            .is_shown=true
        },

        {
            .name="CHORUS",
            .is_active=false,
            .uses_expression=false,
            .values={
                    { .name="FREQ" },
                    { .name="DEPTH" },
                    { .name="LEVEL" },
                    { .name="TONE" },
                    },
            .is_shown=false
        },

        {
            .name="TREMOLO",
            .is_active=false,
            .uses_expression=false,
            .values={
                    { .name="FREQ" },
                    { .name="DEPTH" },
                    { .name="LEVEL" },
                    { .name="WAVE" },
                    },
            .is_shown=false
        },

        {
            .name="FLANGER",
            .is_active=false,
            .uses_expression=false,
            .values={
                    { .name="DELAY" },
                    { .name="DEPTH" },
                    { .name="FREQ" },
                    { .name="FEEDBACK" },
                    },
            .is_shown=false
        },

        {
            .name="AUTOWAH",
            .is_active=false,
            .uses_expression=false,
            .values={
                    { .name="SENSITIVITY" },
                    },
            .is_shown=false
        }
};