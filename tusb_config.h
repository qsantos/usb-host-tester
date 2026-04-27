// device side
#define CFG_TUD_ENABLED          1
// enable CDC ACM for UART over USB
#define CFG_TUD_CDC              1
#define CFG_TUD_CDC_RX_BUFSIZE   64
#define CFG_TUD_CDC_TX_BUFSIZE   64
#define CFG_TUD_CDC_EP_BUFSIZE   64

// host side
#define CFG_TUH_ENABLED     1
#define CFG_TUH_RPI_PIO_USB 1
// enable HID (keyboard, mouse, gamepads, etc.)
// NOTE: with only one HID interface, we would not detect a device that exposes
// Mouse+Keyboard as a keyboard (only the mouse)
#define CFG_TUH_HID         4
