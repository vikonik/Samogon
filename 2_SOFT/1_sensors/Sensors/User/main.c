#include "ch32v00x.h"

// =========================================================
// 1. §¬§¡§²§´§¡ §±§°§¥§¬§­§À§¹§¦§¯§ª§Á §¥§¡§´§¹§ª§¬§°§£ §´§¦§®§±§¦§²§¡§´§µ§²§½ (DS18B20)
// =========================================================
typedef struct {
    GPIO_TypeDef* port;
    uint16_t pin;
} TempSensorPin_t;

// §­§Ö§Ô§Ü§à §Þ§Ñ§ã§ê§ä§Ñ§Ò§Ú§â§å§Ö§Þ§Ñ§ñ §ã§ä§â§å§Ü§ä§å§â§Ñ: §Þ§Ö§ß§ñ§Û§ä§Ö §á§à§â§ä§í/§á§Ú§ß§í §Ú§Ý§Ú §Õ§à§Ò§Ñ§Ó§Ý§ñ§Û§ä§Ö §Õ§Ñ§ä§é§Ú§Ü§Ú
static const TempSensorPin_t sensorMap[] = {
    { GPIOC, GPIO_Pin_0 }, // 0: §¨§Ú§Õ§Ü§à§ã§ä§î §Ó §Ò§Ñ§Ü§Ö
    { GPIOC, GPIO_Pin_3 }, // 1: §¬§â§í§ê§Ü§Ñ §Ò§Ñ§Ü§Ñ (§á§Ñ§â)
    { GPIOC, GPIO_Pin_4 }, // 2: §¯§Ú§Ø§ß§ñ§ñ §ä§â§Ö§ä§î §è§Ñ§â§Ô§Ú (1/3)
    { GPIOC, GPIO_Pin_5 }, // 3: §£§Ö§â§ç §è§Ñ§â§Ô§Ú (§å§Ù§Ö§Ý §à§ä§Ò§à§â§Ñ)
    { GPIOC, GPIO_Pin_6 }, // 4: §£§à§Õ§Ñ §Ó§ç§à§Õ
    { GPIOC, GPIO_Pin_7 }, // 5: §£§à§Õ§Ñ §Ó§í§ç§à§Õ
    { GPIOD, GPIO_Pin_4 }  // 6: §¯§à§ã§Ú§Ü §´§³§¡
};

// §±§à§ã§é§Ú§ä§Ñ§Ö§Þ §Ü§à§Ý§Ú§é§Ö§ã§ä§Ó§à §Õ§Ñ§ä§é§Ú§Ü§à§Ó
#define NUM_TEMP_SENSORS (sizeof(sensorMap) / sizeof(sensorMap[0]))

// =========================================================
// 2. §¬§°§¯§³§´§¡§¯§´§½ §¶§ª§­§¾§´§²§¡§¸§ª§ª §ª §±§²§°§´§°§¬§°§­§¡ UART
// =========================================================
#define FILTER_SIZE       4
#define SEND_INTERVAL_MS  1000
#define ERR_VALUE_U16     0xFFFF
#define BMP280_ADDR       (0x76 << 1) // 7-§Ò§Ú§ä§ß§í§Û §Ñ§Õ§â§Ö§ã 0x76 (§Ö§ã§Ý§Ú 0x77 -> (0x77 << 1))

typedef struct {
    uint16_t buffer[FILTER_SIZE];
    uint8_t  count;
    uint8_t  index;
    uint16_t filteredValue;
} SensorFilter_t;

static SensorFilter_t tempFilters[NUM_TEMP_SENSORS];
static SensorFilter_t pressFilter;

typedef enum {
    DS_START_CONVERT = 0,
    DS_WAIT_CONVERT,
    DS_READ_ALL
} DsState_t;

static DsState_t dsState = DS_START_CONVERT;
static uint32_t dsTimer = 0;
static uint32_t uartTimer = 0;

// §¬§Ñ§Ý§Ú§Ò§â§à§Ó§à§é§ß§í§Ö §Ü§à§ï§æ§æ§Ú§è§Ú§Ö§ß§ä§í BMP280
static uint16_t dig_T1;
static int16_t  dig_T2, dig_T3;
static uint16_t dig_P1;
static int16_t  dig_P2, dig_P3, dig_P4, dig_P5, dig_P6, dig_P7, dig_P8, dig_P9;
static uint8_t  bmpReady = 0;

// =========================================================
// 3. §³§ª§³§´§¦§®§¯§°§¦ §£§²§¦§®§Á (millis §ª §´§°§¹§¯§½§« delay_us §±§° SysTick)
// =========================================================
static volatile uint32_t sysMillis = 0;

void SysTick_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void SysTick_Handler(void) {
    SysTick->SR = 0;
    sysMillis++;
}

void SysTick_Init(void) {
    // SystemCoreClock = 48 §®§¤§è (§á§à §å§Þ§à§Ý§é§Ñ§ß§Ú§ð §Ó CH32V003). §±§â§Ö§â§í§Ó§Ñ§ß§Ú§Ö 1 §â§Ñ§Ù §Ó 1 §Þ§ã.
    SysTick->SR   = 0;
    SysTick->CTLR = 0;
    SysTick->CNT  = 0;
    SysTick->CMP  = (SystemCoreClock / 1000) - 1;
    SysTick->CTLR = (1 << 0) | (1 << 1) | (1 << 2) | (1 << 3); // STE | STIE | STCLK(HCLK) | STRE
    NVIC_EnableIRQ(SysTicK_IRQn);
}

static inline uint32_t millis(void) {
    return sysMillis;
}

static void delay_us(uint32_t us) {
    uint32_t ticks = us * (SystemCoreClock / 1000000);
    uint32_t start = SysTick->CNT;
    uint32_t cmp   = SysTick->CMP + 1;
    while (1) {
        uint32_t now = SysTick->CNT;
        uint32_t elapsed = (now >= start) ? (now - start) : (cmp - start + now);
        if (elapsed >= ticks) break;
    }
}

// =========================================================
// 4. §¥§²§¡§«§£§¦§² 1-WIRE (BIT-BANGING OPEN-DRAIN)
// =========================================================
static inline void owLow(const TempSensorPin_t* s) {
    s->port->BCR = s->pin;
}

static inline void owRelease(const TempSensorPin_t* s) {
    s->port->BSHR = s->pin;
}

static inline uint8_t owRead(const TempSensorPin_t* s) {
    return (s->port->INDR & s->pin) ? 1 : 0;
}

static uint8_t owReset(const TempSensorPin_t* s) {
    owLow(s);
    delay_us(480);
    owRelease(s);
    delay_us(70);
    uint8_t presence = !owRead(s);
    delay_us(410);
    return presence;
}

static void owWriteBit(const TempSensorPin_t* s, uint8_t bit) {
    __disable_irq();
    owLow(s);
    if (bit) {
        delay_us(6);
        owRelease(s);
        delay_us(64);
    } else {
        delay_us(60);
        owRelease(s);
        delay_us(10);
    }
    __enable_irq();
}

static uint8_t owReadBit(const TempSensorPin_t* s) {
    __disable_irq();
    owLow(s);
    delay_us(3);
    owRelease(s);
    delay_us(10);
    uint8_t bit = owRead(s);
    delay_us(53);
    __enable_irq();
    return bit;
}

static void owWriteByte(const TempSensorPin_t* s, uint8_t byte) {
    for (uint8_t i = 0; i < 8; i++) {
        owWriteBit(s, byte & 0x01);
        byte >>= 1;
    }
}

static uint8_t owReadByte(const TempSensorPin_t* s) {
    uint8_t byte = 0;
    for (uint8_t i = 0; i < 8; i++) {
        byte >>= 1;
        if (owReadBit(s)) byte |= 0x80;
    }
    return byte;
}

// =========================================================
// 5. §¶§ª§­§¾§´§² §³§¬§°§­§¾§©§Á§»§¦§¤§° §³§²§¦§¥§¯§¦§¤§°
// =========================================================
static void updateFilter(SensorFilter_t* f, uint16_t rawVal) {
    if (rawVal == ERR_VALUE_U16) {
        f->count = 0;
        f->index = 0;
        f->filteredValue = ERR_VALUE_U16;
        return;
    }
    f->buffer[f->index] = rawVal;
    f->index = (f->index + 1) % FILTER_SIZE;
    if (f->count < FILTER_SIZE) f->count++;

    uint32_t sum = 0;
    for (uint8_t i = 0; i < f->count; i++) {
        sum += f->buffer[i];
    }
    f->filteredValue = (uint16_t)(sum / f->count);
}

// =========================================================
// 6. §¡§±§±§¡§²§¡§´§¯§½§« I2C §ª §¢§¡§²§°§®§¦§´§² BMP280 (PC1=SDA, PC2=SCL)
// =========================================================
static void I2C1_HardInit(void) {
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);

    GPIO_InitTypeDef gpio = {0};
    gpio.GPIO_Pin   = GPIO_Pin_1 | GPIO_Pin_2;
    gpio.GPIO_Mode  = GPIO_Mode_AF_OD;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &gpio);

    I2C_InitTypeDef i2c = {0};
    i2c.I2C_ClockSpeed          = 100000; // 100 §Ü§¤§è
    i2c.I2C_Mode                = I2C_Mode_I2C;
    i2c.I2C_DutyCycle           = I2C_DutyCycle_2;
    i2c.I2C_OwnAddress1         = 0x00;
    i2c.I2C_Ack                 = I2C_Ack_Enable;
    i2c.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
    I2C_Init(I2C1, &i2c);
    I2C_Cmd(I2C1, ENABLE);
}

static uint8_t I2C_WaitEvent(uint32_t event) {
    uint32_t timeout = 10000;
    while (!I2C_CheckEvent(I2C1, event)) {
        if (--timeout == 0) {
            I2C_GenerateSTOP(I2C1, ENABLE);
            return 0;
        }
    }
    return 1;
}

static uint8_t BMP_WriteReg(uint8_t reg, uint8_t val) {
    I2C_GenerateSTART(I2C1, ENABLE);
    if (!I2C_WaitEvent(I2C_EVENT_MASTER_MODE_SELECT)) return 0;

    I2C_Send7bitAddress(I2C1, BMP280_ADDR, I2C_Direction_Transmitter);
    if (!I2C_WaitEvent(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED)) return 0;

    I2C_SendData(I2C1, reg);
    if (!I2C_WaitEvent(I2C_EVENT_MASTER_BYTE_TRANSMITTED)) return 0;

    I2C_SendData(I2C1, val);
    if (!I2C_WaitEvent(I2C_EVENT_MASTER_BYTE_TRANSMITTED)) return 0;

    I2C_GenerateSTOP(I2C1, ENABLE);
    return 1;
}

static uint8_t BMP_ReadBytes(uint8_t reg, uint8_t* buf, uint8_t len) {
    I2C_GenerateSTART(I2C1, ENABLE);
    if (!I2C_WaitEvent(I2C_EVENT_MASTER_MODE_SELECT)) return 0;

    I2C_Send7bitAddress(I2C1, BMP280_ADDR, I2C_Direction_Transmitter);
    if (!I2C_WaitEvent(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED)) return 0;

    I2C_SendData(I2C1, reg);
    if (!I2C_WaitEvent(I2C_EVENT_MASTER_BYTE_TRANSMITTED)) return 0;

    I2C_GenerateSTART(I2C1, ENABLE);
    if (!I2C_WaitEvent(I2C_EVENT_MASTER_MODE_SELECT)) return 0;

    I2C_Send7bitAddress(I2C1, BMP280_ADDR, I2C_Direction_Receiver);
    if (!I2C_WaitEvent(I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED)) return 0;

    for (uint8_t i = 0; i < len; i++) {
        if (i == len - 1) {
            I2C_AcknowledgeConfig(I2C1, DISABLE);
            I2C_GenerateSTOP(I2C1, ENABLE);
        }
        if (!I2C_WaitEvent(I2C_EVENT_MASTER_BYTE_RECEIVED)) {
            I2C_AcknowledgeConfig(I2C1, ENABLE);
            return 0;
        }
        buf[i] = I2C_ReceiveData(I2C1);
    }
    I2C_AcknowledgeConfig(I2C1, ENABLE);
    return 1;
}

static uint8_t initBMP280(void) {
    uint8_t id = 0;
    if (!BMP_ReadBytes(0xD0, &id, 1) || id != 0x58) return 0;

    uint8_t cal[24];
    if (!BMP_ReadBytes(0x88, cal, 24)) return 0;

    dig_T1 = (uint16_t)(cal[1] << 8) | cal[0];
    dig_T2 = (int16_t)(cal[3] << 8)  | cal[2];
    dig_T3 = (int16_t)(cal[5] << 8)  | cal[4];
    dig_P1 = (uint16_t)(cal[7] << 8) | cal[6];
    dig_P2 = (int16_t)(cal[9] << 8)  | cal[8];
    dig_P3 = (int16_t)(cal[11] << 8) | cal[10];
    dig_P4 = (int16_t)(cal[13] << 8) | cal[12];
    dig_P5 = (int16_t)(cal[15] << 8) | cal[14];
    dig_P6 = (int16_t)(cal[17] << 8) | cal[16];
    dig_P7 = (int16_t)(cal[19] << 8) | cal[18];
    dig_P8 = (int16_t)(cal[21] << 8) | cal[20];
    dig_P9 = (int16_t)(cal[23] << 8) | cal[22];

    if (!BMP_WriteReg(0xF4, 0x2F)) return 0; // Normal mode, oversampling x4
    if (!BMP_WriteReg(0xF5, 0x10)) return 0; // Standby 62.5 ms, IIR x4
    return 1;
}

static uint16_t readPressureMmHg10(void) {
    if (!bmpReady) return ERR_VALUE_U16;

    uint8_t data[6];
    if (!BMP_ReadBytes(0xF7, data, 6)) {
        bmpReady = 0;
        return ERR_VALUE_U16;
    }

    int32_t adc_P = ((uint32_t)data[0] << 12) | ((uint32_t)data[1] << 4) | (data[2] >> 4);
    int32_t adc_T = ((uint32_t)data[3] << 12) | ((uint32_t)data[4] << 4) | (data[5] >> 4);

    int32_t var1 = ((((adc_T >> 3) - ((int32_t)dig_T1 << 1))) * ((int32_t)dig_T2)) >> 11;
    int32_t var2 = (((((adc_T >> 4) - ((int32_t)dig_T1)) * ((adc_T >> 4) - ((int32_t)dig_T1))) >> 12) * ((int32_t)dig_T3)) >> 14;
    int32_t t_fine = var1 + var2;

    int64_t p_var1 = ((int64_t)t_fine) - 128000;
    int64_t p_var2 = p_var1 * p_var1 * (int64_t)dig_P6;
    p_var2 = p_var2 + ((p_var1 * (int64_t)dig_P5) << 17);
    p_var2 = p_var2 + (((int64_t)dig_P4) << 35);
    p_var1 = ((p_var1 * p_var1 * (int64_t)dig_P3) >> 8) + ((p_var1 * (int64_t)dig_P2) << 12);
    p_var1 = (((((int64_t)1) << 47) + p_var1)) * ((int64_t)dig_P1) >> 33;
    if (p_var1 == 0) return ERR_VALUE_U16;
    int64_t p = 1048576 - adc_P;
    p = (((p << 31) - p_var2) * 3125) / p_var1;
    p_var1 = (((int64_t)dig_P9) * (p >> 13) * (p >> 13)) >> 25;
    p_var2 = (((int64_t)dig_P8) * p) >> 19;
    p = ((p + p_var1 + p_var2) >> 8) + (((int64_t)dig_P7) << 4);
    uint32_t pa = (uint32_t)(p >> 8);
    return (uint16_t)((pa * 75ULL) / 1000ULL); // §Þ§Þ §â§ä. §ã§ä. * 10
}

// =========================================================
// 7. §°§¥§¯§°§±§²§°§£§°§¥§¯§°§« HALF-DUPLEX UART (PD5, 115200)
// =========================================================
static void UART1_HalfDuplexInit(void) {
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD | RCC_APB2Periph_USART1, ENABLE);
	GPIO_InitTypeDef gpio = {0};
	gpio.GPIO_Pin   = GPIO_Pin_5;
	gpio.GPIO_Mode  = GPIO_Mode_AF_OD; // Open-Drain §Õ§Ý§ñ §à§Ò§ë§Ö§Û §ê§Ú§ß§í 3.3 §£
	gpio.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOD, &gpio);
	USART_InitTypeDef usart = {0};
	usart.USART_BaudRate            = 115200;
	usart.USART_WordLength          = USART_WordLength_8b;
	usart.USART_StopBits            = USART_StopBits_1;
	usart.USART_Parity              = USART_Parity_No;
	usart.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	usart.USART_Mode                = USART_Mode_Tx | USART_Mode_Rx;
	USART_Init(USART1, &usart);
	USART_HalfDuplexCmd(USART1, ENABLE);
	USART_Cmd(USART1, ENABLE);
}

static void UART1_SendByte(uint8_t b) {
	while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
	USART_SendData(USART1, b);
}

static void sendUartPacket(void) {
	uint8_t packet[4 + NUM_TEMP_SENSORS * 2 + 2];
	uint8_t idx = 0;
	// 1. §©§Ñ§Ô§à§Ý§à§Ó§à§Ü §ß§Ñ§é§Ñ§Ý§Ñ §á§Ñ§Ü§Ö§ä§Ñ
	packet[idx++] = 0xAA;
	packet[idx++] = 0x55;
	// 2. §¬§à§Ý§Ú§é§Ö§ã§ä§Ó§à §Õ§Ñ§ä§é§Ú§Ü§à§Ó §ä§Ö§Þ§á§Ö§â§Ñ§ä§å§â§í (uint8_t)
	packet[idx++] = (uint8_t)NUM_TEMP_SENSORS;
	// 3. §¥§Ñ§ß§ß§í§Ö §á§à §Ü§Ñ§Ø§Õ§à§Þ§å §Õ§Ñ§ä§é§Ú§Ü§å (uint16_t Little-Endian)
	for (uint8_t i = 0; i < NUM_TEMP_SENSORS; i++) {
	uint16_t val = tempFilters[i].filteredValue;
	packet[idx++] = (uint8_t)(val & 0xFF);
	packet[idx++] = (uint8_t)((val >> 8) & 0xFF);
}
// 4. §¥§Ñ§Ó§Ý§Ö§ß§Ú§Ö BMP280 (uint16_t Little-Endian)
	uint16_t press = pressFilter.filteredValue;
	packet[idx++] = (uint8_t)(press & 0xFF);
	packet[idx++] = (uint8_t)((press >> 8) & 0xFF);
// 5. §¬§à§ß§ä§â§à§Ý§î§ß§Ñ§ñ §ã§å§Þ§Þ§Ñ XOR
    uint8_t crc = 0;
	for (uint8_t i = 0; i < idx; i++) {
		crc ^= packet[i];
	}
	packet[idx++] = crc;
	// §°§ä§á§â§Ñ§Ó§Ü§Ñ §á§Ñ§Ü§Ö§ä§Ñ §á§à §à§Õ§ß§à§á§â§à§Ó§à§Õ§ß§à§Û §Ý§Ú§ß§Ú§Ú
	for (uint8_t i = 0; i < idx; i++) {
	    UART1_SendByte(packet[i]);
	}
	while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
}
// =========================================================
// 8. §´§°§¹§¬§¡ §£§·§°§¥§¡ MAIN
// =========================================================
int main(void) {
	SystemCoreClockUpdate();
	SysTick_Init();
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD, ENABLE);
	GPIO_InitTypeDef gpio = {0};
	gpio.GPIO_Mode  = GPIO_Mode_Out_OD;
	gpio.GPIO_Speed = GPIO_Speed_50MHz;
	for (uint8_t i = 0; i < NUM_TEMP_SENSORS; i++) {
		gpio.GPIO_Pin = sensorMap[i].pin;
		GPIO_Init(sensorMap[i].port, &gpio);
		owRelease(&sensorMap[i]);
		tempFilters[i].filteredValue = ERR_VALUE_U16;
	}	
	pressFilter.filteredValue = ERR_VALUE_U16;
	I2C1_HardInit();
	bmpReady = initBMP280();
	UART1_HalfDuplexInit();
	while (1) {
		uint32_t now = millis();
		// §¡. §¯§Ö§Ò§Ý§à§Ü§Ú§â§å§ð§ë§Ú§Û §è§Ú§Ü§Ý §à§á§â§à§ã§Ñ §Ó§ã§Ö§ç §Õ§Ñ§ä§é§Ú§Ü§à§Ó
		switch (dsState) {
			case DS_START_CONVERT:
				for (uint8_t i = 0; i < NUM_TEMP_SENSORS; i++) {
					if (owReset(&sensorMap[i])) {
						owWriteByte(&sensorMap[i], 0xCC); // Skip ROM
						owWriteByte(&sensorMap[i], 0x44); // Convert T
					}
				}
				dsTimer = now;
				dsState = DS_WAIT_CONVERT;
				break;
				case DS_WAIT_CONVERT:
				if (now - dsTimer >= 760) {
					dsState = DS_READ_ALL;
				}
				break;
			case DS_READ_ALL:
				for (uint8_t i = 0; i < NUM_TEMP_SENSORS; i++) {
					if (owReset(&sensorMap[i])) {
						owWriteByte(&sensorMap[i], 0xCC); // Skip ROM
						owWriteByte(&sensorMap[i], 0xBE); // Read Scratchpad
						uint8_t lsb = owReadByte(&sensorMap[i]);
						uint8_t msb = owReadByte(&sensorMap[i]);
						int16_t rawTemp = (int16_t)((msb << 8) | lsb);
						if (rawTemp == 1360) { // §°§ê§Ú§Ò§Ü§Ñ §ã§Ò§â§à§ã§Ñ +85.0 ¡ãC
							updateFilter(&tempFilters[i], ERR_VALUE_U16);
						} 
						else {
							int32_t scaled = ((int32_t)rawTemp * 25) / 4 + 10000;
							if (scaled >= 0 && scaled < 65000) {
								updateFilter(&tempFilters[i], (uint16_t)scaled);
							}
                            else {
								updateFilter(&tempFilters[i], ERR_VALUE_U16);
							}
						}
					} 
					else {
						updateFilter(&tempFilters[i], ERR_VALUE_U16);
					}
				}
				if (!bmpReady) bmpReady = initBMP280();
				updateFilter(&pressFilter, readPressureMmHg10());
				dsState = DS_START_CONVERT;
				break;
		}
		// §¢. §¡§ã§Ú§ß§ç§â§à§ß§ß§Ñ§ñ §à§ä§á§â§Ñ§Ó§Ü§Ñ §á§Ñ§Ü§Ö§ä§Ñ §Ó UART 1 §â§Ñ§Ù §Ó §ã§Ö§Ü§å§ß§Õ§å
		if (now - uartTimer >= SEND_INTERVAL_MS) {
		uartTimer = now;
		sendUartPacket();
		}
	}
}