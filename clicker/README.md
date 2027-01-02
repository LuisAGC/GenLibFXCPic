# Clicker

Single-, double-, and triple-click recognizer for embedded C (C99+). The module is an event-driven finite state machine that classifies click sequences using a configurable inter-click tolerance window.

## Features

- **Sequence recognition** - single, double, and triple click callbacks
- **Ticker-based timing** - tolerance window expressed in ticks
- **Hardware-agnostic** - click detection is provided as external events
- **C++ compatible** - guarded with `extern "C"`

## Files

| File | Description |
|------|-------------|
| `clicker.h` | Public FSM types and declarations |
| `clicker.c` | FSM implementation |

## External Events

| Event | Meaning |
|------|---------|
| `CLICK_EVENT` | A new physical click edge/event occurred |
| `CLICK_TICK_EVENT` | No new click; advance timing |

## Data Model

Initialize before first use:

- `currentStateFn = Clicker_Idle`
- `singleClickCallback`, `doubleClickCallback`, `tripleClickCallback`
- `toleranceTicks` (inter-click timeout)
- `currentTicks = 0`

## API Reference

### `Clicker_Ticker()`

```c
void Clicker_Ticker(Clicker *me, ClickerExternalEvent event);
```

Runs one FSM step with the provided event.

## FSM Summary

```text
IDLE --CLICK_EVENT--> SINGLE
SINGLE --CLICK_EVENT--> DOUBLE
DOUBLE --CLICK_EVENT--> TRIPLE

SINGLE --timeout--> singleClickCallback + IDLE
DOUBLE --timeout--> doubleClickCallback + IDLE
TRIPLE --timeout--> tripleClickCallback + IDLE
```

Timeout condition in implementation is strict:

```c
if (me->currentTicks > me->toleranceTicks)
```

## Usage Example

```c
#include "clicker/clicker.h"

static void OnSingle(void) { /* ... */ }
static void OnDouble(void) { /* ... */ }
static void OnTriple(void) { /* ... */ }

static Clicker clicker = {
    .currentStateFn = Clicker_Idle,
    .singleClickCallback = OnSingle,
    .doubleClickCallback = OnDouble,
    .tripleClickCallback = OnTriple,
    .currentTicks = 0,
    .toleranceTicks = 200
};

void Timer1ms_ISR(void)
{
    Clicker_Ticker(&clicker, CLICK_TICK_EVENT);
}

void ButtonPressedISR(void)
{
    Clicker_Ticker(&clicker, CLICK_EVENT);
}
```

## Timing Notes

At 1 ms ticker rate, `toleranceTicks = 200` gives a little over 200 ms to receive the next click in a sequence.

## Requirements

- **C standard:** C99 or later
- **No heap allocation**
- **No OS dependencies**

## License

Licensed under the [Apache License, Version 2.0](../LICENSE).
