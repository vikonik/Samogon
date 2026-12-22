#include "scr_home.h"
#include "ui_widgets.h"
#include <stdio.h>

void renderHomeScreen(const SystemState_t* st, bool fullRedraw) {
    static uint8_t prevCursor = 255;
    char buf[32];

    if (fullRedraw) {
        //clearScreen();
        DrawRectangle(0, 0, DISPLAY_WIDTH - 1, 27, COLOR_CARD_BG, 1);
        PRINT_LEFT_MIDDLE(8, 0, 70, 28, st->wifiConnected ? COLOR_OK_BORDER : 0x94B2, COLOR_CARD_BG, FONT_SMALL, "WiFi");

        snprintf(buf, sizeof(buf), "%.0f мм", st->atmPressure);
        PRINT_CENTER(75, 0, 90, 28, COLOR_WHITE, COLOR_CARD_BG, FONT_SMALL, buf);

        snprintf(buf, sizeof(buf), "%d/7 ОК", st->sensorsOnline);
        PRINT_RIGHT_MIDDLE(165, 0, 67, 28, COLOR_OK_BORDER, COLOR_CARD_BG, FONT_SMALL, buf);

        drawUiButton(10, 38,  220, 82, "ПОСТИЛ",    "Первый перегон браги",  st->cursorIndex == 0);
        drawUiButton(10, 130, 220, 82, "СПИРТ",     "Ректификация 1500 мм",  st->cursorIndex == 1);
        drawUiButton(10, 222, 220, 82, "НАСТРОЙКА", "Уставки, Wi-Fi, Время", st->cursorIndex == 2);
        prevCursor = st->cursorIndex;
        return;
    }

    if (prevCursor != st->cursorIndex) {
        if (prevCursor == 0) drawFocusFrame(10, 38,  220, 82, false);
        if (prevCursor == 1) drawFocusFrame(10, 130, 220, 82, false);
        if (prevCursor == 2) drawFocusFrame(10, 222, 220, 82, false);

        if (st->cursorIndex == 0) drawFocusFrame(10, 38,  220, 82, true);
        if (st->cursorIndex == 1) drawFocusFrame(10, 130, 220, 82, true);
        if (st->cursorIndex == 2) drawFocusFrame(10, 222, 220, 82, true);

        prevCursor = st->cursorIndex;
    }
}
