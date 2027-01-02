# PCD8544

Nokia 5110 / PCD8544 LCD driver for embedded C (C99+). The module provides command/data helpers and requires user-implemented low-level SPI and control-pin routines.

## Features

- **Simple high-level API** - init, clear, address, single-byte and buffer writes
- **Hardware abstraction** - bus/control operations provided by application
- **Display-safe addressing** - `x` and `y` values wrapped to valid display ranges
- **C++ compatible** - guarded with `extern "C"`

## Files

| File | Description |
|------|-------------|
| `pcd8544.h` | Public API and required low-level function declarations |
| `pcd8544.c` | Driver implementation |

## Required Low-Level Hooks

Application code must implement:

```c
void PCD8544_SPI_SendBuffer(uint8_t *buffer, uint16_t size);
void PCD8544_DC_Command(void);
void PCD8544_DC_Data(void);
void PCD8544_ChipEnable(void);
void PCD8544_ChipDisable(void);
void PCD8544_Reset(void);
```

Pin convention used by comments in the header:

- command mode: DC low
- data mode: DC high
- chip enable: active low
- chip disable: high
- reset pulse: high -> low -> high

## API Reference

### `PCD8544_Init()`

```c
void PCD8544_Init(void);
```

Performs reset, configures extended/basic command modes, clears the display, and sets normal display mode.

### `PCD8544_ClearScreen()`

```c
void PCD8544_ClearScreen(void);
```

Writes `0x00` to all `PCD8544_SCREEN_BYTES` (504) bytes.

### `PCD8544_SetAddress()`

```c
void PCD8544_SetAddress(uint8_t x, uint8_t y);
```

Sets RAM cursor address:

- `x` wrapped with `% 84`
- `y` wrapped with `% 6`

### `PCD8544_SendCommand()`

```c
void PCD8544_SendCommand(uint8_t command);
```

Sends one command byte.

### `PCD8544_SendData()`

```c
void PCD8544_SendData(uint8_t data);
```

Sends one data byte.

### `PCD8544_SendDataBuffer()`

```c
void PCD8544_SendDataBuffer(uint8_t *buffer, uint16_t size);
```

Sends a data buffer in one SPI transfer call.

## Usage Example

```c
#include "PCD8544/pcd8544.h"

void Display_Init(void)
{
    PCD8544_Init();
    PCD8544_SetAddress(0, 0);
    PCD8544_SendData(0xFF);
}
```

## Requirements

- **C standard:** C99 or later
- **No heap allocation**
- **No OS dependencies**
- Application-provided SPI and GPIO routines

## License

Licensed under the [Apache License, Version 2.0](../LICENSE).
