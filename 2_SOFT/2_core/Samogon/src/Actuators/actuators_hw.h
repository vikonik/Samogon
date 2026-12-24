#ifndef ACTUATORS_HW_H
#define ACTUATORS_HW_H

#include <stdint.h>
#include <stdbool.h>
#include "../Screen/app_types.h"

// Назначение пинов исполнительных механизмов
#define PIN_VALVE_WATER   25  // Водяной клапан (ВКЛ/ВЫКЛ)
#define PIN_SERVO_WATER   27  // Сервопривод регулировки напора воды (PWM 50 Гц)
#define PIN_VALVE_HEADS   26  // Клапан отбора голов (медленный ШИМ)
#define PIN_VALVE_BODY    22  // Клапан отбора тела (медленный ШИМ)
#define PIN_VALVE_TAILS   32  // Клапан отбора хвостов (ВКЛ/ВЫКЛ)

// Параметры сервопривода (мкс при 50 Гц = 20 000 мкс период)
#define SERVO_MIN_US      600   // 0% (полностью пережато)
#define SERVO_MAX_US      2400  // 100% (полностью открыто)

// Период медленного ШИМ для клапанов отбора (мс)
#define VALVE_PWM_PERIOD_MS  4000

void actuatorsInit(void);
void actuatorsUpdate(const SystemState_t* st); // Вызывать в Task_ProcessAndSafety (каждые 50 мс)

#endif
