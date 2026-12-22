#ifndef DISPLAY_HW_H
#define DISPLAY_HW_H

#include <stdint.h>
#include "mySPI_wrapper.h"  // <-- Берём пины отсюда

#ifdef __cplusplus
extern "C" {
#endif

// Алиасы для удобства (опционально)
//#define HW_CS_ENABLE()     spi_cs_enable()
//#define HW_CS_DISABLE()    spi_cs_disable()
//#define HW_DC_COMMAND()    spi_dc_command()
//#define HW_DC_DATA()       spi_dc_data()
//#define HW_RESET_SET()     spi_reset_set()
//#define HW_RESET_CLEAR()   spi_reset_clear()
//#define HW_SPI_TRANSFER(x) spi_transfer_byte(x)
//#define HW_DELAY_MS(x)     delay_ms(x)

// ========== КОМБИНИРОВАННЫЕ ФУНКЦИИ ==========
void hw_send_byte(uint8_t data, uint8_t is_data);

#ifdef __cplusplus
}
#endif

#endif