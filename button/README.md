# Button

A lightweight, portable button driver for embedded C (C99+) based on an enum-driven finite state machine (FSM). The module handles debouncing, short-press detection, long-press detection, and release notification through user-supplied callbacks.

## Features

- **Enum-based FSM** — four clearly defined states; no function-pointer indirection
- **Hardware-agnostic** — physical state read via a caller-supplied function pointer
- **Configurable timing** — debounce window and long-press threshold expressed in ticks
- **Saturating tick counter** — stops at `UINT16_MAX` instead of wrapping around
- **Null-safe API** — `Button_Init()` and `Button_Tick()` silently ignore `NULL` pointers
- **C++ compatible** — guarded with `extern "C"`

## Files

| File | Description |
|------|-------------|
| `button.h` | Public API: types, structs, and function declarations |
| `button.c` | Implementation |

## API Reference

### `Button_Init()`

```c
void Button_Init(Button *me, const ButtonConfig *config);
```

Initialises a `Button` instance from a `ButtonConfig`. Must be called before `Button_Tick()`. Safe to call on an already-running instance — resets the FSM to `IDLE` without firing any callbacks.

Returns without effect if `me`, `config`, or `config->getPhysicalState` is `NULL`.

---

### `Button_Tick()`

```c
void Button_Tick(Button *me);
```

Drives the FSM one tick forward. Call this at a fixed interval (e.g. from a 1 ms timer ISR or periodic task). The interval determines the time base for `stabilizationTicks` and `longPressTicks`.

---

### `Button_ForceReset()`

```c
void Button_ForceReset(Button *me);
```

Forces the FSM back to `IDLE` immediately, without firing any callbacks. Useful for power-save wake-up or module re-initialisation.

## Configuration

Fill a `ButtonConfig` and pass it to `Button_Init()`:

```c
typedef struct {
    ButtonPhyStateFn getPhysicalState;  /* Required: returns true when pressed */
    ButtonCallbackFn onShortPress;      /* Called on short press  (may be NULL) */
    ButtonCallbackFn onLongPress;       /* Called on long press   (may be NULL) */
    ButtonCallbackFn onRelease;         /* Called on release      (may be NULL) */
    uint16_t stabilizationTicks;        /* Debounce window length               */
    uint16_t longPressTicks;            /* Hold duration for a long press        */
} ButtonConfig;
```

- `getPhysicalState` — must return `true` when the button is physically pressed (active-high convention).
- Unused callbacks may be set to `NULL`.
- All pointer members must remain valid for the lifetime of the `Button` instance.

## FSM States

```
IDLE  ─── press ──►  DEBOUNCE_PRESS
             │                │
             │         bounce │  ticks >= stabilizationTicks
             │           ▼    ▼
             │          IDLE  PRESSED
             │                 │        │
             │        release  │  ticks >= longPressTicks
             │           ▼     ▼
             │       (short)  (long)
             │        WAIT_RELEASE ◄─────┘
             │                │
             └── release ─────┘
                     ▼
                    IDLE
```

| State | Description |
|-------|-------------|
| `BUTTON_STATE_IDLE` | Waiting for an initial press |
| `BUTTON_STATE_DEBOUNCE_PRESS` | Debouncing — counting stable ticks after first press |
| `BUTTON_STATE_PRESSED` | Stable press confirmed — counting hold time |
| `BUTTON_STATE_WAIT_RELEASE` | Event fired — waiting for physical release before re-arming |

## Callback Firing Conditions

| Callback | When it fires |
|----------|---------------|
| `onShortPress` | Button released while in `PRESSED` state before `longPressTicks` is reached |
| `onLongPress` | Hold time reaches `longPressTicks` while still pressed |
| `onRelease` | Physical release detected from `WAIT_RELEASE` state (fires after both short and long press) |

## Usage Example

```c
#include "button.h"

/* 1. Provide a hardware read function */
static bool MyButton_Read(void) { return GPIO_ReadPin(BTN_PIN); }

/* 2. Provide callback implementations */
static void OnShortPress(void) { /* handle short press */ }
static void OnLongPress(void)  { /* handle long press  */ }
static void OnRelease(void)    { /* handle release     */ }

/* 3. Declare a static instance */
static Button btn;

void App_Init(void)
{
    const ButtonConfig cfg = {
        .getPhysicalState   = MyButton_Read,
        .onShortPress       = OnShortPress,
        .onLongPress        = OnLongPress,
        .onRelease          = OnRelease,
        .stabilizationTicks = 20,   /* 20 ms debounce  at 1 ms/tick */
        .longPressTicks     = 1000, /* 1 s  long press at 1 ms/tick */
    };
    Button_Init(&btn, &cfg);
}

/* 4. Call Button_Tick() from a 1 ms timer ISR or periodic task */
void Timer1ms_ISR(void)
{
    Button_Tick(&btn);
}
```

## Timing Notes

All timing is expressed in **ticks**, not milliseconds. The actual duration depends on the rate at which `Button_Tick()` is called:

| `Button_Tick()` period | `stabilizationTicks = 20` | `longPressTicks = 1000` |
|------------------------|--------------------------|------------------------|
| 1 ms | 20 ms debounce | 1 s long press |
| 5 ms | 100 ms debounce | 5 s long press |

The tick counter saturates at `UINT16_MAX` (65 535), so a button held indefinitely will not wrap and re-trigger.

## Requirements

- **C standard:** C99 or later (`<stdbool.h>`, `<stdint.h>`)
- **No dynamic memory allocation** — instances should have `static` or global storage duration
- **No OS dependencies** — suitable for bare-metal environments

## License

Licensed under the [Apache License, Version 2.0](../LICENSE).
