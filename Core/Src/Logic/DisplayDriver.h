/*
 * DisplayDriver.h
 *
 *  Created on: Dec 10, 2025
 *      Author: manza
 */

#include <cstdint>
#include "gpio.h"
#include "SPIHal.h"

#ifndef SRC_LOGIC_DISPLAYDRIVER_H_
#define SRC_LOGIC_DISPLAYDRIVER_H_

#define ST7735_MADCTL_MY  0x80
#define ST7735_MADCTL_MX  0x40
#define ST7735_MADCTL_MV  0x20
#define ST7735_MADCTL_ML  0x10
#define ST7735_MADCTL_RGB 0x00
#define ST7735_MADCTL_BGR 0x08
#define ST7735_MADCTL_MH  0x04

#define ST7735_IS_160X128 1
#define ST7735_WIDTH  160
#define ST7735_HEIGHT 128
#define ST7735_XSTART 0
#define ST7735_YSTART 0
#define ST7735_ROTATION (ST7735_MADCTL_MY | ST7735_MADCTL_MV)

#define ST7735_NOP     0x00
#define ST7735_SWRESET 0x01
#define ST7735_RDDID   0x04
#define ST7735_RDDST   0x09

#define ST7735_SLPIN   0x10
#define ST7735_SLPOUT  0x11
#define ST7735_PTLON   0x12
#define ST7735_NORON   0x13

#define ST7735_INVOFF  0x20
#define ST7735_INVON   0x21
#define ST7735_GAMSET  0x26
#define ST7735_DISPOFF 0x28
#define ST7735_DISPON  0x29
#define ST7735_CASET   0x2A
#define ST7735_RASET   0x2B
#define ST7735_RAMWR   0x2C
#define ST7735_RAMRD   0x2E

#define ST7735_PTLAR   0x30
#define ST7735_COLMOD  0x3A
#define ST7735_MADCTL  0x36

#define ST7735_FRMCTR1 0xB1
#define ST7735_FRMCTR2 0xB2
#define ST7735_FRMCTR3 0xB3
#define ST7735_INVCTR  0xB4
#define ST7735_DISSET5 0xB6

#define ST7735_PWCTR1  0xC0
#define ST7735_PWCTR2  0xC1
#define ST7735_PWCTR3  0xC2
#define ST7735_PWCTR4  0xC3
#define ST7735_PWCTR5  0xC4
#define ST7735_VMCTR1  0xC5

#define ST7735_RDID1   0xDA
#define ST7735_RDID2   0xDB
#define ST7735_RDID3   0xDC
#define ST7735_RDID4   0xDD

#define ST7735_PWCTR6  0xFC

#define ST7735_GMCTRP1 0xE0
#define ST7735_GMCTRN1 0xE1

#define	ST7735_BLACK   0x0000
#define	ST7735_BLUE    0x001F
#define	ST7735_RED     0xF800
#define	ST7735_GREEN   0x07E0
#define ST7735_CYAN    0x07FF
#define ST7735_MAGENTA 0xF81F
#define ST7735_YELLOW  0xFFE0
#define ST7735_WHITE   0xFFFF

static constexpr size_t SPI_MAX_CHUNK = 4096;

class DisplayDriver {
public:
	static DisplayDriver& getInstance() {
		static DisplayDriver instance;
		return instance;
	}

    void init();
    void select();
    void unselect();
    void reset();
    void writeData(const uint8_t* data, uint16_t size);
    void writeCommand(uint8_t cmd);
    void sendDataChunked(const uint8_t* data, size_t size);
    void executeCommandList(const uint8_t *addr);
    void setAddressWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1);
    void drawWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, const uint8_t* data, size_t size);
    void fillWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color);
    void fillScreen(uint16_t color);


private:
    DisplayDriver() = default;

    DisplayDriver(const DisplayDriver&) = delete;
    DisplayDriver& operator=(const DisplayDriver&) = delete;

    static constexpr size_t SPI_MAX_CHUNK = 4096;
};

#endif /* SRC_LOGIC_DISPLAYDRIVER_H_ */
