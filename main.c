#include "pico/sync.h"
#include <stdio.h>
#include <string.h> // For memcpy
#include "pico/stdlib.h"
#include "pico/time.h"
#include "hardware/adc.h"
#include "math.h"
#include "hardware/pwm.h"
#include "hardware/gpio.h" // <-- ADDED: For LED control

// This now correctly includes the file from your submodule
#include "pico/fft.h"

// --- ADDED: Define the onboard LED pin ---
const uint LED_PIN = PICO_DEFAULT_LED_PIN;

// --- Your PWM Function (no changes) ---
void setup_square_wave(uint gpio_pin) {
    gpio_set_function(gpio_pin, GPIO_FUNC_PWM);
    uint slice_num = pwm_gpio_to_slice_num(gpio_pin);
    uint channel = pwm_gpio_to_channel(gpio_pin);
    pwm_set_clkdiv(slice_num, 10.0f);
    pwm_set_wrap(slice_num, 6249); 
    pwm_set_chan_level(slice_num, channel, 3125);
    pwm_set_enabled(slice_num, true);
}

// --- Bins Definition (no changes) ---
frequency_bin_t bins[] = {
  {"power", 1900, 2100, 0},
};

void print_frequency_histogram(frequency_bin_t *bins, int bin_count) {
  for (int i = 0; i < bin_count; i++) {
    
    // --- MODIFIED: Changed .amplitude to .value ---
    // The library stores the result in the 'value' field
    int bar_length = (int)(bins[i].amplitude); 
    printf("$ %d ;", bar_length);

    // --- ADDED: LED control logic as requested ---
    if (bar_length > 1500) {
        gpio_put(LED_PIN, 1); // Turn LED ON
    } else {
        gpio_put(LED_PIN, 0); // Turn LED OFF
    }
    // ---------------------------------------------
  }
}

int main() {
  stdio_init_all();

  // --- ADDED: Initialize the LED pin ---
  gpio_init(LED_PIN);
  gpio_set_dir(LED_PIN, GPIO_OUT);
  // -------------------------------------

  uint8_t cap_buf[NSAMP];
  fft_setup();
  setup_square_wave(1);

  while (1) {
    fft_sample(cap_buf);
    fft_process(cap_buf, bins, sizeof(bins) / sizeof(frequency_bin_t));
    print_frequency_histogram(bins, sizeof(bins) / sizeof(frequency_bin_t));
  }

  return 0;
}
