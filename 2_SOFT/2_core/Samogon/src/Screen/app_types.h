#ifndef APP_TYPES_H
#define APP_TYPES_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "../ui_theme.h"
#include "../ST7735_89/DISPLAY_ST7735.h"
#include "../Font/fontInfo.h"

// Укажи здесь твои подключённые шрифты из fontInfo.h
#define FONT_SMALL  (&uiFont_14ptFontInfo)
#define FONT_MEDIUM (&uiFont_16ptFontInfo)
#define FONT_LARGE  (&uiFont_26ptFontInfo)

typedef enum {
    SCREEN_HOME = 0,
    SCREEN_POTSTILL,
    SCREEN_RECTIFICATION,
    SCREEN_SETTINGS,
    SCREEN_MODAL_TEMP,
    SCREEN_MODAL_VALVE
} ScreenId_t;

typedef struct {
    const char* name;
    float val;
    float minVal;
    float maxVal;
} TempChannel_t;

typedef struct {
    ScreenId_t    currentScreen;
    uint8_t       cursorIndex;
    uint8_t       modalCursor;
    uint8_t       editTempId;
    float         atmPressure;
    float         waterFlow;
    uint8_t       sensorsOnline;
    bool          wifiConnected;
    bool          contactorOn;
    bool          waterValveOpen;
    uint8_t       servoPercent;
    uint8_t       bodyPwmPercent;
    bool          needRedraw;
    TempChannel_t sensors[7];
} SystemState_t;

#endif
