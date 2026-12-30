#include "usbctrl.h"

#include <string.h>

#include "legacyctrl.h"
#include "leddrv.h"

/* A next-gen command over USB is split into packets of up to 64 bytes:
 * "live", length of the command, offset of this part, part of the command */
#define HEADER_LEN   (6)
#define CMD_MAX_LEN  (1 + LED_COLS * 2)
#define QUEUE_LEN    (4) // one slot always stays free

#define barrier() __asm__ volatile("" ::: "memory")

static struct {
	uint8_t len;
	uint8_t val[CMD_MAX_LEN];
} queue[QUEUE_LEN];

// The interrupt only writes head, the main loop only writes tail
static volatile uint8_t head, tail;

static void rx_part(uint8_t *buf, uint16_t len)
{
	static uint8_t received;

	uint8_t total = buf[4];
	uint8_t offset = buf[5];
	if (offset == 0)
		received = 0;

	uint8_t next = (head + 1) % QUEUE_LEN;
	if (total == 0 || total > CMD_MAX_LEN || offset != received
				|| offset >= total || next == tail) {
		received = 0;
		return;
	}

	uint16_t part = len - HEADER_LEN;
	if (part > total - offset)
		part = total - offset;
	memcpy(&queue[head].val[offset], &buf[HEADER_LEN], part);
	received += part;

	if (received == total) {
		queue[head].len = total;
		received = 0;
		barrier();
		head = next;
	}
}

int usbctrl_rx(uint8_t *buf, uint16_t len)
{
	// The bitmap of an upload may contain anything, also the header
	if (!legacy_usb_is_receiving() && len > HEADER_LEN
				&& !memcmp(buf, "live", 4)) {
		rx_part(buf, len);
		return 0;
	}
	return legacy_usb_rx(buf, len);
}

int usbctrl_pending()
{
	return head != tail;
}

void usbctrl_poll()
{
	while (usbctrl_pending()) {
		barrier();
		usb_command(queue[tail].val, queue[tail].len);
		barrier();
		tail = (tail + 1) % QUEUE_LEN;
	}
}
