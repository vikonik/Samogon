#include <Arduino.h>
#include <math.h>
#include "uart_rx.h"

// Структура бинарного пакета от CH32V003 (21 байт)
// [0]=0xAA, [1]=0x55, [2..15]=7x int16 (T*100), [16..17]=uint16 (P*10), [18]=mask, [19]=crc8
#define PACKET_SIZE 20

static uint8_t  rxBuf[PACKET_SIZE];
static uint8_t  rxIdx = 0;
static uint32_t lastPacketMs = 0;

static uint8_t calcCRC8(const uint8_t* data, uint8_t len) {
    uint8_t crc = 0x00;
    for (uint8_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (uint8_t b = 0; b < 8; b++) {
            crc = (crc & 0x80) ? ((crc << 1) ^ 0x07) : (crc << 1);
        }
    }
    return crc;
}

void telemetryInit(void) {
#if !TELEMETRY_SIMULATION
    Serial2.begin(CH32_UART_BAUD, SERIAL_8N1, CH32_UART_RX_PIN, CH32_UART_TX_PIN);
#endif
    lastPacketMs = millis();
}

void telemetryUpdate(SystemState_t* st) {
    uint32_t now = millis();

#if TELEMETRY_SIMULATION
    // ============================================================
    // РЕЖИМ ЭМУЛЯЦИИ (пока комплектующие CH32V003 ещё в пути)
    // ============================================================
    static uint32_t simTimer = 0;
    if (now - simTimer < 500) return; // Обновляем раз в 0.5 сек
    simTimer = now;

    st->sensorsOnline = 7;
    st->atmPressure   = 758.4f;

    // Плавное колебание и рост температур для проверки карточек и графиков
    float wave = sinf(now / 4000.0f);

    if (st->contactorOn) {
        // Имитация нагрева куба до 88 C при включённом нагреве
        if (st->sensors[0].val < 88.5f) st->sensors[0].val += 0.15f;
        if (st->sensors[1].val < 88.1f) st->sensors[1].val += 0.14f;
    } else {
        // Медленное остывание при выключенном нагреве
        if (st->sensors[0].val > 24.0f) st->sensors[0].val -= 0.05f;
        if (st->sensors[1].val > 24.0f) st->sensors[1].val -= 0.05f;
    }

    st->sensors[2].val = 78.44f + wave * 0.18f; // Царга 1/3 (будет заходить в зелёную и красную зону!)
    st->sensors[3].val = 78.12f + wave * 0.05f; // Верх царги
    st->sensors[4].val = 14.20f;                // Вода ВХ
    st->sensors[5].val = 48.00f + wave * 4.50f; // Вода ВЫХ (тоже проверит переход через 52.0 C!)
    st->sensors[6].val = 25.40f + wave * 0.50f; // Носик ТСА

    // Если открыт один из рабочих экранов — просим перерисовать обновлённые цифры
    if (st->currentScreen == SCREEN_POTSTILL || 
        st->currentScreen == SCREEN_RECTIFICATION || 
        st->currentScreen == SCREEN_HOME) {
        st->needRedraw = true;
    }

#else
    // ============================================================
    // БОЕВОЙ ПРИЁМНИК ПАКЕТОВ ПО UART2 ОТ CH32V003
    // ============================================================
    while (Serial2.available() > 0) {
        uint8_t b = (uint8_t)Serial2.read();

        if (rxIdx == 0) {
            if (b == 0xAA) rxBuf[rxIdx++] = b;
        } else if (rxIdx == 1) {
            if (b == 0x55) rxBuf[rxIdx++] = b;
            else rxIdx = 0;
        } else {
            rxBuf[rxIdx++] = b;
            if (rxIdx >= PACKET_SIZE) {
                uint8_t crc = calcCRC8(rxBuf, PACKET_SIZE - 1);
                if (crc == rxBuf[PACKET_SIZE - 1]) {
                    // Пакет валиден! Разбираем 7 температур и давление
                    uint8_t mask = rxBuf[18];
                    uint8_t onlineCnt = 0;

                    for (uint8_t i = 0; i < 7; i++) {
                        int16_t rawT = (int16_t)((rxBuf[2 + i * 2] << 8) | rxBuf[3 + i * 2]);
                        if (mask & (1 << i)) {
                            st->sensors[i].val = (float)rawT / 100.0f;
                            onlineCnt++;
                        }
                    }

                    uint16_t rawP = (uint16_t)((rxBuf[16] << 8) | rxBuf[17]);
                    st->atmPressure   = (float)rawP / 10.0f;
                    st->sensorsOnline = onlineCnt;
                    lastPacketMs      = now;
                    st->needRedraw    = true;
                }
                rxIdx = 0;
            }
        }
    }

    // Контроль обрыва связи с CH32V003 (таймаут 3 секунды)
    if (now - lastPacketMs > 3000) {
        st->sensorsOnline = 0;
    }
#endif
}
