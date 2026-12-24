#include <Arduino.h>
#include "actuators_hw.h"

static uint8_t lastServoPct = 255;

// Перевод 0..100% открытия сервы в заполнение 16-битного таймера LEDC (50 Гц = 20 000 мкс)
static void setServoPercentHW(uint8_t percent) {
    if (percent > 100) percent = 100;
    if (percent == lastServoPct) return;
    lastServoPct = percent;

    uint32_t pulseUs = SERVO_MIN_US + ((uint32_t)(SERVO_MAX_US - SERVO_MIN_US) * percent) / 100;
    uint32_t duty = (pulseUs * 65535UL) / 20000UL;
    ledcWrite(PIN_SERVO_WATER, duty);
}

// Расчёт мгновенного состояния клапана для медленного ШИМ (0..100%)
static bool calcSlowPwmState(uint8_t dutyPercent, uint32_t nowMs) {
    if (dutyPercent == 0) return false;
    if (dutyPercent >= 100) return true;
    uint32_t phase = nowMs % VALVE_PWM_PERIOD_MS;
    uint32_t onTime = ((uint32_t)VALVE_PWM_PERIOD_MS * dutyPercent) / 100;
    return (phase < onTime);
}

void actuatorsInit(void) {
    pinMode(PIN_VALVE_WATER, OUTPUT);
    pinMode(PIN_VALVE_HEADS, OUTPUT);
    pinMode(PIN_VALVE_BODY,  OUTPUT);
    pinMode(PIN_VALVE_TAILS, OUTPUT);

    digitalWrite(PIN_VALVE_WATER, LOW);
    digitalWrite(PIN_VALVE_HEADS, LOW);
    digitalWrite(PIN_VALVE_BODY,  LOW);
    digitalWrite(PIN_VALVE_TAILS, LOW);

    // Инициализация аппаратного ШИМ 50 Гц, 16 бит для сервопривода (Arduino ESP32 Core 3.x)
    ledcAttach(PIN_SERVO_WATER, 50, 16);
    setServoPercentHW(0);
}

void actuatorsUpdate(const SystemState_t* st) {
    if (st == NULL) return;
    uint32_t now = millis();

    // 1. РЕЖИМ РЕГЛАМЕНТА (РУЧНОЙ ТЕСТ ИЗ МЕНЮ НАСТРОЕК)
    if (st->currentScreen == SCREEN_SETTINGS && st->settingsPage == SET_PAGE_REGLAMENT) {
        digitalWrite(PIN_VALVE_WATER, (st->reglamentMask & 0x02) ? HIGH : LOW);
        setServoPercentHW(st->servoPercent);
        digitalWrite(PIN_VALVE_HEADS, (st->reglamentMask & 0x04) ? HIGH : LOW);
        digitalWrite(PIN_VALVE_BODY,  (st->reglamentMask & 0x08) ? HIGH : LOW);
        digitalWrite(PIN_VALVE_TAILS, (st->reglamentMask & 0x10) ? HIGH : LOW);
        return;
    }

    // 2. ШТАТНЫЙ ИЛИ РУЧНОЙ ОПЕРАТИВНЫЙ РЕЖИМ
    digitalWrite(PIN_VALVE_WATER, st->waterValveOpen ? HIGH : LOW);
    setServoPercentHW(st->servoPercent);

    // Если мы на главном экране или в режиме Постил — все клапаны отбора закрыты
    if (st->currentScreen == SCREEN_HOME || st->currentScreen == SCREEN_POTSTILL) {
        digitalWrite(PIN_VALVE_HEADS, LOW);
        digitalWrite(PIN_VALVE_BODY,  LOW);
        digitalWrite(PIN_VALVE_TAILS, LOW);
        return;
    }

    // В режиме ректификации (Спирт) управляем клапаном тела через медленный ШИМ
    // (Логику переключения этапов Головы -> Тело -> Хвосты добавим на следующем шаге в автомат)
    bool bodyOpen = calcSlowPwmState(st->bodyPwmPercent, now);
    digitalWrite(PIN_VALVE_HEADS, LOW);
    digitalWrite(PIN_VALVE_BODY,  bodyOpen ? HIGH : LOW);
    digitalWrite(PIN_VALVE_TAILS, LOW);
}
