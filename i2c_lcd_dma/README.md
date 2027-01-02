# I2C LCD DMA

Buffered 4-bit HD44780-over-PCF8574 style LCD command builder for embedded C (C99+). The module appends preformatted bus bytes into a global transmit buffer so firmware can send them over I2C/DMA.

## Features

- **Append-only command buffer** - queue LCD operations into `lcdBuffer`
- **4-bit transaction formatting** - handles nibble split and EN strobes
- **Helper APIs** - init, clear, cursor positioning, single char, and strings
- **No bus driver dependency** - application owns I2C transmission

## Files

| File | Description |
|------|-------------|
| `i2c_lcd_dma.h` | Public constants, globals, and append API |
| `i2c_lcd_dma.c` | Buffer-building implementation |

## Buffer Model

```c
extern uint8_t lcdBuffer[I2C_LCD_BUFFER_SIZE];
extern uint16_t lcdBufferIndex;
```

The module only appends bytes; it does not transmit or reset buffer ownership after transfer. Application code is responsible for:

- sending `lcdBuffer` contents over I2C/DMA
- clearing/recycling `lcdBufferIndex` at safe points
- preventing overflow (`I2C_LCD_BUFFER_SIZE` is 500)

## API Reference

### `LCD_Init()`

```c
void LCD_Init(void);
```

Appends LCD power-on/init sequence and finishes with `LCD_Clear()`.

### `LCD_AppendGoto()`

```c
void LCD_AppendGoto(uint8_t x, uint8_t y);
```

Appends DDRAM address command for row `x` and column `y`.

- `x` accepted as `0..3` (other values default to row 0 mapping)
- `y > 19` is clamped to `0`

### `LCD_AppendChar()`

```c
void LCD_AppendChar(char x);
```

Appends one data character transaction.

### `LCD_AppendString()`

```c
void LCD_AppendString(char *str);
```

Appends characters until NUL terminator.

### `LCD_Clear()`

```c
void LCD_Clear(void);
```

Appends clear command plus dummy delay bytes.

## Usage Example

```c
#include "i2c_lcd_dma/i2c_lcd_dma.h"

void LCD_BuildFrame(void)
{
    lcdBufferIndex = 0;
    LCD_Init();
    LCD_AppendGoto(0, 0);
    LCD_AppendString("Hello");
}

void LCD_SendFrame(void)
{
    /* Send lcdBuffer[0..lcdBufferIndex-1] via I2C DMA */
}
```

## Notes

- Several initialization and clear delays are represented by dummy backlight bytes in the buffer.
- This module assumes a compatible I2C expander/LCD wiring model used by the command constants in `i2c_lcd_dma.h`.

## Requirements

- **C standard:** C99 or later
- **No heap allocation**
- **No OS dependencies**
- Application-provided I2C/DMA transport

## License

Licensed under the [Apache License, Version 2.0](../LICENSE).
