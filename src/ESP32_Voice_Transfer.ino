#include <Arduino.h>
#include <ESP_I2S.h>

// Microphone pins
#define MIC_BCLK 26
#define MIC_WS   25
#define MIC_DIN  33

// Amplifier pins
#define AMP_BCLK 14
#define AMP_LRC  27
#define AMP_DOUT 22

#define SAMPLE_RATE 16000
#define BUFFER_SIZE 256

// Adjust this value to control volume
// Start at 2.0, then try 3.0 or 4.0
#define MIC_GAIN 2.0f

I2SClass micI2S(I2S_NUM_0);
I2SClass ampI2S(I2S_NUM_1);

int32_t micBuffer[BUFFER_SIZE];
int16_t speakerBuffer[BUFFER_SIZE * 2];

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println("ESP32 LIVE VOICE PROJECT");

  // Microphone initialization
  micI2S.setPins(MIC_BCLK, MIC_WS, -1, MIC_DIN);

  if (!micI2S.begin(
        I2S_MODE_STD,
        SAMPLE_RATE,
        I2S_DATA_BIT_WIDTH_32BIT,
        I2S_SLOT_MODE_MONO,
        I2S_STD_SLOT_LEFT)) {

    Serial.println("Microphone initialization failed!");
    while (true) delay(1000);
  }

  Serial.println("Microphone initialized!");

  // Amplifier initialization
  ampI2S.setPins(AMP_BCLK, AMP_LRC, AMP_DOUT);

  if (!ampI2S.begin(
        I2S_MODE_STD,
        SAMPLE_RATE,
        I2S_DATA_BIT_WIDTH_16BIT,
        I2S_SLOT_MODE_STEREO)) {

    Serial.println("Amplifier initialization failed!");
    while (true) delay(1000);
  }

  Serial.println("Amplifier initialized!");
  Serial.println("Speak into microphone...");
}

void loop() {

  size_t bytesRead = micI2S.readBytes(
    (char*)micBuffer,
    sizeof(micBuffer)
  );

  if (bytesRead == 0) return;

  int sampleCount = bytesRead / sizeof(int32_t);

  for (int i = 0; i < sampleCount; i++) {

    // Convert microphone sample
    int32_t sample = micBuffer[i] >> 16;

    // Increase microphone signal
    float amplified = sample * MIC_GAIN;

    // Protect against digital clipping
    if (amplified > 32767.0f)
      amplified = 32767.0f;

    if (amplified < -32768.0f)
      amplified = -32768.0f;

    int16_t outputSample = (int16_t)amplified;

    // Mono to stereo
    speakerBuffer[2 * i] = outputSample;
    speakerBuffer[2 * i + 1] = outputSample;
  }

  size_t bytesToWrite =
    sampleCount * 2 * sizeof(int16_t);

  ampI2S.write(
    (uint8_t*)speakerBuffer,
    bytesToWrite
  );
}
