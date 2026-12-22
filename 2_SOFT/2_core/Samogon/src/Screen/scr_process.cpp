#include "scr_process.h"
#include "ui_widgets.h"
#include <stdio.h>

static void drawTempCard(uint16_t x, uint16_t y, const TempChannel_t* s, bool isFocused, bool fullCard) {
    const uint16_t w = 224, h = 52;
    const uint8_t r = 8;
    bool inRange = (s->val >= s->minVal && s->val <= s->maxVal);

    uint16_t bg     = inRange ? COLOR_OK_BG : COLOR_ERR_BG;
    uint16_t brd    = isFocused ? COLOR_FOCUS : (inRange ? COLOR_OK_BORDER : COLOR_ERR_BORDER);
    uint16_t subCol = inRange ? 0x87F0 : 0xFD34;

    if (fullCard) {
        drawFillRoundRect(x, y, w, h, r, bg);
        PRINT_LEFT_MIDDLE(x + 8, y + 4, 118, 22, isFocused ? COLOR_FOCUS : COLOR_WHITE, bg, FONT_SMALL, s->name);

        char limBuf[28];
        snprintf(limBuf, sizeof(limBuf), "%.2f-%.2f", s->minVal, s->maxVal);
        PRINT_LEFT_MIDDLE(x + 8, y + 26, 118, 20, subCol, bg, FONT_SMALL, limBuf);
    }

    char valBuf[16];
    snprintf(valBuf, sizeof(valBuf), "%.2f", s->val);
    PRINT_RIGHT_MIDDLE(x + 124, y + 8, 92, 36, COLOR_WHITE, bg, FONT_LARGE, valBuf);

    drawRoundRect(x, y, w, h, r, brd);
    if (isFocused) {
        drawRoundRect(x + 1, y + 1, w - 2, h - 2, r - 1, brd);
    } else {
        drawRoundRect(x + 1, y + 1, w - 2, h - 2, r - 1, bg);
    }
}

void renderProcessScreen(const SystemState_t* st, bool isPotstill, bool fullRedraw) {
    const uint8_t idxRect[4] = {2, 3, 0, 5}; // Царга 1/3, Верх, Бак низ, Вода ВЫХ
    const uint8_t idxPot[4]  = {0, 1, 3, 5}; // Бак низ, Крышка, Пар поворот, Вода ВЫХ
    const uint8_t* map = isPotstill ? idxPot : idxRect;
    char buf[24];

    if (fullRedraw) {
      //  clearScreen();

        // Шапка экрана
        DrawRectangle(0, 0, 239, 39, COLOR_CARD_BG, 1);
        PRINT_LEFT_MIDDLE(8, 2, 155, 20, isPotstill ? 0x3E1F : COLOR_OK_BORDER, COLOR_CARD_BG, FONT_SMALL,
                          isPotstill ? "ПОСТИЛ: ОТБОР" : "ТЕЛО: СТАРТ");
        PRINT_LEFT_MIDDLE(8, 21, 155, 16, 0x94B2, COLOR_CARD_BG, FONT_SMALL, "Этап: 02:14:05");

        uint16_t cntBg = st->contactorOn ? 0x1406 : 0x78E3;
        drawFillRoundRect(168, 6, 64, 28, 5, cntBg);
        PRINT_CENTER(168, 6, 64, 28, COLOR_WHITE, cntBg, FONT_SMALL, st->contactorOn ? "220В ВКЛ" : "220В ВЫК");

        // Нижняя панель клапанов
        DrawRectangle(0, 278, 239, 319, COLOR_CARD_BG, 1);

        uint16_t wBg = st->waterValveOpen ? 0x1406 : 0x320A;
        drawFillRoundRect(6, 284, 72, 30, 5, wBg);
        PRINT_CENTER(6, 284, 72, 30, COLOR_WHITE, wBg, FONT_SMALL, st->waterValveOpen ? "ВОДА" : "ВОДА");

        drawFillRoundRect(84, 284, 72, 30, 5, 0x0419);
        snprintf(buf, sizeof(buf), "К %d%%", st->servoPercent);
        PRINT_CENTER(84, 284, 72, 30, COLOR_WHITE, 0x0419, FONT_SMALL, buf);

        uint16_t thirdBg = isPotstill ? 0x320A : 0xD3A0;
        drawFillRoundRect(162, 284, 72, 30, 5, thirdBg);
        if (isPotstill) {
            snprintf(buf, sizeof(buf), "%.2f л/м", st->waterFlow);
        } else {
            snprintf(buf, sizeof(buf), "Т %d%%", st->bodyPwmPercent);
        }
        PRINT_CENTER(162, 284, 72, 30, isPotstill ? 0x3E1F : COLOR_WHITE, thirdBg, FONT_SMALL, buf);
    }

    for (uint8_t i = 0; i < 4; i++) {
        uint16_t yPos = 46 + i * 58;
        drawTempCard(8, yPos, &st->sensors[map[i]], (st->cursorIndex == i), fullRedraw);
    }
}
