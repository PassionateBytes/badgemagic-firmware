#ifndef __NG_CTRL_H__
#define __NG_CTRL_H__

#include <stdint.h>

// enum NG_STATUS {
	
// };

// Command codes that are also handled outside of cmd_lut
#define NG_STREAMING_SETTING  (0x02)
#define NG_STREAM_BITMAP      (0x03)

uint8_t next_packet(uint8_t *val, uint16_t len);
uint8_t power_setting(uint8_t *val, uint16_t len);
uint8_t ble_setting(uint8_t *val, uint16_t len);
uint8_t streaming_setting(uint8_t *val, uint16_t len);
uint8_t stream_bitmap(uint8_t *val, uint16_t len);
uint8_t flash_splash_screen(uint8_t *val, uint16_t len);

extern const uint8_t (*cmd_lut[])(uint8_t *val, uint16_t len);
uint8_t ng_parse(uint8_t *val, uint16_t len);
int ng_run(uint8_t *val, uint16_t len, uint8_t *ret);

#endif /* __NG_CTRL_H__ */
