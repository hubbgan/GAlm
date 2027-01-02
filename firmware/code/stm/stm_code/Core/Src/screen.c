//
// Created by hubert on 1/1/27.
//

#include <stdio.h>
#include "screen.h"

static uint8_t chosen = 0;
static uint8_t chosen_value = 0;
Effect_t *shown[MAX_SHOWN_EFFECTS_COUNT];

void updateMenu() {
    size_t count = 0;
    for (size_t i = 0; i < EFFECTS_COUNT; i++) {
        if (effects[i].is_shown) {
            shown[count] = &effects[i];
            count++;
        }

        if (count >= MAX_SHOWN_EFFECTS_COUNT) {
            return;
        }
    }
}

void clear() {
    ILI9341_FillScreen(ILI9341_BLACK);
}

void drawMenu() {
    for (size_t i = 0; i < MAX_SHOWN_EFFECTS_COUNT; i++) {
        uint16_t bg_color =  (chosen == 0) ? ILI9341_BLUE : ILI9341_CYAN;
        ILI9341_WriteString(i*80, 0, shown[i]->name, Font_11x18, ILI9341_WHITE, bg_color);
    }

    for (size_t i = 0; i < VALUES_PER_EFFECT/2; i++) {
        for (size_t j = 0; j < VALUES_PER_EFFECT/2; ++j) {
            char buf[12];
            snprintf(buf, sizeof(buf), "%d", shown[chosen]->values[i+j].value);

            ILI9341_WriteString((i+1)*(320/((VALUES_PER_EFFECT/2)+1)), (j+1)*(240/(VALUES_PER_EFFECT/2)), buf, Font_11x18, ILI9341_WHITE, ILI9341_BLUE);
        }
    }
}

void increase(uint8_t *value, uint8_t comparison) {
    if (*value < comparison && *value > 0)
        (*value)++;
    else
        *value = 0;
}

void decrease(uint8_t* value) {
    if (*value > 0 && *value < MAX_SHOWN_EFFECTS_COUNT)
        (*value)--;
    else
        *value = 0;
}

void handleMovement() {
    switch (readButtonGroup(movement_buttons, MOVEMENT_BUTTONS_COUNT)) {
        case MOVE_LEFT:
            decrease(&chosen);
            return;
        case MOVE_RIGHT:
            increase(&chosen, MAX_SHOWN_EFFECTS_COUNT);
            return;
        case MOVE_NEXT:
            increase(&chosen_value, MAX_SHOWN_EFFECTS_COUNT);
            return;
        case MOVE_PRESS:
            readEncoder(&encoder);
            shown[chosen]->values[chosen_value].value = encoder.value;
            return;
    }
    if (readButtonGroup(movement_buttons, MOVEMENT_BUTTONS_COUNT) == MOVE_LEFT) {
        if (chosen > 0 && chosen < MAX_SHOWN_EFFECTS_COUNT)
            chosen--;
        else
            chosen = 0;
        encoder.value = 0;
    } else if (readButtonGroup(movement_buttons, MOVEMENT_BUTTONS_COUNT) == MOVE_RIGHT) {
        if (chosen < MAX_SHOWN_EFFECTS_COUNT && chosen > 0)
            chosen++;
        else
            chosen = 0;
        encoder.value = 0;
    } else if (readButtonGroup(movement_buttons, MOVEMENT_BUTTONS_COUNT) == MOVE_NEXT) {
        if (chosen_value < VALUES_PER_EFFECT && chosen_value > 0)
            chosen_value++;
        else
            chosen_value = 0;
        encoder.value = 0;
    }
}