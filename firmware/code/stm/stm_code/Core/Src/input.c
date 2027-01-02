//
// Created by hubert on 12/31/26.
//

#include "input.h"

size_t readButtonGroup(Button_t buttons[], size_t size) {
    uint32_t time = HAL_GetTick();

    size_t pressed_button = 0;
    for (size_t i = 0; i < size; i++) {
        Button_t* button = &buttons[i];
        uint8_t pin_state = HAL_GPIO_ReadPin(button->port, button->pin);

        uint32_t difference = time - button->last_time;
        if (pin_state != button->last_state && difference > DEBOUNCE_TIME_RATE_MS) {
            button->last_time = time;
            button->last_state = pin_state;

            if (button->last_state == GPIO_PIN_RESET && pressed_button == 0)
                pressed_button = i+1;
        }
    }

    return pressed_button; // Returns 0 if none of buttons was pressed
}

void readFootswitchesStates(Footswitch_t footswitch_list[], size_t size) {
    for (size_t i = 0; i < size; i++) {
        Footswitch_t* footswitch = &footswitch_list[i];
        footswitch->current_state = HAL_GPIO_ReadPin(footswitch->port, footswitch->pin);
    }
}

void readEncoder(Encoder_t* enc) {
    uint8_t a_state = HAL_GPIO_ReadPin(enc->port_a, enc->pin_a);

    if (enc->last_a == GPIO_PIN_SET && a_state == GPIO_PIN_RESET) {
        uint8_t b_state = HAL_GPIO_ReadPin(enc->port_b, enc->pin_b);

        if (a_state != b_state) {
            if (enc->value < 255) enc->value++;
        } else {
            if (enc->value > 0) enc->value--;
        }
    }

    enc->last_a = a_state;
}
