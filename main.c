#include <inttypes.h>
#include <string.h>

#include <pico/bootrom.h>
#include <pico/stdio/driver.h>
#include <pico/stdlib.h>
#include <tusb.h>

void usb_out_chars(const char *buf, int len) {
    if (!tud_cdc_connected()) {
        return;
    }
    int i = 0;
    while (i < len) {
        while (!tud_cdc_write_available()) {
            tud_cdc_write_flush();
            tud_task();
        }
        i += tud_cdc_write(buf + i, len - i);
    }
    tud_cdc_write_flush();
}

void usb_flush(void) {
    if (!tud_cdc_connected()) {
        return;
    }
    tud_cdc_write_flush();
}

stdio_driver_t usb_driver = {
    .out_chars = usb_out_chars,
    .out_flush = usb_flush,
    .in_chars  = NULL,
#if PICO_STDIO_ENABLE_CRLF_SUPPORT
    .crlf_enabled = PICO_STDIO_DEFAULT_CRLF
#endif
};

int main(void) {
    // enables Pico-SDK’s UART driver
    stdio_uart_init();
    // enable UART over USB (CDC ACM)
    stdio_set_driver_enabled(&usb_driver, true);

    // enable TinyUSB device stack (USB-C port, native)
    tud_init(0);
    // enable TinyUSB host stack (USB-A port, PIO)
    tuh_init(1);

    puts("Ready");
    while (1) {
        tud_task();
        tuh_task();
    }
}
