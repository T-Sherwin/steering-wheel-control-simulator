# swc_simulator

Simulates a car head unit's steering-wheel-control (SWC) button presses
from a physical rotary encoder + knob — a physical volume control for a
steering wheel that never had buttons on it.

## Why?

The aftermarket touchscreen head unit in question happily accepts
steering-wheel-control input, but the actual steering wheel it's paired
with has no buttons at all to send that input. Rather than reaching for
the touchscreen to change volume while driving, this device gives a
physical knob instead: aftermarket head units "learn" steering wheel
buttons by detecting a specific resistance value appear across a single
SWC input wire — each button on a factory-equipped wheel would connect a
different resistor into that line. This reproduces that same signal:
turning the knob pulses one of two N-channel MOSFETs (wired in place of
the volume-up/volume-down buttons), briefly connecting the head unit's
SWC line through the appropriate resistor, exactly as if a steering
wheel button had been pressed. A test pin puts the device into an
extended-hold mode, useful when first teaching the head unit's Android
SWC-learning app which resistance maps to which button.

`v2` additionally wires the encoder's built-in click switch to a third
MOSFET, sending a third SwC button press on click — currently mapped to
"mute" in the head unit, but reconfigurable to any function the head
unit's SwC-learning app supports.

## Versions

- **`swc_simulator_v1`** — the original: PJRC's `Encoder` library, single
  step per detent, simpler timing, volume up/down only.
- **`swc_simulator_v2`** — a refinement: swaps in the `RotaryEncoder`
  library (switchable back to `Encoder` via a `#define`), supports
  multi-step deltas per read (for encoders that report more than one
  tick per detent), retunes the MOSFET hold/read timing for a snappier
  response, and adds the click-to-mute button. This is the one to use
  unless you have a specific reason to prefer v1's simpler library.

## Wiring

- Rotary encoder → pins 2 (A) / 3 (B)
- MOSFET (decreasing/volume-down) → pin 5
- MOSFET (increasing/volume-up) → pin 10
- Test pin (ground to enter extended-hold configuration mode) → pin 12
  in v1, pin 4 in v2
- v2 only: encoder's click switch → pin 6, wired to GND (uses the
  internal pull-up)
- v2 only: MOSFET (mute) → pin 9

