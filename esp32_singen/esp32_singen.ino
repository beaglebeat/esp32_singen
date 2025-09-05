#include <Arduino.h>
#include <math.h>

const int dacPin = 25;          // use either GPIO25 or GPIO26
const int tableSize = 256;      // lookup table to make sine wave
uint8_t sineTable[tableSize];   // it's only an 8bit DAC
volatile int indexPos = 0;

const float fSine = 1.0;          // set frequency (1.0 = 1 Hz)
const float sampleRate = 256.0;   // 256 samples per cycle
hw_timer_t * timer = NULL;

// use timer ISR
void IRAM_ATTR onTimer() {
  dacWrite(dacPin, sineTable[indexPos]);
  indexPos = (indexPos + 1) % tableSize;
}

void setup() {
// scale sine to table
  for (int i = 0; i < tableSize; i++) {
    float theta = 2.0f * M_PI * i / tableSize;
    float s = (sinf(theta) + 1.0f) * 0.5f;   // 0..1
    sineTable[i] = (uint8_t)(s * 255.0f);
  }

  // hw timer triggers at defined sample rate:
  timer = timerBegin(0, 80, true); // use timer 0, prescaler 80 == 1 tick = 1 µs
  int interval_us = (int)(1e6 / sampleRate); // microseconds
  timerAttachInterrupt(timer, &onTimer, true);
  timerAlarmWrite(timer, interval_us, true);
  timerAlarmEnable(timer);
}

void loop() {
  // loop is empty, this is entirely interrupt driven
}
