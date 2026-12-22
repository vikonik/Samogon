#include "ui_widgets.h"

static void drawRoundCornersFill(uint16_t x0, uint16_t y0, uint16_t w, uint16_t h, uint8_t r, uint16_t color) {
    int16_t f = 1 - r, ddF_x = 1, ddF_y = -2 * r, x = 0, y = r;
    uint16_t cx1 = x0 + r, cx2 = x0 + w - r - 1;
    uint16_t cy1 = y0 + r, cy2 = y0 + h - r - 1;

    while (x < y) {
        if (f >= 0) { y--; ddF_y += 2; f += ddF_y; }
        x++; ddF_x += 2; f += ddF_x;

        DrawRectangle(cx1 - x, cy1 - y, cx2 + x, cy1 - y, color, 1);
        DrawRectangle(cx1 - y, cy1 - x, cx2 + y, cy1 - x, color, 1);
        DrawRectangle(cx1 - x, cy2 + y, cx2 + x, cy2 + y, color, 1);
        DrawRectangle(cx1 - y, cy2 + x, cx2 + y, cy2 + x, color, 1);
    }
}

void drawFillRoundRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t r, uint16_t color) {
    if (r > w / 2) r = w / 2;
    if (r > h / 2) r = h / 2;
    DrawRectangle(x, y + r, x + w - 1, y + h - r - 1, color, 1);
    DrawRectangle(x + r, y, x + w - r - 1, y + r - 1, color, 1);
    DrawRectangle(x + r, y + h - r, x + w - r - 1, y + h - 1, color, 1);
    drawRoundCornersFill(x, y, w, h, r, color);
}

void drawRoundRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t r, uint16_t color) {
    if (r > w / 2) r = w / 2;
    if (r > h / 2) r = h / 2;

    DrawRectangle(x + r, y, x + w - r - 1, y, color, 1);
    DrawRectangle(x + r, y + h - 1, x + w - r - 1, y + h - 1, color, 1);
    DrawRectangle(x, y + r, x, y + h - r - 1, color, 1);
    DrawRectangle(x + w - 1, y + r, x + w - 1, y + h - r - 1, color, 1);

    int16_t f = 1 - r, ddF_x = 1, ddF_y = -2 * r, px = 0, py = r;
    uint16_t cx1 = x + r, cx2 = x + w - r - 1, cy1 = y + r, cy2 = y + h - r - 1;

    while (px < py) {
        if (f >= 0) { py--; ddF_y += 2; f += ddF_y; }
        px++; ddF_x += 2; f += ddF_x;

        DrawPixel(cx1 - px, cy1 - py, color); DrawPixel(cx1 - py, cy1 - px, color);
        DrawPixel(cx2 + px, cy1 - py, color); DrawPixel(cx2 + py, cy1 - px, color);
        DrawPixel(cx1 - px, cy2 + py, color); DrawPixel(cx1 - py, cy2 + px, color);
        DrawPixel(cx2 + px, cy2 + py, color); DrawPixel(cx2 + py, cy2 + px, color);
    }
}

void drawFocusFrame(uint16_t x, uint16_t y, uint16_t w, uint16_t h, bool isFocused) {
    const uint8_t r = 8;
    if (isFocused) {
        drawRoundRect(x, y, w, h, r, COLOR_FOCUS);
        drawRoundRect(x + 1, y + 1, w - 2, h - 2, r - 1, COLOR_FOCUS);
    } else {
        drawRoundRect(x, y, w, h, r, COLOR_CARD_BORDER);
        drawRoundRect(x + 1, y + 1, w - 2, h - 2, r - 1, COLOR_CARD_BG);
    }
}

void drawUiButton(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const char* title, const char* subtitle, bool isFocused) {
    drawFillRoundRect(x, y, w, h, 8, COLOR_CARD_BG);
    if (subtitle != NULL && subtitle[0] != '\0') {
        PRINT_CENTER(x + 10, y + 10, w - 20, 28, COLOR_WHITE, COLOR_CARD_BG, FONT_LARGE, title);
        PRINT_CENTER(x + 10, y + 44, w - 20, 22, 0x94B2, COLOR_CARD_BG, FONT_SMALL, subtitle);
    } else {
        PRINT_CENTER(x + 10, y + 4, w - 20, h - 8, COLOR_WHITE, COLOR_CARD_BG, FONT_MEDIUM, title);
    }
    drawFocusFrame(x, y, w, h, isFocused);
}
