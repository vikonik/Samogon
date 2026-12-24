#include "scr_settings.h"
#include "ui_widgets.h"
#include <stdio.h>

#define VISIBLE_ROWS 4

static const char* rootItems[] = {
    "1. Экран и яркость",
    "2. Уставки процесса",
    "3. Аварии и датчики",
    "4. Wi-Fi и сеть",
    "5. Дата и время",
    "6. Регламент",
    "< НАЗАД"
};

static uint8_t getPageItemCount(SettingsPage_t page) {
    switch (page) {
        case SET_PAGE_ROOT:      return 7;
        case SET_PAGE_DISPLAY:   return 3; // Яркость, Автосон, Назад
        case SET_PAGE_PROCESS:   return 7; // 6 уставок + Назад
        case SET_PAGE_SAFETY:    return 5; // 4 порога + Назад
        case SET_PAGE_WIFI:      return 5; // 4 инфо-строки + Назад
        case SET_PAGE_TIME:      return 5; // NTP, Час. пояс, Часы, Минуты, Назад
        case SET_PAGE_REGLAMENT: return 8; // 7 тестов + Назад
    }
    return 1;
}

static const char* getPageTitle(SettingsPage_t page) {
    switch (page) {
        case SET_PAGE_ROOT:      return "НАСТРОЙКА";
        case SET_PAGE_DISPLAY:   return "1. ЭКРАН";
        case SET_PAGE_PROCESS:   return "2. ПРОЦЕСС";
        case SET_PAGE_SAFETY:    return "3. АВАРИИ";
        case SET_PAGE_WIFI:      return "4. WI-FI И СЕТЬ";
        case SET_PAGE_TIME:      return "5. ДАТА И ВРЕМЯ";
        case SET_PAGE_REGLAMENT: return "6. РЕГЛАМЕНТ";
    }
    return "НАСТРОЙКА";
}

// Формирование левой и правой части строки для текущего подраздела
static void getRowText(const SystemState_t* st, uint8_t idx, char* leftBuf, size_t lSz, char* rightBuf, size_t rSz, bool* isBack, bool* isAccent) {
    *isBack = false;
    *isAccent = false;
    rightBuf[0] = '\0';

    switch (st->settingsPage) {
        case SET_PAGE_ROOT:
            snprintf(leftBuf, lSz, "%s", rootItems[idx]);
            if (idx == 5) *isAccent = true;
            if (idx == 6) *isBack = true;
            else snprintf(rightBuf, rSz, ">");
            break;

        case SET_PAGE_DISPLAY:
            if (idx == 0) { snprintf(leftBuf, lSz, "Яркость"); snprintf(rightBuf, rSz, "%d%%", st->cfg.brightness); }
            else if (idx == 1) {
                snprintf(leftBuf, lSz, "Автосон");
                if (st->cfg.sleepMinutes == 0) snprintf(rightBuf, rSz, "ВЫКЛ");
                else snprintf(rightBuf, rSz, "%d мин", st->cfg.sleepMinutes);
            } else { snprintf(leftBuf, lSz, "< НАЗАД"); *isBack = true; }
            break;

        case SET_PAGE_PROCESS:
            if (idx == 0)      { snprintf(leftBuf, lSz, "Вода ВЫХ");    snprintf(rightBuf, rSz, "%.1f C", st->cfg.targetWaterOut); }
            else if (idx == 1) { snprintf(leftBuf, lSz, "Старт воды");  snprintf(rightBuf, rSz, "%.1f C", st->cfg.waterStartCubeT); }
            else if (idx == 2) { snprintf(leftBuf, lSz, "Декремент");   snprintf(rightBuf, rSz, "%d%%",   st->cfg.bodyDecrement); }
            else if (idx == 3) { snprintf(leftBuf, lSz, "Гист. царги"); snprintf(rightBuf, rSz, "%.2f",   st->cfg.tsargaHyst); }
            else if (idx == 4) { snprintf(leftBuf, lSz, "Стоп Спирт");  snprintf(rightBuf, rSz, "%.1f C", st->cfg.stopCubeRect); }
            else if (idx == 5) { snprintf(leftBuf, lSz, "Стоп Постил"); snprintf(rightBuf, rSz, "%.1f C", st->cfg.stopCubePot); }
            else               { snprintf(leftBuf, lSz, "< НАЗАД"); *isBack = true; }
            break;

        case SET_PAGE_SAFETY:
            if (idx == 0)      { snprintf(leftBuf, lSz, "Макс. ТСА");   snprintf(rightBuf, rSz, "%.1f C", st->cfg.alarmTsaTemp); }
            else if (idx == 1) { snprintf(leftBuf, lSz, "Макс. Вода");  snprintf(rightBuf, rSz, "%.1f C", st->cfg.alarmWaterTemp); }
            else if (idx == 2) { snprintf(leftBuf, lSz, "Мин. поток");  snprintf(rightBuf, rSz, "%.2f л", st->cfg.minWaterFlow); }
            else if (idx == 3) { snprintf(leftBuf, lSz, "Порог MQ135"); snprintf(rightBuf, rSz, "%d",     st->cfg.mq135Threshold); }
            else               { snprintf(leftBuf, lSz, "< НАЗАД"); *isBack = true; }
            break;

        case SET_PAGE_WIFI:
            if (idx == 0) {
                snprintf(leftBuf, lSz, "Режим\nWi-Fi");
                const char* modes[] = {"AP+STA", "Точка AP", "ВЫКЛ"};
                snprintf(rightBuf, rSz, "%s", modes[st->cfg.wifiMode % 3]);
            } else if (idx == 1) {
                snprintf(leftBuf, lSz, "Пуши\nMAX");
                snprintf(rightBuf, rSz, st->cfg.maxNotifyEnabled ? "ВКЛ" : "ВЫКЛ");
            } else if (idx == 2) {
                snprintf(leftBuf, lSz, "IP\nадрес");
                snprintf(rightBuf, rSz, (st->cfg.wifiMode == 2) ? "---" : "192.168.4.1");
            } else if (idx == 3) {
                snprintf(leftBuf, lSz, "Сброс\nроутера");
                snprintf(rightBuf, rSz, "СБРОС");
                *isAccent = true;
            } else {
                snprintf(leftBuf, lSz, "< НАЗАД");
                *isBack = true;
            }
            break;



        case SET_PAGE_TIME:
            if (idx == 0)      { snprintf(leftBuf, lSz, "Авто NTP");  snprintf(rightBuf, rSz, st->cfg.ntpEnabled ? "ВКЛ" : "ВЫКЛ"); }
            else if (idx == 1) { snprintf(leftBuf, lSz, "Час. пояс"); snprintf(rightBuf, rSz, "UTC%+d", st->cfg.tzOffset); }
            else if (idx == 2) { snprintf(leftBuf, lSz, "Часы");      snprintf(rightBuf, rSz, "%02d ч", st->cfg.manualHour); }
            else if (idx == 3) { snprintf(leftBuf, lSz, "Минуты");    snprintf(rightBuf, rSz, "%02d м", st->cfg.manualMin); }
            else               { snprintf(leftBuf, lSz, "< НАЗАД"); *isBack = true; }
            break;

        case SET_PAGE_REGLAMENT:
            if (idx == 0)      { snprintf(leftBuf, lSz, "Контактор");  snprintf(rightBuf, rSz, (st->reglamentMask & 0x01) ? "ВКЛ" : "ВЫКЛ"); }
            else if (idx == 1) { snprintf(leftBuf, lSz, "Клап. Воды"); snprintf(rightBuf, rSz, (st->reglamentMask & 0x02) ? "ОТКР" : "ЗАКР"); }
            else if (idx == 2) { snprintf(leftBuf, lSz, "Серво Кран"); snprintf(rightBuf, rSz, "%d%%", st->servoPercent); }
            else if (idx == 3) { snprintf(leftBuf, lSz, "Клап.Голов"); snprintf(rightBuf, rSz, (st->reglamentMask & 0x04) ? "ОТКР" : "ЗАКР"); }
            else if (idx == 4) { snprintf(leftBuf, lSz, "Клап. Тела"); snprintf(rightBuf, rSz, (st->reglamentMask & 0x08) ? "ОТКР" : "ЗАКР"); }
            else if (idx == 5) { snprintf(leftBuf, lSz, "Клап.Хвост"); snprintf(rightBuf, rSz, (st->reglamentMask & 0x10) ? "ОТКР" : "ЗАКР"); }
            else if (idx == 6) { snprintf(leftBuf, lSz, "Зуммер");     snprintf(rightBuf, rSz, "ТЕСТ"); *isAccent = true; }
            else               { snprintf(leftBuf, lSz, "< НАЗАД"); *isBack = true; }
            break;
    }
}

void renderSettingsScreen(const SystemState_t* st, bool fullRedraw) {
    static SettingsPage_t prevPage = (SettingsPage_t)255;
    static uint8_t scrollOffset = 0;

    uint8_t total = getPageItemCount(st->settingsPage);
    uint8_t cur   = st->cursorIndex % total;

    if (prevPage != st->settingsPage || fullRedraw) {
        scrollOffset = 0;
        prevPage = st->settingsPage;
        TFTSingleColor(COLOR_BG_MAIN);
        DrawRectangle(0, 0, 239, 33, COLOR_CARD_BG, 1);
        PRINT_LEFT_MIDDLE(10, 0, 175, 34, COLOR_FOCUS, COLOR_CARD_BG, FONT_MEDIUM, getPageTitle(st->settingsPage));
    }

    if (cur < scrollOffset) scrollOffset = cur;
    if (cur >= scrollOffset + VISIBLE_ROWS) scrollOffset = cur - VISIBLE_ROWS + 1;

    char buf[24];
    snprintf(buf, sizeof(buf), "%d/%d", cur + 1, total);
    PRINT_RIGHT_MIDDLE(185, 0, 47, 34, 0x94B2, COLOR_CARD_BG, FONT_SMALL, buf);

    for (uint8_t row = 0; row < VISIBLE_ROWS; row++) {
        uint8_t itemIdx = scrollOffset + row;
        uint16_t yPos = 42 + row * 68; // Высота кнопки 60 px + зазор 8 px (ровно 4 кнопки на экран)

        if (itemIdx >= total) {
            DrawRectangle(10, yPos, 230, yPos + 60, COLOR_BG_MAIN, 1);
            continue;
        }

        bool isFocused = (itemIdx == cur);
        bool isEditing = (isFocused && st->isEditingValue);
        char leftTxt[40], rightTxt[24];
        bool isBack = false, isAccent = false;

        getRowText(st, itemIdx, leftTxt, sizeof(leftTxt), rightTxt, sizeof(rightTxt), &isBack, &isAccent);

        uint16_t bg = isBack ? COLOR_CARD_BORDER : COLOR_CARD_BG;
        drawFillRoundRect(10, yPos, 220, 60, 8, bg);

        if (isBack) {
            PRINT_CENTER(14, yPos, 212, 60, COLOR_WHITE, bg, FONT_MEDIUM, leftTxt);
        } else {
            uint16_t lCol = isAccent ? COLOR_FOCUS : 0xCE79;
            uint16_t rCol = isEditing ? 0x3E1F : COLOR_WHITE;

            if (st->settingsPage == SET_PAGE_ROOT) {
                PRINT_MULTILINE_TEXT(18, yPos + 4, 184, 52, ALIGN_LEFT, ALIGN_MIDDLE, lCol, bg, FONT_SMALL, leftTxt);
                PRINT_RIGHT_MIDDLE(202, yPos, 20, 60, 0x94B2, bg, FONT_MEDIUM, rightTxt);
            } else {
                PRINT_MULTILINE_TEXT(16, yPos + 4, 124, 52, ALIGN_LEFT, ALIGN_MIDDLE, lCol, bg, FONT_SMALL, leftTxt);
                PRINT_RIGHT_MIDDLE(138, yPos, 84, 60, rCol, bg, FONT_SMALL, rightTxt);
            }
        }

        drawFocusFrame(10, yPos, 220, 60, isFocused);
    }
}

void handleSettingsEncoder(SystemState_t* st, int8_t delta, BtnEvent_t btn) {
    uint8_t total = getPageItemCount(st->settingsPage);
    uint8_t cur   = st->cursorIndex % total;

    // 1. ВРАЩЕНИЕ ЭНКОДЕРА
    if (delta != 0) {
        if (!st->isEditingValue) {
            int16_t next = (int16_t)cur + delta;
            while (next < 0) next += total;
            st->cursorIndex = next % total;
        } else {
            // Редактирование числа в активной строке
            if (st->settingsPage == SET_PAGE_DISPLAY) {
                if (cur == 0) {
                    int16_t b = (int16_t)st->cfg.brightness + delta * 10;
                    st->cfg.brightness = (b < 10) ? 10 : (b > 100 ? 100 : b);
                } else if (cur == 1) {
                    const uint8_t steps[] = {0, 1, 3, 5, 10};
                    int8_t idx = 0;
                    for (int i = 0; i < 5; i++) {
                        if (steps[i] == st->cfg.sleepMinutes) idx = i;
                    }
                    idx = (idx + delta + 5) % 5;
                    st->cfg.sleepMinutes = steps[idx];
                }
            }
            else if (st->settingsPage == SET_PAGE_PROCESS) {
                if (cur == 0) st->cfg.targetWaterOut  += delta * 0.5f;
                if (cur == 1) st->cfg.waterStartCubeT += delta * 1.0f;
                if (cur == 2) {
                    int16_t d = (int16_t)st->cfg.bodyDecrement + delta * 5;
                    st->cfg.bodyDecrement = (d < 5) ? 5 : (d > 50 ? 50 : d);
                }
                if (cur == 3) {
                    float h = st->cfg.tsargaHyst + delta * 0.05f;
                    st->cfg.tsargaHyst = (h < 0.05f) ? 0.05f : (h > 1.0f ? 1.0f : h);
                }
                if (cur == 4) st->cfg.stopCubeRect += delta * 0.5f;
                if (cur == 5) st->cfg.stopCubePot  += delta * 0.5f;
            }
            else if (st->settingsPage == SET_PAGE_SAFETY) {
                if (cur == 0) st->cfg.alarmTsaTemp   += delta * 1.0f;
                if (cur == 1) st->cfg.alarmWaterTemp += delta * 1.0f;
                if (cur == 2) {
                    float f = st->cfg.minWaterFlow + delta * 0.1f;
                    st->cfg.minWaterFlow = (f < 0.1f) ? 0.1f : (f > 3.0f ? 3.0f : f);
                }
                if (cur == 3) {
                    int16_t m = (int16_t)st->cfg.mq135Threshold + delta * 25;
                    st->cfg.mq135Threshold = (m < 100) ? 100 : (m > 1000 ? 1000 : m);
                }
            }
            else if (st->settingsPage == SET_PAGE_TIME) {
                if (cur == 1) {
                    int8_t tz = st->cfg.tzOffset + delta;
                    st->cfg.tzOffset = (tz < -12) ? -12 : (tz > 14 ? 14 : tz);
                }
                if (cur == 2) st->cfg.manualHour = (st->cfg.manualHour + delta + 24) % 24;
                if (cur == 3) st->cfg.manualMin  = (st->cfg.manualMin  + delta + 60) % 60;
            }
            else if (st->settingsPage == SET_PAGE_REGLAMENT && cur == 2) {
                int16_t sp = (int16_t)st->servoPercent + delta * 10;
                st->servoPercent = (sp < 0) ? 0 : (sp > 100 ? 100 : sp);
            }
        }
    }

    // 2. НАЖАТИЕ КНОПКИ ЭНКОДЕРА
    if (btn == BTN_EVENT_CLICK) {
        if (st->settingsPage == SET_PAGE_ROOT) {
            if (cur == 6) {
                // Выход из настроек туда, откуда пришли (Главная или Рабочий экран)
                st->currentScreen = st->returnScreen;
                st->cursorIndex = (st->returnScreen == SCREEN_HOME) ? 2 : 7;
            } else {
                // Вход в выбранный подраздел (1..6)
                st->settingsPage = (SettingsPage_t)(cur + 1);
                st->cursorIndex = 0;
                st->isEditingValue = false;
            }
            return;
        }

        // Последний пункт любого подраздела — "< НАЗАД"
        if (cur == total - 1) {
            if (st->settingsPage == SET_PAGE_REGLAMENT) {
                st->reglamentMask = 0; // Безопасное отключение всех тестовых выходов при выходе
            }
            st->isEditingValue = false;
            st->cursorIndex = (uint8_t)st->settingsPage - 1;
            st->settingsPage = SET_PAGE_ROOT;
            return;
        }

        // Переключатели в 1 клик: Wi-Fi и сеть
        if (st->settingsPage == SET_PAGE_WIFI) {
            if (cur == 0) st->cfg.wifiMode = (st->cfg.wifiMode + 1) % 3;
            else if (cur == 1) st->cfg.maxNotifyEnabled = !st->cfg.maxNotifyEnabled;
            else if (cur == 3) st->cfg.wifiMode = 1; // Сброс на точку доступа AP
            return;
        }

        // Переключатели в 1 клик: NTP и Регламент
        if (st->settingsPage == SET_PAGE_TIME && cur == 0) {
            st->cfg.ntpEnabled = !st->cfg.ntpEnabled;
            return;
        }
        if (st->settingsPage == SET_PAGE_REGLAMENT) {
            if (cur == 0) st->reglamentMask ^= 0x01;
            else if (cur == 1) st->reglamentMask ^= 0x02;
            else if (cur == 2) st->isEditingValue = !st->isEditingValue;
            else if (cur == 3) st->reglamentMask ^= 0x04;
            else if (cur == 4) st->reglamentMask ^= 0x08;
            else if (cur == 5) st->reglamentMask ^= 0x10;
            else if (cur == 6) st->reglamentMask |= 0x20; // Импульс зуммера
            return;
        }

        // Вход / выход из редактирования числа
        st->isEditingValue = !st->isEditingValue;
    }

    // 3. ДЛИННОЕ НАЖАТИЕ — БЫСТРЫЙ ВОЗВРАТ НА УРОВЕНЬ ВЫШЕ
    if (btn == BTN_EVENT_LONG_PRESS) {
        st->isEditingValue = false;
        if (st->settingsPage != SET_PAGE_ROOT) {
            st->reglamentMask = 0;
            st->cursorIndex = (uint8_t)st->settingsPage - 1;
            st->settingsPage = SET_PAGE_ROOT;
        } else {
            st->currentScreen = st->returnScreen;
            st->cursorIndex = (st->returnScreen == SCREEN_HOME) ? 2 : 7;
        }
    }
}
