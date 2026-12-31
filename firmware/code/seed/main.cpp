#include <algorithm>
#include "daisy_seed.h"
#include <cmath>

using namespace daisy;

DaisySeed hardware;

const size_t buffer_size = 24;
uint8_t DMA_BUFFER_MEM_SECTION buffer[buffer_size]{};

volatile float drive0 = 0.0f;
volatile float drive1 = 0.0f;
volatile float drive2 = 0.0f;
volatile float threshold = 0.0f;
volatile float volume = 1.0f;
volatile uint8_t effect[3] = {0,0,0};

void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size) {
    for (size_t i = 0; i < size; i++) {
        float sound = in[0][i];

        if (effect[0] == true) {
            sound = in[0][i]*drive0/(1.0f+fabsf(in[0][i]*drive0));
        }

        if (effect[1] == true) {
            sound = std::max(-0.3f, std::min(0.3f, in[0][i]*drive1));
        }

        if (effect[2] == true) {
            float x = in[0][i]*drive2;
            if (x > threshold) {
                sound = threshold;
            }
            if (x < -threshold) {
                sound = -threshold;
            } else {
                sound = x;
            }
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

            drive0 = float(buffer[1])/100.0f;
            drive1 = float(buffer[9])/100.0f;
            drive2 = float(buffer[17])/100.0f;
            threshold = float(buffer[18]) / 100.0f;

            effect[0] = buffer[0];
            effect[1] = buffer[8];
            effect[2] = buffer[16];
            spiHandle.DmaReceive(buffer, buffer_size, nullptr, SpiDmaHandle, nullptr);
        }
    }
}