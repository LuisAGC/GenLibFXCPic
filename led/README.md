# LED

Event-driven LED state machine for embedded C (C99+). The module supports ON/OFF/TOGGLE commands and finite or indefinite pulsing using ticker-driven timing.

## Features

- **Explicit external events** - `LED_ON`, `LED_OFF`, `LED_TOGGLE`, `LED_PULSE`
- **Pulse sequencing** - configurable high/low durations in ticks
- **Finite or infinite pulses** - use `LED_PULSE_FOREVER` for continuous blinking
- **Hardware-agnostic** - physical pin update delegated through callback
- **C++ compatible** - guarded with `extern "C"`

## Files

| File | Description |
|------|-------------|
| `led.h` | Public state-machine types and function declarations |
| `led.c` | State-machine implementation |

## Data Model

`Led` has no init helper; initialize all relevant fields before first use:

- `currentStateFn` (start with `Led_Idle`)
- `ledChangeCallbackFn` (required hardware writer)
- `pulseHighDurationTicks`
- `pulseLowDurationTicks`
- `pulsesAmount` (`LED_PULSE_FOREVER` or nonnegative count)
- `currentTicks = 0`
- `currentPulses = 0`
- `ledLastPhyState` (initial physical state)

## API Reference

### `Led_Ticker()`

```c
void Led_Ticker(Led *me, LedExternalEvent Event);
```

Drives the FSM one tick. Pass one external event per call:

- `LED_NO_EVENT` to keep current behavior running
- control events (`LED_ON`, `LED_OFF`, `LED_TOGGLE`, `LED_PULSE`) to request transitions

## State Behavior

| State | Behavior |
|-------|----------|
| `Led_Idle` | Waits for control event |
| `Led_On` | Writes physical ON, stores last state, returns to idle |
| `Led_Off` | Writes physical OFF, stores last state, returns to idle |
| `Led_Pulse_High` | Drives ON and counts `pulseHighDurationTicks` |
| `Led_Pulse_Low` | Drives OFF and counts `pulseLowDurationTicks` |

Pulse completion rule:

- if `pulsesAmount >= 0` and `currentPulses >= pulsesAmount`, pulse mode exits
- the final state returns to the pre-pulse remembered state (`ledLastPhyState`)

## Usage Example

```c
#include "led/led.h"

static void LedWrite(bool on)
{
    GPIO_WritePin(LED_PIN, on);
}

static Led led = {
    .currentStateFn = Led_Idle,
    .ledChangeCallbackFn = LedWrite,
    .currentTicks = 0,
    .pulseHighDurationTicks = 50,
    .pulseLowDurationTicks = 50,
    .pulsesAmount = LED_PULSE_FOREVER,
    .currentPulses = 0,
    .ledLastPhyState = false
};

void Timer1ms_ISR(void)
{
    Led_Ticker(&led, LED_NO_EVENT);
}

void StartBlinking(void)
{
    Led_Ticker(&led, LED_PULSE);
}
```

## Timing Notes

Durations are in ticks (calls to `Led_Ticker` with `LED_NO_EVENT` while pulsing). At 1 ms ticker rate:

- `pulseHighDurationTicks = 50` -> 50 ms ON
- `pulseLowDurationTicks = 50` -> 50 ms OFF

## Requirements

- **C standard:** C99 or later
- **No heap allocation**
- **No OS dependencies**

## License

Licensed under the [Apache License, Version 2.0](../LICENSE).
