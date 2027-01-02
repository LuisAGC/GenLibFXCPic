# GenLibFXCPic

GenLibFXCPic is a collection of reusable embedded C modules for PIC and other bare-metal C projects. The modules use public headers, callback-based hardware adaptation, and periodic ticker functions to keep application logic independent from a specific MCU or framework.

## Modules

| Module | Description |
|---|---|
| [`millis/`](millis/) | Arduino-style 32-bit millisecond counter driven by `updateMillis()` from a periodic timer. See the [millis module README](millis/README.md) |
| [`button/`](button/) | Debounced button state machine with short-press, long-press, and release callbacks. See the [button module README](button/README.md) |
| [`led/`](led/) | LED state machine supporting on, off, toggle, and finite or indefinite pulse events. See the [led module README](led/README.md) |
| [`clicker/`](clicker/) | Single-, double-, and triple-click recognition state machine. See the [clicker module README](clicker/README.md) |
| [`keypad/`](keypad/) | Debounced keypad scanner that reports the physical key through a callback. See the [keypad module README](keypad/README.md) |
| [`at_command_parser/`](at_command_parser/) | Character-by-character parser for commands, modifiers, and numeric data. See the [at_command_parser module README](at_command_parser/README.md) |
| [`i2c_lcd_dma/`](i2c_lcd_dma/) | Buffered I2C 4-bit LCD API that accumulates characters and commands for the target firmware to send. See the [i2c_lcd_dma module README](i2c_lcd_dma/README.md) |
| [`PCD8544/`](PCD8544/) | PCD8544/Nokia 5110 display driver with user-provided SPI, GPIO, reset, and chip-select functions. See the [PCD8544 module README](PCD8544/README.md) |

## Integrating a Module

Include the module's public header in application code and compile its matching `.c` implementation with the firmware project. For example:

```c
#include "button/button.h"

static bool ReadButton(void)
{
    return GPIO_ReadButton();
}

static void OnShortPress(void) { /* handle short press */ }

static Button button;

void App_Init(void)
{
    const ButtonConfig config = {
        .getPhysicalState = ReadButton,
        .onShortPress = OnShortPress,
        .stabilizationTicks = 20,
        .longPressTicks = 1000,
    };
    Button_Init(&button, &config);
}
```

Hardware-facing modules receive hardware access through callbacks or externally implemented functions. Supply your MCU-specific GPIO, SPI, I2C, timer, or interrupt code when initializing or configuring the module.

Ticker and timing parameters are generally expressed in ticks. A tick is one call to the module's periodic function, so a `1 ms` timer can pass the following number of ticks:

```c
static Button button;

void Timer1ms_ISR(void)
{
    Button_Tick(&button);
}
```

Configure the timer and module separately: for example, a `20`-tick stabilization period is `20 ms` when `Button_Tick()` runs every `1 ms`, but `100 ms` when it runs every `5 ms`.

## Build

The repository now includes optional local build definitions for host-side compilation and validation:

- **CMake** (`CMakeLists.txt`):
  - Configure: `cmake -S . -B build`
  - Build: `cmake --build build`
- **Make** (`Makefile`):
  - Build: `make`
  - Clean: `make clean`

These builds produce a static library (`libgenlibfxcpic.a`) and compile all module sources.

## Repository Conventions

- Modules are generally small, self-contained C units with C++ guards.
- Most state machines are intended to be called periodically from a timer task or interrupt service routine.
- Heap allocation is not assumed by the library at repository level.
- An RTOS is not required; application timer callbacks or tasks supply the module heartbeat.
- Host-side CMake and Make builds are provided for local validation, while module integration in firmware projects remains source-based.

## License

Licensed under the [Apache License, Version 2.0](LICENSE).
