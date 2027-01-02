//
// Created by hubert on 1/1/27.
//

#ifndef STM_CODE_SCREEN_H
#define STM_CODE_SCREEN_H

#include "main.h"
#include "basics.h"
#include "input.h"

#include "Lib/ili9341/ili9341.h"
#include "Lib/ili9341/fonts.h"

void clear();
void updateMenu();
void handleMovement();
void drawMenu();
void increase(uint8_t *value, uint8_t comparison);
void decrease(uint8_t* value);


#endif //STM_CODE_SCREEN_H
