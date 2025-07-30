cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(PICO_BOARD pico_w CACHE STRING "Board type")


include(${PICO_SDK_PATH}/pico_sdk_init.cmake)
#include(pico_sdk_init.cmake)

project(IMUDataLogger C CXX ASM)

pico_sdk_init()

# Adiciona o diretório onde a sua biblioteca FatFs_SPI está definida
add_subdirectory(external/FatFs_SPI)

# Define o executável principal do seu projeto
add_executable(${PROJECT_NAME}
    src/main.c
    src/mpu6050.c
    src/oledgfx.c
    src/ssd1306.c
    config/hw_config.c
    src/rgb_led.c
    src/mlt8530.c
    src/push_button.c
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    )

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/config
    )

# Vincula as bibliotecas necessárias ao executável principal
target_link_libraries(${PROJECT_NAME}
    FatFs_SPI
    hardware_i2c
    hardware_pwm
    hardware_timer
)

# Configura o stdio (Serial over USB e UART)
pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)

# Adiciona os outputs extra (UF2, HEX, BIN) para flashing fácil
pico_add_extra_outputs(${PROJECT_NAME})