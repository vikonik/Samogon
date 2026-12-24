#ifndef UART_RX_H
#define UART_RX_H

#include <stdint.h>
#include <stdbool.h>
#include "../Screen/app_types.h"

// 1 = эмуляция датчиков на столе (пока не приехал CH32V003), 0 = реальный приём по UART2
#define TELEMETRY_SIMULATION  1

// Пины UART2 для связи с CH32V003 (TX можно не подключать, если связь односторонняя)
#define CH32_UART_RX_PIN      25
#define CH32_UART_TX_PIN      26
#define CH32_UART_BAUD        115200

void telemetryInit(void);
void telemetryUpdate(SystemState_t* st); // Вызывать в Task_ProcessAndSafety (каждые 50 мс)

#endif
