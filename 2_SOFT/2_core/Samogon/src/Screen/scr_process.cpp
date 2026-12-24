#include "scr_process.h"
#include "ui_widgets.h"
#include <stdio.h>

static void drawTempCard(uint8_t slotIdx, uint16_t x, uint16_t y, const TempChannel_t* s, bool isFocused, bool fullScreen) {
    static bool prevInRange[4] = {true, true, true, true};
    const uint16_t w = 224, h = 52;
    const uint8_t r = 8;

    bool inRange = (s->val >= s->minVal && s->val <= s->maxVal);
    // Перерисовываем всю карточку, если экран открыт заново ИЛИ изменился статус Норма <-> Тревога!
    bool fullCard = fullScreen || (prevInRange[slotIdx] != inRange);
    prevInRange[slotIdx] = inRange;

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
    static bool prevActionsPage = false;
    const uint8_t idxRect[4] = {2, 3, 0, 5};
    const uint8_t idxPot[4]  = {0, 1, 3, 5};
    const uint8_t* map = isPotstill ? idxPot : idxRect;
    char buf[24];

    uint8_t cur = st->cursorIndex % 9;
    bool showActionsPage = (cur >= 7);
    bool needRedrawArea = fullRedraw || (prevActionsPage != showActionsPage);
    prevActionsPage = showActionsPage;

    if (needRedrawArea) {
        TFTSingleColor(COLOR_BG_MAIN);

        // 1. Шапка экрана
        DrawRectangle(0, 0, 239, 39, COLOR_CARD_BG, 1);
        PRINT_LEFT_MIDDLE(8, 2, 155, 20, isPotstill ? 0x3E1F : COLOR_OK_BORDER, COLOR_CARD_BG, FONT_SMALL,
                          isPotstill ? "ПОСТИЛ: ОТБОР" : "ТЕЛО: СТАРТ");
        PRINT_LEFT_MIDDLE(8, 21, 155, 16, 0x94B2, COLOR_CARD_BG, FONT_SMALL, "Этап: 02:14:05");

        uint16_t cntBg = st->contactorOn ? 0x1406 : 0x78E3;
        drawFillRoundRect(168, 6, 64, 28, 5, cntBg);
        PRINT_CENTER(168, 6, 64, 28, COLOR_WHITE, cntBg, FONT_SMALL, st->contactorOn ? "220В ВКЛ" : "220В ВЫК");
    }

    if (!showActionsPage) {
        // ОСНОВНОЙ ВИД: 4 карточки датчиков (индексы 0..3)
        for (uint8_t i = 0; i < 4; i++) {
            uint16_t yPos = 46 + i * 58;
            drawTempCard(i,8, yPos, &st->sensors[map[i]], (cur == i), needRedrawArea);
        }

        // 2. Нижняя панель клапанов
        DrawRectangle(0, 278, 239, 319, COLOR_CARD_BG, 1);

        if (isPotstill) {
            // В режиме ПОСТИЛ отбора клапанами нет — 2 широкие плашки (ВОДА и КРАН)
            uint16_t wBg = !st->waterValveOpen ? 0x320A : (st->waterManualMode ? 0x1406 : 0x0419);
            drawFillRoundRect(10, 284, 106, 30, 5, wBg);
            PRINT_CENTER(10, 284, 106, 30, COLOR_WHITE, wBg, FONT_SMALL, "ВОДА");
            if (cur == 4) drawRoundRect(9, 283, 108, 32, 6, COLOR_FOCUS);

            uint16_t sBg = (st->servoPercent == 0) ? 0x320A : (st->servoManualMode ? 0x1406 : 0x0419);
            drawFillRoundRect(124, 284, 106, 30, 5, sBg);
            snprintf(buf, sizeof(buf), "КРАН: %d%%", st->servoPercent);
            PRINT_CENTER(124, 284, 106, 30, COLOR_WHITE, sBg, FONT_SMALL, buf);
            if (cur == 5) drawRoundRect(123, 283, 108, 32, 6, COLOR_FOCUS);
        } else {
            // В режиме СПИРТ — 3 плашки (ВОДА, КРАН, ТЕЛО)
            uint16_t wBg = !st->waterValveOpen ? 0x320A : (st->waterManualMode ? 0x1406 : 0x0419);
            drawFillRoundRect(6, 284, 72, 30, 5, wBg);
            PRINT_CENTER(6, 284, 72, 30, COLOR_WHITE, wBg, FONT_SMALL, "ВОДА");
            if (cur == 4) drawRoundRect(5, 283, 74, 32, 6, COLOR_FOCUS);

            uint16_t sBg = (st->servoPercent == 0) ? 0x320A : (st->servoManualMode ? 0x1406 : 0x0419);
            drawFillRoundRect(84, 284, 72, 30, 5, sBg);
            snprintf(buf, sizeof(buf), "К: %d%%", st->servoPercent);
            PRINT_CENTER(84, 284, 72, 30, COLOR_WHITE, sBg, FONT_SMALL, buf);
            if (cur == 5) drawRoundRect(83, 283, 74, 32, 6, COLOR_FOCUS);

            uint16_t thirdBg = (st->bodyPwmPercent == 0) ? 0x320A : (st->bodyManualMode ? 0x1406 : 0x0419);
            drawFillRoundRect(162, 284, 72, 30, 5, thirdBg);
            snprintf(buf, sizeof(buf), "Т: %d%%", st->bodyPwmPercent);
            PRINT_CENTER(162, 284, 72, 30, COLOR_WHITE, thirdBg, FONT_SMALL, buf);
            if (cur == 6) drawRoundRect(161, 283, 74, 32, 6, COLOR_FOCUS);
        }
    } else {
        // ДОПОЛНИТЕЛЬНАЯ СТРАНИЦА ДЕЙСТВИЙ (индексы 7 и 8 при прокрутке вниз)
        drawFillRoundRect(10, 48, 220, 96, 8, COLOR_CARD_BG);
        PRINT_CENTER(20, 56, 200, 28, COLOR_WHITE, COLOR_CARD_BG, FONT_LARGE, "НАСТРОЙКА");
        PRINT_MULTILINE_TEXT(20, 88, 200, 46, ALIGN_CENTER, ALIGN_MIDDLE, 0x94B2, COLOR_CARD_BG, FONT_SMALL, "Изменить уставки\nна лету");
        drawFocusFrame(10, 48, 220, 96, (cur == 7));

        drawFillRoundRect(10, 158, 220, 88, 8, 0x78E3);
        PRINT_CENTER(20, 168, 200, 28, COLOR_WHITE, 0x78E3, FONT_LARGE, "СТОП/ВЫХОД");
        PRINT_CENTER(20, 202, 200, 22, 0xFD34, 0x78E3, FONT_SMALL, "На начальный экран");
        if (cur == 8) {
            drawRoundRect(10, 158, 220, 88, 8, COLOR_FOCUS);
            drawRoundRect(11, 159, 218, 86, 7, COLOR_FOCUS);
        }

        PRINT_CENTER(10, 260, 220, 30, 0x94B2, COLOR_BG_MAIN, FONT_SMALL, "↺ Крутите вверх к датчикам");
    }
}

