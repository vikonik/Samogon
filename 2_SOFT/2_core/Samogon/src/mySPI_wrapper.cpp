#include "mySPI_wrapper.h"
#include <Arduino.h>
#include <SPI.h>

// Глобальный объект SPI
static SPIClass spiVSPI = SPIClass(VSPI);

// ========== ИНИЦИАЛИЗАЦИЯ ==========
void initSPI_cpp(void) {
    Serial.begin(115200);
    
    // Инициализация SPI
    spiVSPI.begin(PIN_SCK, -1, PIN_MOSI, PIN_CS);
    
    // Настройка пинов
    pinMode(PIN_CS, OUTPUT);
    pinMode(PIN_DC, OUTPUT);
    pinMode(PIN_RESET, OUTPUT);
    
    // Начальное состояние
    digitalWrite(PIN_CS, HIGH);
    digitalWrite(PIN_DC, LOW);
    digitalWrite(PIN_RESET, HIGH);
    
    // Настройка параметров SPI
    spiVSPI.setFrequency(5000000);
    spiVSPI.setBitOrder(MSBFIRST);
    spiVSPI.setDataMode(SPI_MODE0);
    
    Serial.println("SPI initialized!");
}

// ========== SPI ПЕРЕДАЧА ==========
void spi_transfer_byte(uint8_t data) {
    spiVSPI.transfer(data);
}

// Отправка массива данных одной транзакцией
void spi_transfer_bytes(uint8_t *data, uint16_t len) {
    if (len == 0) return;
    
    // Используем аппаратную передачу массива
    // В Arduino SPI это делается через beginTransaction/endTransaction
    spiVSPI.beginTransaction(SPISettings(40000000, MSBFIRST, SPI_MODE0));
    //digitalWrite(PIN_CS, LOW);
    
    // ОТПРАВЛЯЕМ ВЕСЬ МАССИВ ЗА ОДИН РАЗ!
    // Это НЕ создает пауз между байтами
    spiVSPI.transferBytes(data, NULL, len);
    
    //digitalWrite(PIN_CS, HIGH);
    spiVSPI.endTransaction();
}

// ========== УПРАВЛЕНИЕ CS ==========
void spi_cs_enable(void) {
    digitalWrite(PIN_CS, LOW);
}

void spi_cs_disable(void) {
    digitalWrite(PIN_CS, HIGH);
}

// ========== УПРАВЛЕНИЕ DC ==========
void spi_dc_command(void) {
    digitalWrite(PIN_DC, LOW);
}

void spi_dc_data(void) {
    digitalWrite(PIN_DC, HIGH);
}

// ========== УПРАВЛЕНИЕ RESET ==========
void spi_reset_set(void) {
    digitalWrite(PIN_RESET, HIGH);
}

void spi_reset_clear(void) {
    digitalWrite(PIN_RESET, LOW);
}

// ========== ЗАДЕРЖКА ==========
void delay_ms(uint32_t ms) {
    delay(ms);
}