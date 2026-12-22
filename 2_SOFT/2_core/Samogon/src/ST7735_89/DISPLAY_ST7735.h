#ifndef DISPLAY_ST7735_H
#define DISPLAY_ST7735_H


//#include "stm32f0xx.h"                  // Device header
#include "../Font/fontInfo.h"
#include "../ui_theme.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ST7789 
//#define ST7735

// ============================================================
// РЕЖИМ КАДРОВОГО БУФЕРА (автоматически для ESP32, выкл для STM32F103)
// ============================================================
#if defined(ESP32)
  #define USE_FRAMEBUFFER
#endif

// ============================================================
// Подключаем палитру цвета для конкретного проекта (если есть)
// ui_theme.h положить в корень проекта
// ============================================================
#if defined(__has_include)
  #if __has_include("ui_theme.h")
    #include "ui_theme.h"
  #endif
#endif

// ============================================================
// Используемые цвета (по умолчанию)
// ============================================================
#define COLOR_RED  					0xf800
#define COLOR_GREEN					0x07e0
#define COLOR_BLUE 					0x001f
#define COLOR_WHITE					0xffff
#define COLOR_BLACK					0x0000
#define COLOR_YELLOW  				0xFFE0
#define COLOR_GRAY0   				0xEF7D   	
#define COLOR_GRAY1   				0x8410      	
#define COLOR_GRAY2   				0x4208

//#ifndef PFONE_COLOR
//  #define PFONE_COLOR              	COLOR_BLUE  //Цвет фона
//#endif

//#ifndef CURSOR_COLOR
//  #define CURSOR_COLOR             	COLOR_RED   //Подсветка выбранного курсора
//#endif


// ============================================================
// БИТЫ В РЕГИСТРЕ MADCTL (0x36)
// ============================================================
#define MY  7  // Отразить по вертикали
#define MX  6  // Отразить по горизонтали
#define MV  5  // Поменять местами X и Y
#define BGR 3  // Порядок цветов (BGR вместо RGB)

// ============================================================
// ОПРЕДЕЛЕНИЯ ОРИЕНТАЦИЙ
// ============================================================
#define PORTRET_NORMAL          	0
#define PORTRET_MIRROR_VERTIKAL 	1
#define PORTRET_MIRROR_HORISONTAL 	2
#define PORTRET_ROTATE_180      	3
#define ALBUM_ROTATE_RIGHT_90    	4
#define ALBUM_ROTATE_LEFT_90   		5
#define ALBUM_MIRROR            	6
#define ALBUM_FLIP              	7

// ============================================================
// РАЗМЕРЫ ДИСПЛЕЯ (физические)
// ============================================================
#define DISPLAY_PHYSICAL_WIDTH   240
#define DISPLAY_PHYSICAL_HEIGHT  320

// ============================================================
// ВЫБОР ОРИЕНТАЦИИ (измените здесь!)
// ============================================================
#define ORIENTATION  PORTRET_NORMAL

// ============================================================
// УСЛОВНАЯ КОМПИЛЯЦИЯ — В ПРОШИВКУ ПОПАДЁТ ТОЛЬКО ВЫБРАННОЕ
// ============================================================

#if (ORIENTATION == PORTRET_NORMAL)
    #define DIR_SETTING  ((0 << MY) | (0 << MX) | (0 << MV))  // 0x00
    #define DISPLAY_WIDTH   DISPLAY_PHYSICAL_WIDTH
    #define DISPLAY_HEIGHT  DISPLAY_PHYSICAL_HEIGHT
    #define ORIENTATION_NAME "Portrait Normal"

#elif (ORIENTATION == PORTRET_MIRROR_HORISONTAL)
    #define DIR_SETTING  ((0 << MY) | (1 << MX) | (0 << MV))  // 0x40
    #define DISPLAY_WIDTH   DISPLAY_PHYSICAL_WIDTH
    #define DISPLAY_HEIGHT  DISPLAY_PHYSICAL_HEIGHT
    #define ORIENTATION_NAME "Portrait Mirror H"

#elif (ORIENTATION == PORTRET_MIRROR_VERTIKAL)
    #define DIR_SETTING  ((1 << MY) | (0 << MX) | (0 << MV))  // 0x80
    #define DISPLAY_WIDTH   DISPLAY_PHYSICAL_WIDTH
    #define DISPLAY_HEIGHT  DISPLAY_PHYSICAL_HEIGHT
    #define ORIENTATION_NAME "Portrait Mirror V"

#elif (ORIENTATION == PORTRET_ROTATE_180)
    #define DIR_SETTING  ((1 << MY) | (1 << MX) | (0 << MV))  // 0xC0
    #define DISPLAY_WIDTH   DISPLAY_PHYSICAL_WIDTH
    #define DISPLAY_HEIGHT  DISPLAY_PHYSICAL_HEIGHT
    #define ORIENTATION_NAME "Portrait Rotate 180"

#elif (ORIENTATION == ALBUM_ROTATE_LEFT_90)
    #define DIR_SETTING  ((1 << MY) | (0 << MX) | (1 << MV))  // 0xA0
    #define DISPLAY_WIDTH   DISPLAY_PHYSICAL_HEIGHT
    #define DISPLAY_HEIGHT  DISPLAY_PHYSICAL_WIDTH
    #define ORIENTATION_NAME "Landscape Left (90° CW)"

#elif (ORIENTATION == ALBUM_ROTATE_RIGHT_90)
    #define DIR_SETTING  ((0 << MY) | (1 << MX) | (1 << MV))  // 0x60
    #define DISPLAY_WIDTH   DISPLAY_PHYSICAL_HEIGHT
    #define DISPLAY_HEIGHT  DISPLAY_PHYSICAL_WIDTH
    #define ORIENTATION_NAME "Landscape Right (90° CCW)"

#elif (ORIENTATION == ALBUM_MIRROR)
    #define DIR_SETTING  ((0 << MY) | (0 << MX) | (1 << MV))  // 0x20
    #define DISPLAY_WIDTH   DISPLAY_PHYSICAL_HEIGHT
    #define DISPLAY_HEIGHT  DISPLAY_PHYSICAL_WIDTH
    #define ORIENTATION_NAME "Landscape Mirror"

#elif (ORIENTATION == ALBUM_FLIP)
    #define DIR_SETTING  ((1 << MY) | (1 << MX) | (1 << MV))  // 0xE0
    #define DISPLAY_WIDTH   DISPLAY_PHYSICAL_HEIGHT
    #define DISPLAY_HEIGHT  DISPLAY_PHYSICAL_WIDTH
    #define ORIENTATION_NAME "Landscape Flip"

#else
    // Если ориентация не выбрана — портретная по умолчанию
    #define DIR_SETTING  ((0 << MY) | (0 << MX) | (0 << MV))  // 0x00
    #define DISPLAY_WIDTH   DISPLAY_PHYSICAL_WIDTH
    #define DISPLAY_HEIGHT  DISPLAY_PHYSICAL_HEIGHT
    #define ORIENTATION_NAME "Portrait Normal (Default)"

#endif

// ============================================================
// СТАРЫЕ ИМЕНА ДЛЯ СОВМЕСТИМОСТИ
// ============================================================
#define ST7735_X_SIZE  DISPLAY_WIDTH
#define ST7735_Y_SIZE  DISPLAY_HEIGHT

// ============================================================
// АДРЕСА РЕГИСТРОВ
// ============================================================
#define ST7735_NOP                                                      0x00
#define ST7735_SWRESET                                                  0x01
#define ST7735_RDDID                                                    0x04
#define ST7735_RDDST                                                    0x09 //
#define ST7735_SLPIN                                                    0x10
#define ST7735_SLPOUT                                                   0x11
#define ST7735_PTLON                                                    0x12
#define ST7735_NORON                                                    0x13
#define ST7735_INVOFF                                                   0x20  //Инверсия
#define ST7735_INVON                                                    0x21
#define ST7735_DISPOFF                                                  0x28
#define ST7735_DISPON                                                   0x29
#define ST7735_CASET                                                    0x2A  //Установить столбцы
#define ST7735_RASET                                                    0x2B  //Установить 
#define ST7735_RAMWR                                                    0x2C
#define ST7735_RAMRD                                                    0x2E
#define ST7735_PTLAR                                                    0x30
#define ST7735_COLMOD                                                   0x3A
#define ST7735_MADCTL                                                   0x36  //Ориентация дисплея

#define ST7735_FRMCTR1                                                  0xB1
#define ST7735_FRMCTR2                                                  0xB2
#define ST7735_FRMCTR3                                                  0xB3
#define ST7735_INVCTR                                                   0xB4
#define ST7735_DISSET5                                                  0xB6
#define ST7735_PWCTR1                                                   0xC0
#define ST7735_PWCTR2                                                   0xC1
#define ST7735_PWCTR3                                                   0xC2
#define ST7735_PWCTR4                                                   0xC3
#define ST7735_PWCTR5                                                   0xC4
#define ST7735_VMCTR1                                                   0xC5
#define ST7735_RDID1                                                    0xDA
#define ST7735_RDID2                                                    0xDB
#define ST7735_RDID3                                                    0xDC
#define ST7735_RDID4                                                    0xDD
#define ST7735_PWCTR6                                                   0xFC
#define ST7735_GMCTRP1                                                  0xE0
#define ST7735_GMCTRN1                                                  0xE1
#define ST7735_SPI_TIMEOUT                                              100

//Переключение комнда/данные
#define DATA                                                            1
#define COMMAND                                                         0


// ============================================================
// ТИПЫ ВЫРАВНИВАНИЯ
// ============================================================
typedef enum {
    ALIGN_LEFT    = 0,   // По левому краю
    ALIGN_CENTER  = 1,   // По центру
    ALIGN_RIGHT   = 2,   // По правому краю
    ALIGN_TOP     = 3,   // По верхнему краю
    ALIGN_MIDDLE  = 4,   // По центру по вертикали
    ALIGN_BOTTOM  = 5    // По нижнему краю
} align_t;

// ============================================================
// СТРУКТУРА ДЛЯ ОПИСАНИЯ ОБЛАСТИ ТЕКСТА
// ============================================================
typedef struct {
    uint16_t x;              // X начала области
    uint16_t y;              // Y начала области
    uint16_t width;          // Ширина области
    uint16_t height;         // Высота области
    uint8_t halign;          // Горизонтальное выравнивание (ALIGN_LEFT/CENTER/RIGHT)
    uint8_t valign;          // Вертикальное выравнивание (ALIGN_TOP/MIDDLE/BOTTOM)
    uint16_t color;          // Цвет текста
    uint16_t bg_color;       // Цвет фона
    const FONT_INFO *font;   // Шрифт
} text_area_t;


// ============================================================
// МАКРОСЫ ДЛЯ БЫСТРОГО ВЫВОДА ТЕКСТА
// ============================================================

// ===== ОСНОВНОЙ МАКРОС ДЛЯ ВЫВОДА ТЕКСТА =====
#define PRINT_TEXT(x, y, w, h, halign, valign, color, bg, font, text) \
    do { \
        text_area_t area = {x, y, w, h, halign, valign, color, bg, font}; \
        print_text_aligned(area, text); \
    } while(0)

#define PRINT_MULTILINE_TEXT(x, y, w, h, halign, valign, color, bg, font, text) \
    do { \
        text_area_t area = {x, y, w, h, halign, valign, color, bg, font}; \
        print_multiline_text_aligned(area, text); \
    } while(0)

// ============================================================
// ГОРИЗОНТАЛЬНОЕ ВЫРАВНИВАНИЕ
// ============================================================

// ===== ПО ЦЕНТРУ ГОРИЗОНТАЛЬНО И ВЕРТИКАЛЬНО =====
#define PRINT_CENTER(x, y, w, h, color, bg, font, text) \
    PRINT_TEXT(x, y, w, h, ALIGN_CENTER, ALIGN_MIDDLE, color, bg, font, text)

#define PRINT_MULTILINE_CENTER(x, y, w, h, color, bg, font, text) \
    PRINT_MULTILINE_TEXT(x, y, w, h, ALIGN_CENTER, ALIGN_MIDDLE, color, bg, font, text)

// ===== ПО ЛЕВОМУ КРАЮ, ВВЕРХУ =====
#define PRINT_LEFT(x, y, w, h, color, bg, font, text) \
    PRINT_TEXT(x, y, w, h, ALIGN_LEFT, ALIGN_TOP, color, bg, font, text)

#define PRINT_MULTILINE_LEFT(x, y, w, h, color, bg, font, text) \
    PRINT_MULTILINE_TEXT(x, y, w, h, ALIGN_LEFT, ALIGN_TOP, color, bg, font, text)

// ===== ПО ПРАВОМУ КРАЮ, ВВЕРХУ =====
#define PRINT_RIGHT(x, y, w, h, color, bg, font, text) \
    PRINT_TEXT(x, y, w, h, ALIGN_RIGHT, ALIGN_TOP, color, bg, font, text)

#define PRINT_MULTILINE_RIGHT(x, y, w, h, color, bg, font, text) \
    PRINT_MULTILINE_TEXT(x, y, w, h, ALIGN_RIGHT, ALIGN_TOP, color, bg, font, text)

// ===== ПО ЛЕВОМУ КРАЮ, ПО ЦЕНТРУ ВЕРТИКАЛЬНО =====
#define PRINT_LEFT_MIDDLE(x, y, w, h, color, bg, font, text) \
    PRINT_TEXT(x, y, w, h, ALIGN_LEFT, ALIGN_MIDDLE, color, bg, font, text)

#define PRINT_MULTILINE_LEFT_MIDDLE(x, y, w, h, color, bg, font, text) \
    PRINT_MULTILINE_TEXT(x, y, w, h, ALIGN_LEFT, ALIGN_MIDDLE, color, bg, font, text)

// ===== ПО ПРАВОМУ КРАЮ, ПО ЦЕНТРУ ВЕРТИКАЛЬНО =====
#define PRINT_RIGHT_MIDDLE(x, y, w, h, color, bg, font, text) \
    PRINT_TEXT(x, y, w, h, ALIGN_RIGHT, ALIGN_MIDDLE, color, bg, font, text)

#define PRINT_MULTILINE_RIGHT_MIDDLE(x, y, w, h, color, bg, font, text) \
    PRINT_MULTILINE_TEXT(x, y, w, h, ALIGN_RIGHT, ALIGN_MIDDLE, color, bg, font, text)

// ===== ПО ЛЕВОМУ КРАЮ, СНИЗУ =====
#define PRINT_LEFT_BOTTOM(x, y, w, h, color, bg, font, text) \
    PRINT_TEXT(x, y, w, h, ALIGN_LEFT, ALIGN_BOTTOM, color, bg, font, text)

#define PRINT_MULTILINE_LEFT_BOTTOM(x, y, w, h, color, bg, font, text) \
    PRINT_MULTILINE_TEXT(x, y, w, h, ALIGN_LEFT, ALIGN_BOTTOM, color, bg, font, text)

// ===== ПО ПРАВОМУ КРАЮ, СНИЗУ =====
#define PRINT_RIGHT_BOTTOM(x, y, w, h, color, bg, font, text) \
    PRINT_TEXT(x, y, w, h, ALIGN_RIGHT, ALIGN_BOTTOM, color, bg, font, text)

#define PRINT_MULTILINE_RIGHT_BOTTOM(x, y, w, h, color, bg, font, text) \
    PRINT_MULTILINE_TEXT(x, y, w, h, ALIGN_RIGHT, ALIGN_BOTTOM, color, bg, font, text)

// ===== ПО ЦЕНТРУ ГОРИЗОНТАЛЬНО, ВВЕРХУ =====
#define PRINT_CENTER_TOP(x, y, w, h, color, bg, font, text) \
    PRINT_TEXT(x, y, w, h, ALIGN_CENTER, ALIGN_TOP, color, bg, font, text)

#define PRINT_MULTILINE_CENTER_TOP(x, y, w, h, color, bg, font, text) \
    PRINT_MULTILINE_TEXT(x, y, w, h, ALIGN_CENTER, ALIGN_TOP, color, bg, font, text)

// ===== ПО ЦЕНТРУ ГОРИЗОНТАЛЬНО, СНИЗУ =====
#define PRINT_CENTER_BOTTOM(x, y, w, h, color, bg, font, text) \
    PRINT_TEXT(x, y, w, h, ALIGN_CENTER, ALIGN_BOTTOM, color, bg, font, text)

#define PRINT_MULTILINE_CENTER_BOTTOM(x, y, w, h, color, bg, font, text) \
    PRINT_MULTILINE_TEXT(x, y, w, h, ALIGN_CENTER, ALIGN_BOTTOM, color, bg, font, text)

// ============================================================
// МАКРОСЫ ДЛЯ ВСЕГО ЭКРАНА (ШИРИНА/ВЫСОТА АВТОМАТИЧЕСКИ)
// ============================================================

#define PRINT_CENTER_FULL(color, bg, font, text) \
    PRINT_CENTER(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT, color, bg, font, text)

#define PRINT_MULTILINE_CENTER_FULL(color, bg, font, text) \
    PRINT_MULTILINE_CENTER(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT, color, bg, font, text)

#define PRINT_LEFT_FULL(color, bg, font, text) \
    PRINT_LEFT(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT, color, bg, font, text)

#define PRINT_RIGHT_FULL(color, bg, font, text) \
    PRINT_RIGHT(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT, color, bg, font, text)
	
// ============================================================
// ===== УНИВЕРСАЛЬНОЕ ЧТЕНИЕ ИЗ FLASH =====
// ============================================================
#if defined(__AVR__)
    #include <avr/pgmspace.h>
    #define FONT_READ_BYTE(addr) pgm_read_byte(addr)
    #define FONT_READ_WORD(addr) pgm_read_word(addr)
    #define FONT_READ_DWORD(addr) pgm_read_dword(addr)
    #define FONT_READ_BUF(dst, src, len) memcpy_P(dst, src, len)
    
#elif defined(ESP32) || defined(ESP8266)
    #include <pgmspace.h>
    #define FONT_READ_BYTE(addr) pgm_read_byte(addr)
    #define FONT_READ_WORD(addr) pgm_read_word(addr)
    #define FONT_READ_DWORD(addr) pgm_read_dword(addr)
    #define FONT_READ_BUF(dst, src, len) memcpy_P(dst, src, len)
    
#else
    // STM32, RP2040, SAMD21 и другие
    #define FONT_READ_BYTE(addr) (*(const uint8_t*)(addr))
    #define FONT_READ_WORD(addr) (*(const uint16_t*)(addr))
    #define FONT_READ_DWORD(addr) (*(const uint32_t*)(addr))
    #define FONT_READ_BUF(dst, src, len) memcpy(dst, src, len)
#endif


void Reset(void);
void TFTInit(void);

void Area(unsigned int x0, unsigned int y0, unsigned int x1, unsigned int y1);
void TFTSingleColor(unsigned int color);
void flushScreen(void);

void clearScreen(void);
void writeChar(uint16_t x0, uint16_t y0, char c, uint16_t colorChar, uint16_t colorPfone, const FONT_INFO *fontInfo);
void writeString(uint16_t x0, uint16_t y0, const char *str, uint16_t colorChar, uint16_t colorPfone, const FONT_INFO *fontInfo);
void print_text_aligned(text_area_t area, const char *str);
void print_multiline_text_aligned(const text_area_t area, const char *str);
void drawImageRGB565(uint16_t x0, uint16_t y0, uint16_t width, uint16_t height, const uint16_t *data);
//void printMenuCursor(uint16_t x, uint16_t y, char *text, const FONT_INFO *TDFFont, uint16_t ForColor, uint16_t BackColor);
//void printChangeCursor(uint16_t x, uint16_t y, char *text, const FONT_INFO *TDFFont, uint16_t ForColor, uint16_t BackColor);
//void printSelectCursor(uint16_t x, uint16_t y, char *text, const FONT_INFO *TDFFont, uint16_t ForColor, uint16_t BackColor);
//void clrCurcor(uint16_t x, uint16_t y, char *text, const FONT_INFO *TDFFont, uint16_t ForColor, uint16_t BackColor);
//int putText(uint16_t x, uint16_t y, char *Str, const FONT_INFO *TDFFont, uint16_t ForColor, uint16_t BackColor);
void DrawPixel(uint16_t x0, uint16_t y0, unsigned int color);
void DrawLine(unsigned int x0, unsigned int y0, unsigned int x1, unsigned int y1, unsigned int color);
void drawLineH(unsigned char x0,unsigned char y0, unsigned char x1, unsigned int color);
void DrawRectangle(unsigned int x0, unsigned int y0, unsigned int x1, unsigned int y1, unsigned int color, unsigned char fill);
void DrawCircle(unsigned char x0, unsigned char y0, unsigned char R, unsigned int color, unsigned char fill);
void DrawTriangle(unsigned char x0, unsigned char y0, unsigned char x1, unsigned char y1, unsigned char x2, unsigned char y2, unsigned int color, unsigned char fill);
void BacklightInit(void);

void displaySleep(void);
void displayWakeUp(void);

//void _WriteChar5x7_scale(unsigned char x0,unsigned char y0,unsigned char s,unsigned int color, uint8_t scale, uint8_t ofsetY);
//void _WriteChar5x7(unsigned char x0,unsigned char y0,unsigned char s,unsigned int color);
//void WriteZZZ(unsigned char x0,unsigned char y0, unsigned int color);
//void writeSmalZZZ(unsigned char x0,unsigned char y0, unsigned int color);
//void writeDriop(unsigned char x0,unsigned char y0, unsigned int color);
//void writeSmalDriop(unsigned char x0,unsigned char y0, unsigned int color);
//void writeBattery(unsigned char x0,unsigned char y0, unsigned int color);

#ifdef __cplusplus
}
#endif
#endif
