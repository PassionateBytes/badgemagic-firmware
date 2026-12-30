#ifndef __USBCTRL_H__
#define __USBCTRL_H__

#include <stdint.h>

/* Receives everything that is sent to the badge over USB. Runs in the USB
 * interrupt. */
int usbctrl_rx(uint8_t *buf, uint16_t len);

/* Non-zero when a command waits for usbctrl_poll() */
int usbctrl_pending();

/* Runs the received commands. To be called from the main loop. */
void usbctrl_poll();

/* Implemented in main.c */
void usb_command(uint8_t *val, uint16_t len);

#endif /* __USBCTRL_H__ */
