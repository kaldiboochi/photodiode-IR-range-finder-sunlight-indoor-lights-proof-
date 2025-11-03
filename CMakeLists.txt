cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)
include(pico_extras_import.cmake)

# Define the project
project(pico_fft_project C CXX ASM)
pico_sdk_init()

# --- THE FIX ---
# Add the pico_fft library (which is now in a subfolder)
# This finds its own dependencies (like kiss_fft)
add_subdirectory(pico_fft)
# ---------------

# Define your main executable
add_executable(pico_fft_project
    main.c
)

# Link all the libraries
target_link_libraries(pico_fft_project
    pico_stdlib
    hardware_adc
    hardware_pwm
    hardware_dma  # The new library uses DMA
    m
    
    # --- THE FIX ---
    # Link the pico_fft library by its name
    pico_fft
    # ---------------
)

# Standard stdio setup
pico_enable_stdio_usb(pico_fft_project 1)
pico_enable_stdio_uart(pico_fft_project 0)
pico_add_extra_outputs(pico_fft_project)
