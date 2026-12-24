#ifndef ENCODER_HW_H
#define ENCODER_HW_H

#include <stdint.h>
#include <stdbool.h>

// Назначение пинов для ESP32
#define ENC_PIN_A    36  // VP (Sensor_VP)
#define ENC_PIN_B    39  // VN (Sensor_VN)
#define ENC_PIN_BTN  34  // IO34

typedef enum {
    BTN_EVENT_NONE = 0,
    BTN_EVENT_CLICK,       // Короткое нажатие
    BTN_EVENT_LONG_PRESS   // Длинное нажатие (> 1.2 сек, например для быстрого Стопа/Назад)
} BtnEvent_t;

void encoderInit(void);
int8_t encoderGetDelta(void);      // Возвращает накопленные щелчки (+1, -1 и т.д.) и сбрасывает счётчик
BtnEvent_t encoderPollButton(void); // Вызывается в цикле задачи UI (каждые 20-30 мс)

#endif
