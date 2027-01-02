# Keypad

A lightweight, portable keypad debouncing driver for embedded C (C99+) based on a function-pointer finite state machine (FSM). The module reads a user-supplied hardware state function and reports each stable, nonzero key press through a callback.

## Features

- **Function-pointer FSM** - idle, debounce, stable-press, and reset states
- **Hardware-agnostic** - physical key state read through a caller-supplied function
- **Configurable debounce** - stabilization time expressed in ticker calls
- **One callback per stable press** - a key is reported once, then must be released and detected again
- **C++ compatible** - guarded with `extern "C"`

## Files

| File | Description |
|------|-------------|
| `keypad.h` | Public types, instance fields, and function declarations |
| `keypad.c` | FSM implementation |

## Physical-State Contract

The configured `getKeypadPhysicalStateFn` callback must return:

- `0` when no key is pressed
- A nonzero `KEYPAD_TYPE` value that identifies the currently pressed key

The library is hardware-agnostic and does not map row/column pins to key values. The callback or application hardware adapter is responsible for scanning or decoding the keypad.

If more than one key is active, `getKeypadPhysicalStateFn` should apply its own row/column arbitration policy and return one key identifier. The debounce logic tracks that identifier as a single candidate until the key is released or the candidate changes.

## API Reference

### `Keypad_Ticker()`

```c
void Keypad_Ticker(Keypad *me);
```

Drives the keypad FSM one tick forward. Call it periodically at a fixed interval, such as from a timer ISR or periodic task.

The ticker has no `Keypad_Init()` helper. Initialize the `Keypad` instance directly before the first ticker call.

`Keypad_Ticker()` invokes `me->currentStateFn(me)`. The remaining public state-handler declarations are internal implementation details and must not be called by application code.

---

### Required Instance Fields

```c
typedef struct KeypadStruct {
    KeypadStateFn currentStateFn;
    KeypadPhyStateFn getKeypadPhysicalStateFn;
    KeyPressFn keyPressCallbackFn;
    KEYPAD_TYPE lastKeyPressed;
    uint16_t currentTicks;
    uint16_t stabilizationTicks;
} Keypad;
```

| Field | Purpose |
|-------|---------|
| `getKeypadPhysicalStateFn` | Required hardware read callback |
| `keyPressCallbackFn` | Required callback invoked once for a stable key |
| `stabilizationTicks` | Number of stable ticker calls required before reporting |
| `currentStateFn` | Internal state handler; initialize to `Keypad_Idle` |
| `lastKeyPressed` | Internal key candidate; initialize to `0` |
| `currentTicks` | Internal debounce counter; initialize to `0` |

`Keypad_Idle` is implemented in `keypad.c` but is not currently forward-declared in `keypad.h`. Include `keypad.c` in the project normally and initialize `currentStateFn` directly as shown below.

## FSM States

```text
IDLE
  |
  | nonzero key read
  v
PRESSED_UNSTABLE ---- candidate changes / 0 --> IDLE
  |
  | currentTicks > stabilizationTicks
  v
PRESSED_STABLE
  |
  | keyPressCallback(key)
  v
RESET
  |
  | physical state becomes 0
  v
IDLE
```

| State | Description |
|-------|-------------|
| `Keypad_Idle` | Waits for a nonzero physical key value |
| `Keypad_Pressed_Unstable` | Debounces the first candidate; rejects it if the value changes or becomes zero |
| `Keypad_Pressed_Stable` | Calls `keyPressCallbackFn` once and enters reset |
| `Keypad_Reset` | Waits for all keys to be released before re-arming the idle state |

## Callback Firing Condition

`keyPressCallbackFn` fires in `Keypad_Pressed_Stable` after the same nonzero key identifier is observed for more ticker calls than `stabilizationTicks`.

The callback receives the `lastKeyPressed` key identifier and does not receive a release event. Release is handled internally: the keypad cannot report another key until the physical read returns `0` and `Keypad_Reset` returns the FSM to `Keypad_Idle`.

Holding the key continuously after callback delivery does not cause repeated callbacks.

## Usage Example

```c
#include "keypad/keypad.h"

/* 1. Provide a hardware read function */
static KEYPAD_TYPE ReadKeypad(void)
{
    if (GPIO_ReadPin(K1_PIN)) return '1';
    if (GPIO_ReadPin(K2_PIN)) return '2';
    if (GPIO_ReadPin(K3_PIN)) return '3';
    return 0;
}

/* 2. Provide a stable-key callback */
static void OnKeyPress(KEYPAD_TYPE key)
{
    /* handle key */
}

/* 3. Declare and initialize a static instance */
static Keypad keypad;

void App_Init(void)
{
    keypad.currentStateFn              = Keypad_Idle;
    keypad.getKeypadPhysicalStateFn    = ReadKeypad;
    keypad.keyPressCallbackFn          = OnKeyPress;
    keypad.lastKeyPressed              = 0;
    keypad.currentTicks                = 0;
    keypad.stabilizationTicks          = 20; /* 20 ms at a 1 ms ticker */
}

/* 4. Call Keypad_Ticker() from a periodic 1 ms task or timer ISR */
void Timer1ms_ISR(void)
{
    Keypad_Ticker(&keypad);
}
```

In this example, characters are values from the application hardware reader. They do not need to be numeric; any nonzero `KEYPAD_TYPE` value can serve as a key identifier.

## Timing Notes

All timing is expressed in **ticks**, not milliseconds. The actual duration depends on the ticker interval:

| `Keypad_Ticker()` period | `stabilizationTicks = 20` |
|--------------------------|---------------------------|
| 1 ms | 20 ms debounce |
| 5 ms | 100 ms debounce |

The unstable-state threshold is a strict greater-than check in the current implementation:

```c
if (me->currentTicks > me->stabilizationTicks)
```

Use at least `1` for a basic debounce. With a 1 ms ticker and `stabilizationTicks = 20`, the key becomes stable after more than 20 ticker calls, assuming the candidate remains unchanged.

## Keypad Type

The default key identifier type is `uint8_t`:

```c
#ifndef KEYPAD_TYPE
#define KEYPAD_TYPE uint8_t
#endif
```

Define `KEYPAD_TYPE` before including `keypad.h` if a wider or custom type is needed:

```c
#define KEYPAD_TYPE uint16_t
#include "keypad/keypad.h"
```

## Requirements

- **C standard:** C99 or later (`<stdbool.h>`, `<stdint.h>`)
- **No dynamic memory allocation** - instances should have static or global storage
- **No OS dependencies** - suitable for bare-metal environments
- Application code must initialize the instance and call `Keypad_Ticker()` periodically

## License

Licensed under the [Apache License, Version 2.0](../LICENSE).
