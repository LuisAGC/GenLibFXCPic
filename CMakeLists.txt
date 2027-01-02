cmake_minimum_required(VERSION 3.16)

project(GenLibFXCPic C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(GENLIB_MODULE_SOURCES
    PCD8544/pcd8544.c
    at_command_parser/at_command_parser.c
    at_command_parser/at_commands_example.c
    button/button.c
    clicker/clicker.c
    i2c_lcd_dma/i2c_lcd_dma.c
    keypad/keypad.c
    led/led.c
    millis/millis.c
)

add_library(genlibfxcpic STATIC ${GENLIB_MODULE_SOURCES})

target_include_directories(genlibfxcpic PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
