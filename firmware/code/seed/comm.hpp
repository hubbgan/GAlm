//
// Created by hubert on 12/27/26.
//

#pragma once

#include "daisy_seed.h"

using namespace daisy;

void init(UartHandler& uart) {
    UartHandler::Config config;
    config.periph = UartHandler::Config::Peripheral::USART_1;
    config.mode = UartHandler::Config::Mode::TX_RX;
    config.pin_config.tx = seed::D14;
    config.pin_config.tx = seed::D15;

    uart.Init(config);
}

#ifdef COMM_IMPLEMENTATION

#endif