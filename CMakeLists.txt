cmake_minimum_required(VERSION 3.12)

# Initialize the SDK
include(pico_sdk_import.cmake)
include(${PICO_EXTRAS_PATH}/external/pico_extras_import.cmake)
project(pico_examples C CXX ASM)
if (PICO_SDK_VERSION_STRING VERSION_LESS "2.2.0")
    message(FATAL_ERROR "Raspberry Pi Pico SDK version 2.2.0 (or later) required. Your version is ${PICO_SDK_VERSION_STRING}")
endif()
pico_sdk_init()

# USB host (PIO)
add_compile_definitions(PIO_USB_DP_PIN_DEFAULT=12)

add_executable(main main.c usb_descriptors.c hid_host.c)
target_link_libraries(main pico_stdlib tinyusb_device tinyusb_host tinyusb_pico_pio_usb)

# Make sure TinyUSB can find tusb_config.h
target_include_directories(main PUBLIC ${CMAKE_CURRENT_LIST_DIR})

pico_add_extra_outputs(main)
