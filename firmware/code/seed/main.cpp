#include "daisy_seed.h"
#include <cmath>
#include <cstring>
#include <map>
#include "lib/Source/Effects/autowah.h"
#include "lib/Source/Effects/chorus.h"
#include "lib/Source/Effects/flanger.h"
#include "lib/Source/Effects/overdrive.h"
#include "lib/Source/Effects/tremolo.h"

using namespace daisy;

DaisySeed hardware;

const size_t buffer_size = 64;
uint8_t DMA_BUFFER_MEM_SECTION buffer[buffer_size]{};
std::map<std::string, std::map<std::string, uint8_t>> effects;

daisysp::Overdrive Overdrive;
daisysp::Chorus Chorus;
daisysp::Tremolo Tremolo;
daisysp::Flanger Flanger;
daisysp::Autowah Autowah;
float chorus_tone = 0.0f;

void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size) {
    for (size_t i = 0; i < size; i++) {
        float sample = in[0][i];

        if (effects["FUZZ"]["IsActive"]) {
            float fuzz = effects["FUZZ"]["fuzz"] / 100.0f;
            sample = fminf(fmaxf(sample * (1.0f + fuzz * 99.0f), -0.3f), 0.3f);
        }  // FUZZ
        if (effects["DISTORTION"]["IsActive"]) {
            float distortion = effects["DISTORTION"]["distortion"] / 100.0f;
            sample = tanhf(sample * (1.0f + distortion * 30.0f)) * 0.5f;
        }  // DISTORTION
        if (effects["OVERDRIVE"]["IsActive"]) {
            sample = Overdrive.Process(sample);
        }  // OVERDRIVE
        if (effects["VOLUME"]["IsActive"]) {
            sample = sample * (effects["VOLUME"]["volume"] / 100.0f);
        }  // VOLUME
        if (effects["CHORUS"]["IsActive"]) {
            float level = effects["CHORUS"]["level"] / 100.0f;
            float tone = effects["CHORUS"]["tone"] / 100.0f;
            float wet = Chorus.Process(sample);
            chorus_tone += (0.05f + 0.95f * tone) * (wet - chorus_tone);
            sample = sample * (1.0f - level) + chorus_tone * level;
        }  // CHORUS
        if (effects["TREMOLO"]["IsActive"]) {
            float level = effects["TREMOLO"]["level"] / 100.0f;
            sample = Tremolo.Process(sample) * level;
        }  // TREMOLO
        if (effects["FLANGER"]["IsActive"]) {
            sample = Flanger.Process(sample);
        }  // FLANGER
        if (effects["AUTOWAH"]["IsActive"]) {
            float sensitivity = 1.0f + effects["AUTOWAH"]["sensitivity"] / 100.0f * 9.0f;
            sample = Autowah.Process(sample * sensitivity) / sensitivity;
        }  // AUTOWAH

        out[0][i] = sample;
        out[1][i] = sample;
    }
}

volatile bool transfer_done = false;
void SpiDmaHandle(void* context, SpiHandle::Result result) {
    if (result == SpiHandle::Result::OK) {
        transfer_done = true;
    }
}

void readPacket() {
    effects["FUZZ"]["IsActive"] = buffer[0];
    effects["FUZZ"]["usesExpression"] = buffer[1];
    effects["FUZZ"]["fuzz"] = buffer[2];

    effects["DISTORTION"]["IsActive"] = buffer[8];
    effects["DISTORTION"]["usesExpression"] = buffer[9];
    effects["DISTORTION"]["distortion"] = buffer[10];

    effects["OVERDRIVE"]["IsActive"] = buffer[16];
    effects["OVERDRIVE"]["usesExpression"] = buffer[17];
    effects["OVERDRIVE"]["drive"] = buffer[18];

    effects["VOLUME"]["IsActive"] = buffer[24];
    effects["VOLUME"]["usesExpression"] = buffer[25];
    effects["VOLUME"]["volume"] = buffer[26];

    effects["CHORUS"]["IsActive"] = buffer[32];
    effects["CHORUS"]["usesExpression"] = buffer[33];
    effects["CHORUS"]["freq"] = buffer[34];
    effects["CHORUS"]["depth"] = buffer[35];
    effects["CHORUS"]["level"] = buffer[36];
    effects["CHORUS"]["tone"] = buffer[37];

    effects["TREMOLO"]["IsActive"] = buffer[40];
    effects["TREMOLO"]["usesExpression"] = buffer[41];
    effects["TREMOLO"]["freq"] = buffer[42];
    effects["TREMOLO"]["depth"] = buffer[43];
    effects["TREMOLO"]["level"] = buffer[44];
    effects["TREMOLO"]["wave"] = buffer[45];

    effects["FLANGER"]["IsActive"] = buffer[48];
    effects["FLANGER"]["usesExpression"] = buffer[49];
    effects["FLANGER"]["delay"] = buffer[50];
    effects["FLANGER"]["depth"] = buffer[51];
    effects["FLANGER"]["freq"] = buffer[52];
    effects["FLANGER"]["feedback"] = buffer[53];

    effects["AUTOWAH"]["IsActive"] = buffer[56];
    effects["AUTOWAH"]["usesExpression"] = buffer[57];
    effects["AUTOWAH"]["sensitivity"] = buffer[58];
}

void updateEffects() {
    // OVERDRIVE
    Overdrive.SetDrive(effects["OVERDRIVE"]["drive"] / 100.0f);

    // CHORUS
    Chorus.SetLfoFreq(effects["CHORUS"]["freq"] / 100.0f * 5.0f);
    Chorus.SetLfoDepth(effects["CHORUS"]["depth"] / 100.0f);

    // TREMOLO
    Tremolo.SetFreq(effects["TREMOLO"]["freq"] / 100.0f * 10.0f);
    Tremolo.SetDepth(effects["TREMOLO"]["depth"] / 100.0f);
    if (effects["TREMOLO"]["wave"] < 33) {
        Tremolo.SetWaveform(daisysp::Oscillator::WAVE_SIN);
    } else if (effects["TREMOLO"]["wave"] < 66) {
        Tremolo.SetWaveform(daisysp::Oscillator::WAVE_TRI);
    } else {
        Tremolo.SetWaveform(daisysp::Oscillator::WAVE_SQUARE);
    }

    // FLANGER
    Flanger.SetDelay(effects["FLANGER"]["delay"] / 100.0f); // przed SetLfoDepth
    Flanger.SetLfoDepth(effects["FLANGER"]["depth"] / 100.0f);
    Flanger.SetLfoFreq(effects["FLANGER"]["freq"] / 100.0f * 5.0f);
    Flanger.SetFeedback(effects["FLANGER"]["feedback"] / 100.0f);
}

int main()
{
    hardware.Configure();
    hardware.Init();
    float sample_rate = hardware.AudioSampleRate();
    Overdrive.Init();
    Chorus.Init(sample_rate);
    Tremolo.Init(sample_rate);
    Flanger.Init(sample_rate);
    Autowah.Init(sample_rate);
    Autowah.SetWah(1.0f);

    SpiHandle spiHandle;

    SpiHandle::Config conf;
    conf.mode = SpiHandle::Config::Mode::SLAVE;
    conf.periph = SpiHandle::Config::Peripheral::SPI_1;

    conf.pin_config.sclk = seed::D8;
    conf.pin_config.miso = seed::D9;
    conf.pin_config.nss = seed::D7;
    conf.pin_config.mosi = seed::D10;

    conf.direction = SpiHandle::Config::Direction::TWO_LINES;
    conf.nss = SpiHandle::Config::NSS::HARD_INPUT;

    spiHandle.Init(conf);

    memset(buffer, 0, buffer_size);
    readPacket();      // tworzy wszystkie klucze w mapie przed startem audio
    updateEffects();

    spiHandle.DmaReceive(buffer, buffer_size, nullptr, SpiDmaHandle, nullptr);

    hardware.StartAudio(AudioCallback);

    while (true) {
        if (transfer_done) {
            transfer_done = false;

            readPacket();
            updateEffects();

            spiHandle.DmaReceive(buffer, buffer_size, nullptr, SpiDmaHandle, nullptr);
        }
    }
}