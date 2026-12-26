#ifndef OLED_H
#define OLED_H
#include <stdint.h>
uint8_t oled_baslat(void);
uint8_t oled_satir(uint8_t sayfa, const char *yazi);
uint8_t oled_hiz_limit(uint32_t hiz10, uint8_t limit, uint8_t gecerli);
#endif
