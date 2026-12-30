#ifndef PONG_H
#define PONG_H

#include <stdint.h>

void pong_init(void);
void pong_start(uint16_t *fb);
void pong_stop(void);

#endif // PONG_H