#include <Arduino.h>
#include "water_meter.h"

static volatile uint32_t pulseCounter = 0;
static volatile uint32_t lastPulseMicros = 0;
static portMUX_TYPE waterMux = portMUX_INITIALIZER_UNLOCKED;

static float currentFlowLPM = 0.0f;
static float totalLiters    = 0.0f;
static uint32_t lastCalcMs  = 0;

void IRAM_ATTR waterFlowISR(void) {
    uint32_t now = micros();
    // Аппаратный антидребезг: отсекаем импульсы чаще 1000 мкс (> 6 л/мин)
    if (now - lastPulseMicros >= 1000) {
        portENTER_CRITICAL_ISR(&waterMux);
        pulseCounter++;
        lastPulseMicros = now;
        portEXIT_CRITICAL_ISR(&waterMux);
    }
}

void waterMeterInit(void) {
    // IO35 — вход без внутренней подтяжки (используется внешний резистор 10 кОм к +3.3В)
    pinMode(WATER_FLOW_PIN, INPUT);
    lastCalcMs = millis();
    attachInterrupt(digitalPinToInterrupt(WATER_FLOW_PIN), waterFlowISR, FALLING);
}

void waterMeterUpdate(void) {
    uint32_t now = millis();
    uint32_t dt = now - lastCalcMs;

    // Обновляем расчёт потока каждые 500 мс для плавности показаний
    if (dt < 500) return;

    uint32_t pulses = 0;
    portENTER_CRITICAL(&waterMux);
    pulses = pulseCounter;
    pulseCounter = 0;
    portEXIT_CRITICAL(&waterMux);

    lastCalcMs = now;

    // Литры за прошедший интервал dt
    float litersDelta = (float)pulses / YFS401_PULSES_PER_LITER;
    totalLiters += litersDelta;

    // Мгновенный расход в л/мин с лёгким экспоненциальным сглаживанием
    float rawLPM = (litersDelta * 60000.0f) / (float)dt;
    if (pulses == 0) {
        currentFlowLPM = 0.0f; // Мгновенное обнуление при остановке крыльчатки
    } else {
        currentFlowLPM = currentFlowLPM * 0.3f + rawLPM * 0.7f;
    }
}

float waterMeterGetFlowLPM(void) {
    return currentFlowLPM;
}

float waterMeterGetTotalLiters(void) {
    return totalLiters;
}

void waterMeterResetTotal(void) {
    portENTER_CRITICAL(&waterMux);
    pulseCounter = 0;
    portEXIT_CRITICAL(&waterMux);
    totalLiters = 0.0f;
    currentFlowLPM = 0.0f;
}
