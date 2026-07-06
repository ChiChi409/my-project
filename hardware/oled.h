#ifndef __OLED_H
#define __OLED_H
#include <stdint.h>
#include<main.h>
void oled_init(void);
void oled_clear(void);
void oled_show_char(uint8_t Line, uint8_t Column, char Char);
void oled_show_string(uint8_t Line, uint8_t Column, char *String);
void oled_show_num(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void oled_show_signed_num(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length);
void oled_show_hex_num(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void oled_show_bin_num(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);

#endif
