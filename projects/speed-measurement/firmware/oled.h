#ifndef OLED_H
#define OLED_H

#include <stdint.h>

void oled_baslat(void);
void oled_satir(uint8_t sayfa, const char *yazi);
void oled_hiz_limit(uint32_t hiz10, uint8_t limit, uint8_t gecerli);

#endif
