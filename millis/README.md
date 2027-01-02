# Millis

Minimal Arduino-style millisecond counter for embedded C (C99+). The module exposes a global 32-bit uptime counter updated by a periodic call to `updateMillis()`.

## Features

- **Tiny API** - just `updateMillis()` and `millis()`
- **Zero dependencies** - plain C and `<stdint.h>`
- **Timer/ISR friendly** - designed to be called from a periodic interrupt
- **C++ compatible** - guarded with `extern "C"`

## Files

| File | Description |
|------|-------------|
| `millis.h` | Public function declarations |
| `millis.c` | Counter storage and implementation |

## API Reference

### `updateMillis()`

```c
void updateMillis(void);
```

Increments the internal millisecond counter by one tick.

Call this from a fixed-period timer callback or ISR. If the callback runs every 1 ms, then one call equals one millisecond.

---

### `millis()`

```c
uint32_t millis(void);
```

Returns the current counter value.

## Usage Example

```c
#include "millis/millis.h"

/* 1 ms timer ISR */
void Timer1ms_ISR(void)
{
    updateMillis();
}

void App_Task(void)
{
    uint32_t now = millis();
    (void)now;
}
```

## Overflow Behavior

The counter is `uint32_t`, so it wraps naturally after `4,294,967,295` ticks (about 49.7 days at 1 ms per tick).

## Requirements

- **C standard:** C99 or later
- **No heap allocation**
- **No OS dependencies**

## License

Licensed under the [Apache License, Version 2.0](../LICENSE).
