#include <stdlib.h>
#include <string.h>
#include "DISPLAY_ST7735.h"
#include "../mySPI_wrapper.h"

#ifdef USE_FRAMEBUFFER
  // Вариант для ESP32: две половины экрана по 76 800 байт
  #define HALF_H     (DISPLAY_HEIGHT / 2)
  #define HALF_BYTES ((size_t)DISPLAY_WIDTH * HALF_H * sizeof(uint16_t))

  static uint16_t *fbTop = NULL;
  static uint16_t *fbBot = NULL;

  static void initFrameBuffer(void) {
      if (fbTop == NULL) fbTop = (uint16_t *)malloc(HALF_BYTES);
      if (fbBot == NULL) fbBot = (uint16_t *)malloc(HALF_BYTES);
  }

  static inline uint16_t* getPixelPtr(uint16_t x, uint16_t y) {
      if (y < HALF_H) return fbTop ? &fbTop[y * DISPLAY_WIDTH + x] : NULL;
      else            return fbBot ? &fbBot[(y - HALF_H) * DISPLAY_WIDTH + x] : NULL;
  }
#else
  // Вариант для STM32F103: компактный общий буфер 256 байт в SRAM
  #define TFT_DMA_BUF_SIZE 256
  static uint8_t tft_dma_buf[TFT_DMA_BUF_SIZE];
  static void initFrameBuffer(void) {}
#endif



/*****************************Низкоуровневые команды***************************/
void DISPLAY_CS_Enable(void) {
    spi_cs_enable();
}

void DISPLAY_CS_Disable(void) {
    spi_cs_disable();
}

void DISPLAY_sendByte(unsigned char sendData, unsigned char com) {
    DISPLAY_CS_Enable();
    if (com == 0) spi_dc_command();
    else spi_dc_data();
    spi_transfer_byte(sendData);
    DISPLAY_CS_Disable();
}

void _DISPLAY_sendByte(unsigned char sendData, unsigned char com) {
    spi_dc_data();
    spi_transfer_byte(sendData);
}

void Reset(void) {
    DISPLAY_CS_Enable();
    delay_ms(100);
    DISPLAY_CS_Disable();
    delay_ms(100);
}

void OutColor(unsigned int color) {
    DISPLAY_CS_Enable();
    _DISPLAY_sendByte((color >> 8), DATA);
    _DISPLAY_sendByte((color & 0xFF), DATA);
    DISPLAY_CS_Disable();
}

void TFTInit() {
    initFrameBuffer();

    // ===== 1. АППАРАТНЫЙ СБРОС =====
    spi_reset_clear();
    delay_ms(50);
    spi_reset_set();
    delay_ms(120);

    DISPLAY_CS_Disable();
    delay_ms(20);

    // ===== 2. ПРОГРАММНЫЙ СБРОС И ВЫХОД ИЗ СНА =====
    DISPLAY_sendByte(0x01, 0);  // SWRESET
    delay_ms(150);

    DISPLAY_sendByte(0x11, 0);  // SLPOUT
    delay_ms(120);

    // ===== 3. ФОРМАТ ЦВЕТА И ОРИЕНТАЦИЯ =====
    DISPLAY_sendByte(0x3A, 0);  // COLMOD: 16 бит/пиксель (RGB565)
    DISPLAY_sendByte(0x55, 1);
    delay_ms(10);

    DISPLAY_sendByte(0x36, 0);  // MADCTL
    DISPLAY_sendByte(DIR_SETTING, 1);

    // ===== 4. НАСТРОЙКИ ПИТАНИЯ И КОНТРАСТА ST7789V =====
    DISPLAY_sendByte(0xB2, 0);
    DISPLAY_sendByte(0x0C, 1);
    DISPLAY_sendByte(0x0C, 1);
    DISPLAY_sendByte(0x00, 1);
    DISPLAY_sendByte(0x33, 1);
    DISPLAY_sendByte(0x33, 1);

    DISPLAY_sendByte(0xB7, 0);
    DISPLAY_sendByte(0x35, 1);

    DISPLAY_sendByte(0xBB, 0);
    DISPLAY_sendByte(0x19, 1);

    DISPLAY_sendByte(0xC0, 0);
    DISPLAY_sendByte(0x2C, 1);

    DISPLAY_sendByte(0xC2, 0);
    DISPLAY_sendByte(0x01, 1);

    DISPLAY_sendByte(0xC3, 0);
    DISPLAY_sendByte(0x12, 1);

    DISPLAY_sendByte(0xC4, 0);
    DISPLAY_sendByte(0x20, 1);

    DISPLAY_sendByte(0xC6, 0);
    DISPLAY_sendByte(0x0F, 1);

    DISPLAY_sendByte(0xD0, 0);
    DISPLAY_sendByte(0xA4, 1);
    DISPLAY_sendByte(0xA1, 1);

    // ===== 5. ИНВЕРСИЯ IPS И ВКЛЮЧЕНИЕ ДИСПЛЕЯ =====
    DISPLAY_sendByte(0x21, 0);  // INVON
    delay_ms(10);

    DISPLAY_sendByte(0x13, 0);  // NORON
    delay_ms(10);

    DISPLAY_sendByte(0x29, 0);  // DISPON
    delay_ms(50);

    clearScreen();
    flushScreen();
}

void TFTSingleColor(unsigned int color) {
#ifdef USE_FRAMEBUFFER
    if (fbTop == NULL || fbBot == NULL) initFrameBuffer();
    uint16_t swapped = (uint16_t)((color >> 8) | (color << 8));
    uint32_t halfPixels = (uint32_t)DISPLAY_WIDTH * HALF_H;
    if (fbTop) for (uint32_t i = 0; i < halfPixels; i++) fbTop[i] = swapped;
    if (fbBot) for (uint32_t i = 0; i < halfPixels; i++) fbBot[i] = swapped;
#else
    DrawRectangle(0, 0, DISPLAY_WIDTH - 1, DISPLAY_HEIGHT - 1, color, 1);
#endif
}

void clearScreen(void) {
    TFTSingleColor(PFONE_COLOR);
}

void Area(unsigned int x0, unsigned int y0, unsigned int x1, unsigned int y1) {
    uint8_t coords[4];

    DISPLAY_CS_Enable();
    spi_dc_command();
    spi_transfer_byte(0x2A);
    spi_dc_data();
    coords[0] = (uint8_t)(x0 >> 8);
    coords[1] = (uint8_t)(x0 & 0xFF);
    coords[2] = (uint8_t)(x1 >> 8);
    coords[3] = (uint8_t)(x1 & 0xFF);
    spi_transfer_bytes(coords, 4);

    spi_dc_command();
    spi_transfer_byte(0x2B);
    spi_dc_data();
    coords[0] = (uint8_t)(y0 >> 8);
    coords[1] = (uint8_t)(y0 & 0xFF);
    coords[2] = (uint8_t)(y1 >> 8);
    coords[3] = (uint8_t)(y1 & 0xFF);
    spi_transfer_bytes(coords, 4);

    spi_dc_command();
    spi_transfer_byte(0x2C);
    DISPLAY_CS_Disable();
}

void DrawPixel(uint16_t x0, uint16_t y0, unsigned int color) {
    if (x0 >= DISPLAY_WIDTH || y0 >= DISPLAY_HEIGHT) return;
#ifdef USE_FRAMEBUFFER
    uint16_t *p = getPixelPtr(x0, y0);
    if (p) *p = (uint16_t)((color >> 8) | (color << 8));
#else
    Area(x0, y0, x0, y0);
    OutColor(color);
#endif
}

static uint8_t utf8_next_char(const char **str, const FONT_INFO *font) {
    unsigned char c = (unsigned char)(**str);
    (*str)++;

    if (c == 0xD0) {
        if (**str == '\0') return '?';
        unsigned char c2 = (unsigned char)(**str);
        (*str)++;
        c = (c2 >= 0x90 && c2 <= 0xBF) ? (c2 - 17) : '?';
    } else if (c == 0xD1) {
        if (**str == '\0') return '?';
        unsigned char c2 = (unsigned char)(**str);
        (*str)++;
        c = (c2 >= 0x80 && c2 <= 0xBF) ? (c2 - 17 + 64) : '?';
    }

    if (c < font->StartCharacter || c > font->EndCharacter) {
        c = '?';
    }
    return c;
}

/**/
void writeChar(uint16_t x0, uint16_t y0, char s, uint16_t colorChar, uint16_t colorPfone, const FONT_INFO *fontInfo) {
    if (fontInfo == NULL) return;
    unsigned char uc = (unsigned char)s;
    if (uc < fontInfo->StartCharacter || uc > fontInfo->EndCharacter) {
        uc = ' ';
        if (uc < fontInfo->StartCharacter || uc > fontInfo->EndCharacter) return;
    }

    uint8_t charIndex = uc - fontInfo->StartCharacter;
    FONT_CHAR_INFO charInfo;
    FONT_READ_BUF(&charInfo, &fontInfo->Descriptors[charIndex], sizeof(FONT_CHAR_INFO));

    uint8_t charWidth   = charInfo.CharWidth;
    uint8_t charHeight  = charInfo.CharHeight;
    uint16_t offset     = charInfo.Offset;
    uint8_t bytesPerRow = (charWidth + 7) / 8;

    uint16_t fgSwapped = (uint16_t)((colorChar >> 8) | (colorChar << 8));
    uint16_t bgSwapped = (uint16_t)((colorPfone >> 8) | (colorPfone << 8));

#ifdef USE_FRAMEBUFFER
    for (uint8_t row = 0; row < charHeight; row++) {
        uint16_t py = y0 + row;
        if (py >= DISPLAY_HEIGHT) break;
        uint16_t *dstRow = getPixelPtr(x0, py);
        if (!dstRow) continue;

        for (uint8_t byteIndex = 0; byteIndex < bytesPerRow; byteIndex++) {
            uint16_t bitmapIndex = offset + row * bytesPerRow + byteIndex;
            uint8_t dataByte = FONT_READ_BYTE(&fontInfo->Bitmaps[bitmapIndex]);
            for (uint8_t bit = 0; bit < 8; bit++) {
                uint8_t colOffset = byteIndex * 8 + bit;
                if (colOffset >= charWidth || (x0 + colOffset) >= DISPLAY_WIDTH) break;
                dstRow[colOffset] = (dataByte & (1 << (7 - bit))) ? fgSwapped : bgSwapped;
            }
        }
    }
#else
    Area(x0, y0, x0 + charWidth - 1, y0 + charHeight - 1);
    DISPLAY_CS_Enable();
    spi_dc_data();
    uint16_t bufIdx = 0;
    for (uint8_t row = 0; row < charHeight; row++) {
        for (uint8_t byteIndex = 0; byteIndex < bytesPerRow; byteIndex++) {
            uint16_t bitmapIndex = offset + row * bytesPerRow + byteIndex;
            uint8_t dataByte = FONT_READ_BYTE(&fontInfo->Bitmaps[bitmapIndex]);
            for (uint8_t bit = 0; bit < 8; bit++) {
                if ((byteIndex * 8 + bit) >= charWidth) break;
                uint16_t col = (dataByte & (1 << (7 - bit))) ? fgSwapped : bgSwapped;
                tft_dma_buf[bufIdx++] = (uint8_t)(col & 0xFF);
                tft_dma_buf[bufIdx++] = (uint8_t)(col >> 8);
                if (bufIdx >= TFT_DMA_BUF_SIZE) {
                    spi_transfer_bytes(tft_dma_buf, bufIdx);
                    bufIdx = 0;
                }
            }
        }
    }
    if (bufIdx > 0) spi_transfer_bytes(tft_dma_buf, bufIdx);
    DISPLAY_CS_Disable();
#endif
}

void writeString(uint16_t x0, uint16_t y0, const char *str, uint16_t colorChar, uint16_t colorPfone, const FONT_INFO *fontInfo) {
    if (fontInfo == NULL || str == NULL) return;
    uint16_t currentX = x0;
    uint16_t currentY = y0;

    while (*str != '\0') {
        uint8_t c = utf8_next_char(&str, fontInfo);
        FONT_CHAR_INFO charInfo;
        FONT_READ_BUF(&charInfo, &fontInfo->Descriptors[c - fontInfo->StartCharacter], sizeof(FONT_CHAR_INFO));

        if (currentX + charInfo.CharWidth + fontInfo->spase > ST7735_X_SIZE) {
            currentX = x0;
            currentY += fontInfo->CharacterHeight;
        }

        writeChar(currentX, currentY, (char)c, colorChar, colorPfone, fontInfo);

        if (fontInfo->spase > 0 && (currentX + charInfo.CharWidth) < ST7735_X_SIZE) {
            DrawRectangle(currentX + charInfo.CharWidth, currentY,
                          currentX + charInfo.CharWidth + fontInfo->spase - 1,
                          currentY + fontInfo->CharacterHeight - 1, colorPfone, 1);
        }
        currentX += charInfo.CharWidth + fontInfo->spase;
    }
}

uint16_t get_string_width(const char *str, const FONT_INFO *font) {
    if (font == NULL || str == NULL) return 0;
    uint16_t width = 0;
    while (*str != '\0') {
        uint8_t c = utf8_next_char(&str, font);
        FONT_CHAR_INFO charInfo;
        FONT_READ_BUF(&charInfo, &font->Descriptors[c - font->StartCharacter], sizeof(FONT_CHAR_INFO));
        width += charInfo.CharWidth + font->spase;
    }
    return (width >= font->spase) ? (width - font->spase) : 0;
}

void get_text_size(const char *str, const FONT_INFO *font, uint16_t *width, uint16_t *height) {
    if (font == NULL || str == NULL) {
        if (width) *width = 0;
        if (height) *height = 0;
        return;
    }
    uint16_t max_w = 0, cur_w = 0, lines = 1;
    while (*str != '\0') {
        if (*str == '\n') {
            if (cur_w >= font->spase) cur_w -= font->spase;
            if (cur_w > max_w) max_w = cur_w;
            cur_w = 0;
            lines++;
            str++;
            continue;
        }
        uint8_t c = utf8_next_char(&str, font);
        FONT_CHAR_INFO charInfo;
        FONT_READ_BUF(&charInfo, &font->Descriptors[c - font->StartCharacter], sizeof(FONT_CHAR_INFO));
        cur_w += charInfo.CharWidth + font->spase;
    }
    if (cur_w >= font->spase) cur_w -= font->spase;
    if (cur_w > max_w) max_w = cur_w;

    if (width) *width = max_w;
    if (height) *height = lines * font->CharacterHeight + (lines - 1) * 2;
}

void calculate_text_position(const text_area_t *area, const char *str, uint16_t *out_x, uint16_t *out_y) {
    if (out_x == NULL || out_y == NULL) return;
    uint16_t text_width, text_height;
    get_text_size(str, area->font, &text_width, &text_height);

    switch (area->halign) {
        case ALIGN_LEFT:   *out_x = area->x; break;
        case ALIGN_CENTER: *out_x = (area->width > text_width) ? (area->x + (area->width - text_width) / 2) : area->x; break;
case ALIGN_RIGHT:  *out_x = (area->width > text_width) ? (area->x + area->width - text_width) : area->x; break;
default:           *out_x = area->x; break;
}
switch (area->valign) {
case ALIGN_TOP:    *out_y = area->y; break;
case ALIGN_MIDDLE: *out_y = (area->height > text_height) ? (area->y + (area->height - text_height) / 2) : area->y; break;
case ALIGN_BOTTOM: *out_y = (area->height > text_height) ? (area->y + area->height - text_height) : area->y; break;
default:           *out_y = area->y; break;
}
}
void print_text_aligned(text_area_t area, const char *str) {
DrawRectangle(area.x, area.y, area.x + area.width - 1, area.y + area.height - 1, area.bg_color, 1);
uint16_t pos_x, pos_y;
calculate_text_position(&area, str, &pos_x, &pos_y);
writeString(pos_x, pos_y, str, area.color, area.bg_color, area.font);
}
void print_multiline_text_aligned(text_area_t area, const char *str) {
DrawRectangle(area.x, area.y, area.x + area.width - 1, area.y + area.height - 1, area.bg_color, 1);
if (str == NULL || *str == '\0') return;
uint16_t line_height = area.font->CharacterHeight + 2;
char buffer[128];
const char *temp = str;
uint16_t lines = 1;
while (*temp != '\0') { if (*temp == '\n') lines++; temp++; }
uint16_t total_height = lines * line_height - 2;
uint16_t start_y = area.y;
if (area.valign == ALIGN_MIDDLE && area.height > total_height) start_y = area.y + (area.height - total_height) / 2;
else if (area.valign == ALIGN_BOTTOM && area.height > total_height) start_y = area.y + area.height - total_height;
const char *p = str;
uint16_t current_y = start_y;
while (*p != '\0') {
uint16_t i = 0;
while (*p != '\0' && *p != '\n' && i < sizeof(buffer) - 1) buffer[i++] = *p++;
buffer[i] = '\0';
if (*p == '\n') p++;
if (i > 0) {
uint16_t line_width = get_string_width(buffer, area.font);
uint16_t pos_x = area.x;
if (area.halign == ALIGN_CENTER && area.width > line_width) pos_x = area.x + (area.width - line_width) / 2;
else if (area.halign == ALIGN_RIGHT && area.width > line_width) pos_x = area.x + area.width - line_width;
writeString(pos_x, current_y, buffer, area.color, area.bg_color, area.font);
}
current_y += line_height;
}
}
void DrawLine(unsigned int x0, unsigned int y0, unsigned int x1, unsigned int y1, unsigned int color) {
int dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
int dy = (y1 > y0) ? (y1 - y0) : (y0 - y1);
int sx = (x0 < x1) ? 1 : -1;
int sy = (y0 < y1) ? 1 : -1;
int err = dx - dy;
while (1) {
DrawPixel(x0, y0, color);
if (x0 == x1 && y0 == y1) break;
int e2 = 2 * err;
if (e2 > -dy) { err -= dy; x0 += sx; }
if (e2 < dx)  { err += dx; y0 += sy; }
}
}

/**/
void DrawRectangle(unsigned int x0, unsigned int y0, unsigned int x1, unsigned int y1, 
                   unsigned int color, unsigned char fill) {
    if (fill == 0) {
        DrawLine(x0, y0, x1, y0, color);
        DrawLine(x0, y1, x1, y1, color);
        DrawLine(x0, y0, x0, y1, color);
        DrawLine(x1, y0, x1, y1, color);
        return;
    }
    if (x1 < x0 || y1 < y0 || x0 >= DISPLAY_WIDTH || y0 >= DISPLAY_HEIGHT) return;
    if (x1 >= DISPLAY_WIDTH)  x1 = DISPLAY_WIDTH - 1;
    if (y1 >= DISPLAY_HEIGHT) y1 = DISPLAY_HEIGHT - 1;

#ifdef USE_FRAMEBUFFER
    uint16_t swapped = (uint16_t)((color >> 8) | (color << 8));
    uint16_t width = x1 - x0 + 1;
    for (uint16_t y = y0; y <= y1; y++) {
        uint16_t *rowPtr = getPixelPtr(x0, y);
        if (rowPtr) {
            for (uint16_t x = 0; x < width; x++) rowPtr[x] = swapped;
        }
    }
#else
    uint32_t totalBytes = (uint32_t)(x1 - x0 + 1) * (uint32_t)(y1 - y0 + 1) * 2;
    uint32_t fillLen    = (totalBytes < TFT_DMA_BUF_SIZE) ? totalBytes : TFT_DMA_BUF_SIZE;
    uint8_t hi = (uint8_t)(color >> 8);
    uint8_t lo = (uint8_t)(color & 0xFF);
    for (uint32_t i = 0; i < fillLen; i += 2) {
        tft_dma_buf[i]     = hi;
        tft_dma_buf[i + 1] = lo;
    }
    Area(x0, y0, x1, y1);
    DISPLAY_CS_Enable();
    spi_dc_data();
    while (totalBytes >= TFT_DMA_BUF_SIZE) {
        spi_transfer_bytes(tft_dma_buf, TFT_DMA_BUF_SIZE);
        totalBytes -= TFT_DMA_BUF_SIZE;
    }
    if (totalBytes > 0) spi_transfer_bytes(tft_dma_buf, (uint16_t)totalBytes);
    DISPLAY_CS_Disable();
#endif
}



/**/
void flushScreen(void) {
#ifdef USE_FRAMEBUFFER
    if (fbTop == NULL || fbBot == NULL) return;
    Area(0, 0, DISPLAY_WIDTH - 1, DISPLAY_HEIGHT - 1);
    DISPLAY_CS_Enable();
    spi_dc_data();
    uint8_t *p1 = (uint8_t *)fbTop;
    for (int i = 0; i < 3; i++) spi_transfer_bytes(p1 + i * 25600, 25600);
    uint8_t *p2 = (uint8_t *)fbBot;
    for (int i = 0; i < 3; i++) spi_transfer_bytes(p2 + i * 25600, 25600);
    DISPLAY_CS_Disable();
#endif
}

/**/
void drawLineH(unsigned char x0, unsigned char y0, unsigned char x1, unsigned int color) {
    if (x0 > x1) { unsigned char t = x0; x0 = x1; x1 = t; }
    DrawRectangle(x0, y0, x1, y0, color, 1);
}

void drawLineV(unsigned char x0, unsigned char y0, unsigned char y1, unsigned int color) {
    if (y0 > y1) { unsigned char t = y0; y0 = y1; y1 = t; }
    DrawRectangle(x0, y0, x0, y1, color, 1);
}

void DrawCircle(unsigned char x0, unsigned char y0, unsigned char R, unsigned int color, unsigned char fill) {
    unsigned char x = 0;
    short int y = R;
    short int delta = (1 - 2 * R);
    short int error = 0;
    while (y >= 0) {
        if (fill == 0) {
            DrawPixel(x0 + x - 1, y0 + y, color);
            DrawPixel(x0 + x - 1, y0 - y, color);
            DrawPixel(x0 - x + 2, y0 + y, color);
            DrawPixel(x0 - x + 2, y0 - y, color);
        } else {
            DrawLine(x0 + x - 1, y0 - y, x0 + x - 1, y0 + y, color);
            DrawLine(x0 - x + 2, y0 - y, x0 - x + 2, y0 + y, color);
        }
        error = 2 * (delta + y) - 1;
        if ((delta < 0) && (error <= 0)) { x++; delta += (2 * x + 1); continue; }
        error = 2 * (delta - x) - 1;
        if ((delta > 0) && (error > 0))  { y--; delta += (1 - 2 * y); continue; }
        x++; delta += (2 * (x - y)); y--;
    }
}

void DrawTriangle(unsigned char x0, unsigned char y0, unsigned char x1, unsigned char y1, 
                  unsigned char x2, unsigned char y2, unsigned int color, unsigned char fill) {
    DrawLine(x0, y0, x1, y1, color);
    DrawLine(x1, y1, x2, y2, color);
    DrawLine(x2, y2, x0, y0, color);
}

void drawImageRGB565(uint16_t x0, uint16_t y0, uint16_t width, uint16_t height, const uint16_t *data) {
    if (data == NULL) return;
    for (uint16_t y = 0; y < height; y++) {
        for (uint16_t x = 0; x < width; x++) {
            DrawPixel(x0 + x, y0 + y, data[y * width + x]);
        }
    }
}
