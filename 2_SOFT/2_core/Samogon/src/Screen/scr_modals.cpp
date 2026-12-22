#include "scr_modals.h"
#include "ui_widgets.h"
#include <stdio.h>

void renderModalTempLimits(const SystemState_t* st, bool fullRedraw) {
    const TempChannel_t* s = &st->sensors[st->editTempId % 7];
    char buf[32];

    if (fullRedraw) {
       // clearScreen();
        drawFillRoundRect(14, 18, 212, 284, 12, COLOR_CARD_BG);
        drawRoundRect(14, 18, 212, 284, 12, COLOR_FOCUS);
        drawRoundRect(15, 19, 210, 282, 11, COLOR_FOCUS);

        PRINT_CENTER(20, 28, 200, 24, COLOR_WHITE, COLOR_CARD_BG, FONT_MEDIUM, s->name);

        snprintf(buf, sizeof(buf), "Текущая: %.2f C", s->val);
        PRINT_CENTER(20, 54, 200, 18, 0x94B2, COLOR_CARD_BG, FONT_SMALL, buf);

        // Поле 0: MIN
        drawFillRoundRect(26, 78, 188, 54, 8, COLOR_BG_MAIN);
        PRINT_CENTER(30, 82, 180, 16, 0x94B2, COLOR_BG_MAIN, FONT_SMALL, "НИЖНЯЯ (MIN)");
        snprintf(buf, sizeof(buf), "%.2f C", s->minVal);
        PRINT_CENTER(30, 100, 180, 28, COLOR_WHITE, COLOR_BG_MAIN, FONT_LARGE, buf);

        // Поле 1: MAX
        drawFillRoundRect(26, 140, 188, 54, 8, COLOR_BG_MAIN);
        PRINT_CENTER(30, 144, 180, 16, 0x94B2, COLOR_BG_MAIN, FONT_SMALL, "ВЕРХНЯЯ (MAX)");
        snprintf(buf, sizeof(buf), "%.2f C", s->maxVal);
        PRINT_CENTER(30, 162, 180, 28, COLOR_WHITE, COLOR_BG_MAIN, FONT_LARGE, buf);

        // Кнопка 2: СОХРАНИТЬ
        drawFillRoundRect(26, 206, 188, 38, 8, 0x1506);
        PRINT_CENTER(30, 206, 180, 38, COLOR_WHITE, 0x1506, FONT_MEDIUM, "СОХРАНИТЬ");

        // Кнопка 3: ОТМЕНА
        drawFillRoundRect(26, 252, 188, 36, 8, COLOR_CARD_BORDER);
        PRINT_CENTER(30, 252, 180, 36, 0xCE79, COLOR_CARD_BORDER, FONT_SMALL, "ОТМЕНА");
    }

    drawFocusFrame(26, 78,  188, 54, st->modalCursor == 0);
    drawFocusFrame(26, 140, 188, 54, st->modalCursor == 1);
    drawFocusFrame(26, 206, 188, 38, st->modalCursor == 2);
    drawFocusFrame(26, 252, 188, 36, st->modalCursor == 3);
}

void renderModalValveCtrl(const SystemState_t* st, bool fullRedraw) {
    char buf[32];

    if (fullRedraw) {
       // clearScreen();
        drawFillRoundRect(14, 16, 212, 288, 12, COLOR_CARD_BG);
        drawRoundRect(14, 16, 212, 288, 12, COLOR_ACCENT);
        drawRoundRect(15, 17, 210, 286, 11, COLOR_ACCENT);

        PRINT_CENTER(20, 24, 200, 24, COLOR_WHITE, COLOR_CARD_BG, FONT_MEDIUM, "Клапан ТЕЛА");
        PRINT_CENTER(20, 48, 200, 16, COLOR_FOCUS, COLOR_CARD_BG, FONT_SMALL, "Режим: РУЧНОЙ (ШИМ)");

        // Поле 0: ШИМ и прогресс-бар
        drawFillRoundRect(26, 70, 188, 46, 8, COLOR_BG_MAIN);
        snprintf(buf, sizeof(buf), "ШИМ: %d%%", st->bodyPwmPercent);
        PRINT_CENTER(30, 74, 180, 22, COLOR_WHITE, COLOR_BG_MAIN, FONT_MEDIUM, buf);

        drawFillRoundRect(34, 100, 172, 8, 4, COLOR_CARD_BORDER);
        uint16_t barW = (172 * st->bodyPwmPercent) / 100;
        if (barW > 4) drawFillRoundRect(34, 100, barW, 8, 4, COLOR_FOCUS);

        // Кнопки управления
        drawFillRoundRect(26, 126, 188, 36, 8, 0x1506);
        PRINT_CENTER(30, 126, 180, 36, COLOR_WHITE, 0x1506, FONT_SMALL, "ОТКРЫТЬ (100%)");

        drawFillRoundRect(26, 170, 188, 36, 8, 0x78E3);
        PRINT_CENTER(30, 170, 180, 36, COLOR_WHITE, 0x78E3, FONT_SMALL, "ЗАКРЫТЬ (0%)");

        drawFillRoundRect(26, 214, 188, 36, 8, COLOR_ACCENT);
        PRINT_CENTER(30, 214, 180, 36, COLOR_WHITE, COLOR_ACCENT, FONT_SMALL, "ВЕРНУТЬ В АВТО");

        drawFillRoundRect(26, 258, 188, 34, 8, COLOR_CARD_BORDER);
        PRINT_CENTER(30, 258, 180, 34, 0xCE79, COLOR_CARD_BORDER, FONT_SMALL, "Закрыть окно");
    }

    drawFocusFrame(26, 70,  188, 46, st->modalCursor == 0);
    drawFocusFrame(26, 126, 188, 36, st->modalCursor == 1);
    drawFocusFrame(26, 170, 188, 36, st->modalCursor == 2);
    drawFocusFrame(26, 214, 188, 36, st->modalCursor == 3);
    drawFocusFrame(26, 258, 188, 34, st->modalCursor == 4);
}
