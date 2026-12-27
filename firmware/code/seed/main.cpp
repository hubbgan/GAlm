#include <algorithm>
#include "daisy_seed.h"
#include <cmath>

using namespace daisy;

DaisySeed hardware;

const size_t buffer_size = 7;
uint8_t DMA_BUFFER_MEM_SECTION buffer[buffer_size]{};

volatile float drive = 1.0f;
volatile float volume = 1.0f;
volatile uint8_t effect = 0;

void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size) {
    for (size_t i = 0; i < size; i++) {
        float sound = in[0][i];
        float x = in[0][i] * drive;

        if ((effect>>7) & 1) { // overdrive
            sound = x/(1.0f+fabsf(x));
        }

        if ((effect>>6) & 1) {
            sound = std::max(-0.3f, std::min(0.3f, x));
        }

        sound *= volume;

        out[0][i] = sound;
        out[1][i] = sound;
    }
}


volatile bool transfer_done = false;
void SpiDmaHandle(void* context, SpiHandle::Result result) {
    if (result == SpiHandle::Result::OK) {
        transfer_done = true;
    }
}

int main()
{
    hardware.Configure();
    hardware.Init();

    SpiHandle spiHandle;

    SpiHandle::Config conf;
    conf.mode = SpiHandle::Config::Mode::SLAVE;
    conf.periph = SpiHandle::Config::Peripheral::SPI_2;

    conf.pin_config.sclk = seed::D9;
    conf.pin_config.miso = seed::D11;
    conf.pin_config.nss = seed::D8;
    conf.pin_config.mosi = seed::D10;

    conf.direction = SpiHandle::Config::Direction::TWO_LINES;
    conf.nss = SpiHandle::Config::NSS::HARD_INPUT;

    spiHandle.Init(conf);
    spiHandle.DmaReceive(buffer, buffer_size, nullptr, SpiDmaHandle, nullptr);

    hardware.StartAudio(AudioCallback);

    while (true) {
        if (transfer_done) {
            transfer_done = false;

            drive = (((uint16_t)buffer[0]<<8)|(uint16_t)buffer[1])/100.0f;
            volume = (((uint16_t)buffer[2]<<8)|(uint16_t)buffer[3])/1000.0f;
            effect = buffer[6];

            spiHandle.DmaReceive(buffer, buffer_size, nullptr, SpiDmaHandle, nullptr);
        }
    }
}