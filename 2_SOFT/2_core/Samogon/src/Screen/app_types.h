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

typedef enum {
    ACT_WATER_VALVE = 0, // Главный соленоидный клапан воды (ВКЛ/ВЫКЛ)
    ACT_WATER_SERVO,     // Пережимной эксцентрик сервы (0..100%)
    ACT_BODY_VALVE       // Клапан отбора тела (ШИМ 0..100%)
} ActuatorType_t;

typedef enum {
    SET_PAGE_ROOT = 0,
    SET_PAGE_DISPLAY,
    SET_PAGE_PROCESS,
    SET_PAGE_SAFETY,
    SET_PAGE_WIFI,
    SET_PAGE_TIME,
    SET_PAGE_REGLAMENT
} SettingsPage_t;

typedef struct {
    // 1. Экран
    uint8_t brightness;       // 10..100%
    uint8_t sleepMinutes;     // 0 = выкл, 1, 3, 5, 10
    // 2. Процесс
    float   targetWaterOut;   // 48.0 C
    float   waterStartCubeT;  // 65.0 C
    uint8_t bodyDecrement;    // 10%
    float   tsargaHyst;       // 0.20 C
    float   stopCubeRect;     // 96.5 C
    float   stopCubePot;      // 98.5 C
    // 3. Аварии
    float   alarmTsaTemp;     // 45.0 C
    float   alarmWaterTemp;   // 60.0 C
    float   minWaterFlow;     // 0.50 л/м
    uint16_t mq135Threshold;  // 450
	// 4. Wi-Fi и сеть
    uint8_t wifiMode;         // 0 = AP+STA, 1 = Только AP, 2 = ВЫКЛ
    bool    maxNotifyEnabled; // true = пуши в мессенджер MAX включены
    // 5. Время
    bool    ntpEnabled;
    int8_t  tzOffset;         // +3
    uint8_t manualHour;
    uint8_t manualMin;
} SystemSettings_t;

typedef struct {
    ScreenId_t    currentScreen;
	ScreenId_t    returnScreen;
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
    bool          isEditingValue;  // true = вращение энкодера меняет число в поле
    float         tempEditMin;     // Временное значение MIN до нажатия СОХРАНИТЬ
    float         tempEditMax;     // Временное значение MAX до нажатия СОХРАНИТЬ
	ActuatorType_t editActuatorId;
    bool          waterManualMode;   // <--- ДОБАВЬ ЭТУ СТРОЧКУ
    bool          servoManualMode;   // true = кран (серво) в ручном режиме
    bool          bodyManualMode;    // true = клапан отбора тела в ручном режиме
	
	SettingsPage_t   settingsPage;
    SystemSettings_t cfg;
    uint8_t          reglamentMask;

} SystemState_t;



#endif
