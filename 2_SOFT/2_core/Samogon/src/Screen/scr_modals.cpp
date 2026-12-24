#include "scr_modals.h"
#include "ui_widgets.h"
#include <stdio.h>

void renderModalTempLimits(const SystemState_t* st, bool fullRedraw) {
    const TempChannel_t* s = &st->sensors[st->editTempId % 7];
    char buf[32];

    if (fullRedraw) {
        drawFillRoundRect(14, 18, 212, 284, 12, COLOR_CARD_BG);
        drawRoundRect(14, 18, 212, 284, 12, COLOR_FOCUS);
        drawRoundRect(15, 19, 210, 282, 11, COLOR_FOCUS);

        PRINT_CENTER(20, 28, 200, 24, COLOR_WHITE, COLOR_CARD_BG, FONT_MEDIUM, s->name);

        snprintf(buf, sizeof(buf), "Текущая: %.2f C", s->val);
        PRINT_CENTER(20, 54, 200, 18, 0x94B2, COLOR_CARD_BG, FONT_SMALL, buf);

        drawFillRoundRect(26, 78,  188, 54, 8, COLOR_BG_MAIN);
        drawFillRoundRect(26, 140, 188, 54, 8, COLOR_BG_MAIN);

        drawFillRoundRect(26, 206, 188, 38, 8, 0x1506);
        PRINT_CENTER(30, 206, 180, 38, COLOR_WHITE, 0x1506, FONT_MEDIUM, "СОХРАНИТЬ");

        drawFillRoundRect(26, 252, 188, 36, 8, COLOR_CARD_BORDER);
        PRINT_CENTER(30, 252, 180, 36, 0xCE79, COLOR_CARD_BORDER, FONT_SMALL, "ОТМЕНА");
    }

    // Обновляем текст и значения полей MIN и MAX
    bool editMin = (st->modalCursor == 0 && st->isEditingValue);
    bool editMax = (st->modalCursor == 1 && st->isEditingValue);

    PRINT_CENTER(32, 82, 176, 16, editMin ? 0x3E1F : 0x94B2, COLOR_BG_MAIN, FONT_SMALL,
                 editMin ? "КРУТИТЕ ЭНКОДЕР:" : "НИЖНЯЯ (MIN)");
    snprintf(buf, sizeof(buf), "%.2f C", st->tempEditMin);
    PRINT_CENTER(32, 100, 176, 28, editMin ? 0x3E1F : COLOR_WHITE, COLOR_BG_MAIN, FONT_LARGE, buf);

    PRINT_CENTER(32, 144, 176, 16, editMax ? 0x3E1F : 0x94B2, COLOR_BG_MAIN, FONT_SMALL,
                 editMax ? "КРУТИТЕ ЭНКОДЕР:" : "ВЕРХНЯЯ (MAX)");
    snprintf(buf, sizeof(buf), "%.2f C", st->tempEditMax);
    PRINT_CENTER(32, 162, 176, 28, editMax ? 0x3E1F : COLOR_WHITE, COLOR_BG_MAIN, FONT_LARGE, buf);

    drawFocusFrame(26, 78,  188, 54, st->modalCursor == 0);
    drawFocusFrame(26, 140, 188, 54, st->modalCursor == 1);
    drawFocusFrame(26, 206, 188, 38, st->modalCursor == 2);
    drawFocusFrame(26, 252, 188, 36, st->modalCursor == 3);
}

/**/
void renderModalValveCtrl(const SystemState_t* st, bool fullRedraw) {
    char buf[32];

    // 1. ОКНО ДЛЯ СОЛЕНОИДНОГО КЛАПАНА ВОДЫ
    if (st->editActuatorId == ACT_WATER_VALVE) {
        if (fullRedraw) {
            drawFillRoundRect(14, 16, 212, 288, 12, COLOR_CARD_BG);
            drawRoundRect(14, 16, 212, 288, 12, COLOR_ACCENT);
            drawRoundRect(15, 17, 210, 286, 11, COLOR_ACCENT);

            PRINT_CENTER(20, 24, 200, 24, COLOR_WHITE, COLOR_CARD_BG, FONT_MEDIUM, "Клапан ВОДЫ");
            PRINT_CENTER(20, 48, 200, 16, COLOR_FOCUS, COLOR_CARD_BG, FONT_SMALL,
                         st->waterManualMode ? "Режим: РУЧНОЙ" : "Режим: АВТО");

            // Единый стандарт цвета: Серый = Закрыт, Синий = Авто, Зелёный = Открыт вручную
            uint16_t stBg = !st->waterValveOpen ? 0x320A : (st->waterManualMode ? COLOR_OK_BG : 0x0419);
            drawFillRoundRect(26, 70, 188, 46, 8, stBg);
            PRINT_CENTER(30, 70, 180, 46, COLOR_WHITE, stBg, FONT_MEDIUM,
                         st->waterValveOpen ? "СТАТУС: ОТКРЫТ" : "СТАТУС: ЗАКРЫТ");

            drawFillRoundRect(26, 126, 188, 36, 8, 0x1506);
            PRINT_CENTER(30, 126, 180, 36, COLOR_WHITE, 0x1506, FONT_SMALL, "ОТКРЫТЬ ВОДУ");

            drawFillRoundRect(26, 170, 188, 36, 8, 0x320A);
            PRINT_CENTER(30, 170, 180, 36, COLOR_WHITE, 0x320A, FONT_SMALL, "ЗАКРЫТЬ ВОДУ");

            drawFillRoundRect(26, 214, 188, 36, 8, COLOR_ACCENT);
            PRINT_CENTER(30, 214, 180, 36, COLOR_WHITE, COLOR_ACCENT, FONT_SMALL, "ВЕРНУТЬ В АВТО");

            drawFillRoundRect(26, 258, 188, 34, 8, COLOR_CARD_BORDER);
            PRINT_CENTER(30, 258, 180, 34, 0xCE79, COLOR_CARD_BORDER, FONT_SMALL, "Закрыть окно");
        }

        drawFocusFrame(26, 126, 188, 36, st->modalCursor == 0);
        drawFocusFrame(26, 170, 188, 36, st->modalCursor == 1);
        drawFocusFrame(26, 214, 188, 36, st->modalCursor == 2);
        drawFocusFrame(26, 258, 188, 34, st->modalCursor == 3);
        return;
    }

    // 2. ОКНО РЕГУЛИРОВКИ ДЛЯ КРАНА ВОДЫ (СЕРВО) ИЛИ КЛАПАНА ТЕЛА (ШИМ)
    bool isServo      = (st->editActuatorId == ACT_WATER_SERVO);
    uint8_t curVal    = isServo ? st->servoPercent : st->bodyPwmPercent;
    bool isManual     = isServo ? st->servoManualMode : st->bodyManualMode;

    if (fullRedraw) {
        drawFillRoundRect(14, 16, 212, 288, 12, COLOR_CARD_BG);
        drawRoundRect(14, 16, 212, 288, 12, COLOR_ACCENT);
        drawRoundRect(15, 17, 210, 286, 11, COLOR_ACCENT);

        PRINT_CENTER(20, 24, 200, 24, COLOR_WHITE, COLOR_CARD_BG, FONT_MEDIUM,
                     isServo ? "Кран ВОДЫ" : "Клапан ТЕЛА");
        PRINT_CENTER(20, 48, 200, 16, COLOR_FOCUS, COLOR_CARD_BG, FONT_SMALL,
                     isManual ? "Режим: РУЧНОЙ" : "Режим: АВТО");

        drawFillRoundRect(26, 70, 188, 46, 8, COLOR_BG_MAIN);

        drawFillRoundRect(26, 126, 188, 36, 8, 0x1506);
        PRINT_CENTER(30, 126, 180, 36, COLOR_WHITE, 0x1506, FONT_SMALL, "ОТКРЫТЬ (100%)");

        drawFillRoundRect(26, 170, 188, 36, 8, 0x320A);
        PRINT_CENTER(30, 170, 180, 36, COLOR_WHITE, 0x320A, FONT_SMALL, "ЗАКРЫТЬ (0%)");

        drawFillRoundRect(26, 214, 188, 36, 8, COLOR_ACCENT);
        PRINT_CENTER(30, 214, 180, 36, COLOR_WHITE, COLOR_ACCENT, FONT_SMALL, "ВЕРНУТЬ В АВТО");

        drawFillRoundRect(26, 258, 188, 34, 8, COLOR_CARD_BORDER);
        PRINT_CENTER(30, 258, 180, 34, 0xCE79, COLOR_CARD_BORDER, FONT_SMALL, "Закрыть окно");
    }

    bool editPwm = (st->modalCursor == 0 && st->isEditingValue);
    if (isServo) {
        snprintf(buf, sizeof(buf), editPwm ? "[ ОТКР: %d%% ]" : "ОТКР: %d%%", curVal);
    } else {
        snprintf(buf, sizeof(buf), editPwm ? "[ ШИМ: %d%% ]" : "ШИМ: %d%%", curVal);
    }
    PRINT_CENTER(32, 74, 176, 22, editPwm ? 0x3E1F : COLOR_WHITE, COLOR_BG_MAIN, FONT_MEDIUM, buf);

    // Цвет полосы прогресса по единому стандарту: Серый = 0%, Синий = Авто, Зелёный = Вручную
    uint16_t barColor = (curVal == 0) ? 0x320A : (isManual ? COLOR_OK_BORDER : COLOR_ACCENT);
    if (editPwm) barColor = 0x3E1F;

    drawFillRoundRect(34, 100, 172, 8, 4, COLOR_CARD_BORDER);
    uint16_t barW = (172 * curVal) / 100;
    if (barW > 4) drawFillRoundRect(34, 100, barW, 8, 4, barColor);

    drawFocusFrame(26, 70,  188, 46, st->modalCursor == 0);
    drawFocusFrame(26, 126, 188, 36, st->modalCursor == 1);
    drawFocusFrame(26, 170, 188, 36, st->modalCursor == 2);
    drawFocusFrame(26, 214, 188, 36, st->modalCursor == 3);
    drawFocusFrame(26, 258, 188, 34, st->modalCursor == 4);
}

