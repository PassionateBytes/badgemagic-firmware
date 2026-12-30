#ifndef __GAME_H__
#define __GAME_H__

#include <stdint.h>

void game_init(void);
void game_start(uint16_t *fb);
void game_stop(void);

#endif /* __GAME_H__ */