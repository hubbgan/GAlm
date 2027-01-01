//
// Created by hubert on 1/1/27.
//

#ifndef STM_CODE_SPI_H
#define STM_CODE_SPI_H

#include <stdint.h>
#include "main.h"
#include "basics.h"

void transmit(uint8_t* packet, size_t size, SpiDev_t spi);
void receive(uint8_t* buffer, size_t size, SpiDev_t spi);

void sendPacket();

#endif //STM_CODE_SPI_H
