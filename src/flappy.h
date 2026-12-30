#ifndef FLAPPY_H
#define FLAPPY_H

#include <stdint.h>

void flappy_init(void);
void flappy_start(uint16_t *fb);
void flappy_stop(void);

#endif // FLAPPY_H