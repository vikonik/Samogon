#ifndef UI_WIDGETS_H
#define UI_WIDGETS_H

#include "app_types.h"

void drawFillRoundRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t r, uint16_t color);
void drawRoundRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t r, uint16_t color);
void drawFocusFrame(uint16_t x, uint16_t y, uint16_t w, uint16_t h, bool isFocused);
void drawUiButton(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const char* title, const char* subtitle, bool isFocused);

#endif
