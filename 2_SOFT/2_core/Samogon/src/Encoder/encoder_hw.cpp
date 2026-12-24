#include <Arduino.h>
#include "encoder_hw.h"

static volatile int16_t encRawSteps = 0;
static volatile uint8_t encPrevState = 0;
static portMUX_TYPE encMux = portMUX_INITIALIZER_UNLOCKED;

// Таблица переходов квадратурного энкодера (защита от дребезга)
static const int8_t encTable[16] = {
     0, -1,  1,  0,
     1,  0,  0, -1,
    -1,  0,  0,  1,
     0,  1, -1,  0
};

void IRAM_ATTR encoderISR(void) {
    uint8_t a = (uint8_t)digitalRead(ENC_PIN_A);
    uint8_t b = (uint8_t)digitalRead(ENC_PIN_B);
    uint8_t currState = (a << 1) | b;
    uint8_t idx = (encPrevState << 2) | currState;

    portENTER_CRITICAL_ISR(&encMux);
    encRawSteps += encTable[idx];
    encPrevState = currState;
    portEXIT_CRITICAL_ISR(&encMux);
}

void encoderInit(void) {
    // Пины 34, 36, 39 на ESP32 только на вход (требуют внешних подтяжек 10 кОм к 3.3V!)
    pinMode(ENC_PIN_A, INPUT);
    pinMode(ENC_PIN_B, INPUT);
    pinMode(ENC_PIN_BTN, INPUT);

    encPrevState = ((uint8_t)digitalRead(ENC_PIN_A) << 1) | (uint8_t)digitalRead(ENC_PIN_B);

    attachInterrupt(digitalPinToInterrupt(ENC_PIN_A), encoderISR, CHANGE);
    attachInterrupt(digitalPinToInterrupt(ENC_PIN_B), encoderISR, CHANGE);
}

int8_t encoderGetDelta(void) {
    int16_t steps = 0;
    portENTER_CRITICAL(&encMux);
    // Стандартный энкодер EC11 даёт 4 импульса на один фиксированный щелчок трещотки
    // (Если твой энкодер даёт 2 импульса на щелчок — замени 4 на 2)
    steps = encRawSteps / 4;
    encRawSteps %= 4;
    portEXIT_CRITICAL(&encMux);
    return (int8_t)steps;
}

BtnEvent_t encoderPollButton(void) {
    static bool prevPressed = false;
    static uint32_t pressStartTime = 0;
    static bool longPressHandled = false;

    // Активный уровень кнопки — LOW (при замыкании на GND)
    bool isPressed = (digitalRead(ENC_PIN_BTN) == LOW);
    uint32_t now = millis();
    BtnEvent_t event = BTN_EVENT_NONE;

    if (isPressed && !prevPressed) {
        // Момент нажатия
        pressStartTime = now;
        longPressHandled = false;
    } 
    else if (isPressed && prevPressed) {
        // Удержание кнопки > 1200 мс
        if (!longPressHandled && (now - pressStartTime >= 1200)) {
            longPressHandled = true;
            event = BTN_EVENT_LONG_PRESS;
        }
    } 
    else if (!isPressed && prevPressed) {
        // Отпускание кнопки (если это не было длинное нажатие и прошло > 40 мс антидребезга)
        if (!longPressHandled && (now - pressStartTime >= 40)) {
            event = BTN_EVENT_CLICK;
        }
    }

    prevPressed = isPressed;
    return event;
}
