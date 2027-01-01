//
// Created by hubert on 12/31/26.
//

#ifndef STM_CODE_INPUT_HPP
#define STM_CODE_INPUT_HPP

#include "basics.h"
#include "main.h"

size_t readButtonGroup(Button_t buttons[], size_t size);
void readFootswitchesStates(Footswitch_t footswitch_list[], size_t size);

void readEncoder(Encoder_t* enc);

#endif //STM_CODE_INPUT_HPP
