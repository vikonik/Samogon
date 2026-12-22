#ifndef MY_SPI_WRAPPER_H
#define MY_SPI_WRAPPER_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// ========== ПИНЫ (ЕДИНСТВЕННОЕ МЕСТО ОПРЕДЕЛЕНИЯ) ==========
#define PIN_MOSI    23
#define PIN_SCK     18
#define PIN_RESET   17
#define PIN_DC      16
#define PIN_CS      4

// ========== ФУНКЦИИ SPI ==========
void initSPI_cpp(void);
void spi_transfer_byte(uint8_t data);
void spi_transfer_bytes(uint8_t *data, uint16_t len);
void spi_cs_enable(void);
void spi_cs_disable(void);
void spi_dc_command(void);
void spi_dc_data(void);
void spi_reset_set(void);
void spi_reset_clear(void);
void delay_ms(uint32_t ms);

#ifdef __cplusplus
}
#endif

#endif