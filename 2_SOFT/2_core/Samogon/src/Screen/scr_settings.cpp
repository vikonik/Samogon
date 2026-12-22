#include "scr_settings.h"
#include "ui_widgets.h"
#include <stdio.h>

static const char* rootSettingsItems[] = {
    "1. Экран и яркость",
    "2. Уставки процесса",
    "3. Аварии и датчики",
    "4. Wi-Fi и QR-код",
    "5. Дата и время (NTP)",
    "6. Регламент (Тест)",
    "< НАЗАД НА ГЛАВНУЮ"
};
#define ROOT_ITEMS_COUNT 7
#define VISIBLE_ROWS     5

void renderSettingsScreen(const SystemState_t* st, bool fullRedraw) {
    static uint8_t prevCursor = 255;
    static uint8_t scrollOffset = 0;
    char buf[24];

    uint8_t cur = st->cursorIndex % ROOT_ITEMS_COUNT;
    uint8_t prevScroll = scrollOffset;

    if (cur < scrollOffset) scrollOffset = cur;
    if (cur >= scrollOffset + VISIBLE_ROWS) scrollOffset = cur - VISIBLE_ROWS + 1;

    bool needListRedraw = fullRedraw || (prevScroll != scrollOffset);

    if (fullRedraw) {
       // clearScreen();
        DrawRectangle(0, 0, 239, 33, COLOR_CARD_BG, 1);
        PRINT_LEFT_MIDDLE(10, 0, 170, 34, COLOR_FOCUS, COLOR_CARD_BG, FONT_MEDIUM, "НАСТРОЙКА");
    }

    snprintf(buf, sizeof(buf), "%d/%d", cur + 1, ROOT_ITEMS_COUNT);
    PRINT_RIGHT_MIDDLE(180, 0, 52, 34, 0x94B2, COLOR_CARD_BG, FONT_SMALL, buf);

    for (uint8_t row = 0; row < VISIBLE_ROWS; row++) {
        uint8_t itemIdx = scrollOffset + row;
        if (itemIdx >= ROOT_ITEMS_COUNT) break;

        uint16_t yPos = 40 + row * 46;
        bool isFocused = (itemIdx == cur);
        bool isReglament = (itemIdx == 5);
        bool isBack = (itemIdx == 6);

        if (needListRedraw) {
            uint16_t bg = isBack ? COLOR_CARD_BORDER : COLOR_CARD_BG;
            drawFillRoundRect(10, yPos, 220, 40, 7, bg);

            uint16_t txtColor = isReglament ? COLOR_FOCUS : (isBack ? COLOR_WHITE : 0xCE79);
            if (isBack) {
                PRINT_CENTER(14, yPos, 212, 40, txtColor, bg, FONT_SMALL, rootSettingsItems[itemIdx]);
            } else {
                PRINT_LEFT_MIDDLE(18, yPos, 185, 40, txtColor, bg, FONT_SMALL, rootSettingsItems[itemIdx]);
                PRINT_RIGHT_MIDDLE(200, yPos, 22, 40, 0x94B2, bg, FONT_SMALL, ">");
            }
            drawFocusFrame(10, yPos, 220, 40, isFocused);
        } else if (prevCursor != cur) {
            if (itemIdx == prevCursor || itemIdx == cur) {
                drawFocusFrame(10, yPos, 220, 40, isFocused);
            }
        }
    }

    prevCursor = cur;
}
