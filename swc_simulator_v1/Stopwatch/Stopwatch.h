// Polling-based elapsed-time timer (no hardware timer interrupts).
// Call Update() on every loop() pass to accumulate elapsed time while
// running; HasElapsed()/HasElapsedMicros() then check that accumulator
// against a threshold. Used for things like "has this button been held
// long enough" or "is it time to check the encoder again".
//
// Vendored in-repo: not on the Arduino Library Manager index.
#ifndef SWC_SIMULATOR_STOPWATCH_H
#define SWC_SIMULATOR_STOPWATCH_H

#include <Arduino.h>

class Stopwatch
{
  public:
    Stopwatch();

    void Start();
    void Stop();
    void Reset();
    void Update();

    bool HasElapsed(uint32_t targetMs) const;
    bool HasElapsedMicros(uint32_t targetUs) const;

    uint32_t ElapsedTime() const;
    uint32_t ElapsedTimeMicros() const;

  private:
    uint32_t accumulatedMs;
    uint32_t accumulatedUs;
    uint32_t markMs;
    uint32_t markUs;
    bool running;
};

#endif
