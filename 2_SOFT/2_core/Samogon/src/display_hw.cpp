#include "display_hw.h"
#include "mySPI_wrapper.h"

void hw_send_byte(uint8_t data, uint8_t is_data) {
    spi_cs_enable();
    
    if (is_data) {
        spi_dc_data();
    } else {
        spi_dc_command();
    }
    
    spi_transfer_byte(data);
    spi_cs_disable();
}