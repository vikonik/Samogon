#ifndef WATER_METER_H
#define WATER_METER_H

#include <stdint.h>
#include <stdbool.h>

// Назначение пина для расходомера YF-S401: IO35 (Input-Only, требуется внешняя подтяжка 10 кОм к 3.3V!)
#define WATER_FLOW_PIN          35

// Стандартная калибровка для YF-S401: ~5880 импульсов на 1 литр (98 Гц при 1 л/мин)
#define YFS401_PULSES_PER_LITER 5880.0f

void waterMeterInit(void);
void waterMeterUpdate(void);          // Вызывать в Task_ProcessAndSafety (каждые 50-100 мс)
float waterMeterGetFlowLPM(void);     // Текущий расход в литрах в минуту (л/мин)
float waterMeterGetTotalLiters(void); // Общий расход воды за погон (в литрах)
void waterMeterResetTotal(void);      // Сброс общего счётчика при старте нового погона

#endif
