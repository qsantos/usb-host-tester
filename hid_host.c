#include <tusb.h>

void tuh_hid_report_received_cb(uint8_t dev_addr, uint8_t instance, uint8_t const* report, uint16_t len) {
    uint8_t const itf_protocol = tuh_hid_interface_protocol(dev_addr, instance);
    if (itf_protocol == HID_ITF_PROTOCOL_KEYBOARD && len >= sizeof(hid_keyboard_report_t)) {
        puts("HID: Keyboard report");
    } else if (itf_protocol == HID_ITF_PROTOCOL_MOUSE) {
        puts("HID: Mouse report");
    } else {
        puts("HID: Generic report");
    }
    if (!tuh_hid_receive_report(dev_addr, instance)) {
        puts("Error: cannot request to receive report");
    }
}

void tuh_hid_mount_cb(uint8_t dev_addr, uint8_t instance, uint8_t const* desc_report, uint16_t desc_len) {
    uint8_t const itf_protocol = tuh_hid_interface_protocol(dev_addr, instance);
    if (itf_protocol == HID_ITF_PROTOCOL_NONE) {
        puts("HID: Report-protocol HID device");
    } else if (itf_protocol == HID_ITF_PROTOCOL_KEYBOARD) {
        puts("HID: Boot keyboard identified");
    } else if (itf_protocol == HID_ITF_PROTOCOL_MOUSE) {
        puts("HID: Boot mouse identified");
    } else {
        puts("HID: Unexpected interface protocol");
    }
    if (!tuh_hid_receive_report(dev_addr, instance)) {
        puts("HID: Error: cannot request to receive report");
    }
}

void tuh_hid_umount_cb(uint8_t dev_addr, uint8_t instance) {
    puts("HID: Device disconnected");
}

void tuh_mount_cb(uint8_t daddr) {
    puts("Device connected");
}

void tuh_umount_cb(uint8_t daddr) {
    puts("Device disconnected");
}
