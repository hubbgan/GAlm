//
// Created by hubert on 1/1/27.
//

#include "spi.h"


void transmit(uint8_t* packet, size_t size, SpiDev_t spi) {
    HAL_GPIO_WritePin(spi.cs_port, spi.cs_pin, GPIO_PIN_SET);
    HAL_SPI_Transmit(spi.spi_handle, packet, size, 100);
    HAL_GPIO_WritePin(spi.cs_port, spi.cs_pin, GPIO_PIN_RESET);
}

void receive(uint8_t* buffer, size_t size, SpiDev_t spi) {
    HAL_GPIO_WritePin(spi.cs_port, spi.cs_pin, GPIO_PIN_SET);
    HAL_SPI_Receive(spi.spi_handle,buffer, size, 100);
    HAL_GPIO_WritePin(spi.cs_port, spi.cs_pin, GPIO_PIN_RESET);
}

void sendPacket() {
    const size_t size = EFFECTS_COUNT*EFFECT_SIZE_IN_BYTES; // 8 * 10
    uint8_t packet[size];

    for (size_t i = 0; i < EFFECTS_COUNT; i++) {
        size_t base = i * EFFECT_SIZE_IN_BYTES;

        packet[base] = effects[i].is_active;
        packet[1+base] = effects[i].uses_expression;
        for (size_t j = 0; j < VALUES_PER_EFFECT; j++) {
            packet[j+base+2] = effects[i].values[j].value;
        }
    }

    transmit(packet, size, spi_device);
}
