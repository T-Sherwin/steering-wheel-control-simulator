#include "Stopwatch.h"

Stopwatch::Stopwatch()
  : accumulatedMs(0)
  , accumulatedUs(0)
  , markMs(0)
  , markUs(0)
  , running(false)
{
}

void Stopwatch::Start()
{
  running = true;
  markMs = millis();
  markUs = micros();
}

void Stopwatch::Stop()
{
  running = false;
}

void Stopwatch::Reset()
{
  accumulatedMs = 0;
  accumulatedUs = 0;
  Start();
}

void Stopwatch::Update()
{
  if (!running)
  {
    return;
  }

  uint32_t nowMs = millis();
  accumulatedMs += (nowMs - markMs);
  markMs = nowMs;

  uint32_t nowUs = micros();
  accumulatedUs += (nowUs - markUs);
  markUs = nowUs;
}

bool Stopwatch::HasElapsed(uint32_t targetMs) const
{
  return accumulatedMs >= targetMs;
}

bool Stopwatch::HasElapsedMicros(uint32_t targetUs) const
{
  return accumulatedUs >= targetUs;
}

uint32_t Stopwatch::ElapsedTime() const
{
  return accumulatedMs;
}

uint32_t Stopwatch::ElapsedTimeMicros() const
{
  return accumulatedUs;
}
