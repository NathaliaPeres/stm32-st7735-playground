/*
 * DisplayDriver.cpp
 *
 *  Created on: Dec 10, 2025
 *      Author: manza
 */

#include "DisplayDriver.h"

#define DELAY 0x80

static const uint8_t
  init_cmds1[] = {            // Init for 7735R, part 1 (red or green tab)
    15,                       // 15 commands in list:
    ST7735_SWRESET,   DELAY,  //  1: Software reset, 0 args, w/delay
      150,                    //     150 ms delay
    ST7735_SLPOUT ,   DELAY,  //  2: Out of sleep mode, 0 args, w/delay
      255,                    //     500 ms delay
    ST7735_FRMCTR1, 3      ,  //  3: Frame rate ctrl - normal mode, 3 args:
      0x01, 0x2C, 0x2D,       //     Rate = fosc/(1x2+40) * (LINE+2C+2D)
    ST7735_FRMCTR2, 3      ,  //  4: Frame rate control - idle mode, 3 args:
      0x01, 0x2C, 0x2D,       //     Rate = fosc/(1x2+40) * (LINE+2C+2D)
    ST7735_FRMCTR3, 6      ,  //  5: Frame rate ctrl - partial mode, 6 args:
      0x01, 0x2C, 0x2D,       //     Dot inversion mode
      0x01, 0x2C, 0x2D,       //     Line inversion mode
    ST7735_INVCTR , 1      ,  //  6: Display inversion ctrl, 1 arg, no delay:
      0x07,                   //     No inversion
    ST7735_PWCTR1 , 3      ,  //  7: Power control, 3 args, no delay:
      0xA2,
      0x02,                   //     -4.6V
      0x84,                   //     AUTO mode
    ST7735_PWCTR2 , 1      ,  //  8: Power control, 1 arg, no delay:
      0xC5,                   //     VGH25 = 2.4C VGSEL = -10 VGH = 3 * AVDD
    ST7735_PWCTR3 , 2      ,  //  9: Power control, 2 args, no delay:
      0x0A,                   //     Opamp current small
      0x00,                   //     Boost frequency
    ST7735_PWCTR4 , 2      ,  // 10: Power control, 2 args, no delay:
      0x8A,                   //     BCLK/2, Opamp current small & Medium low
      0x2A,
    ST7735_PWCTR5 , 2      ,  // 11: Power control, 2 args, no delay:
      0x8A, 0xEE,
    ST7735_VMCTR1 , 1      ,  // 12: Power control, 1 arg, no delay:
      0x0E,
    ST7735_INVOFF , 0      ,  // 13: Don't invert display, no args, no delay
    ST7735_MADCTL , 1      ,  // 14: Memory access control (directions), 1 arg:
      ST7735_ROTATION,        //     row addr/col addr, bottom to top refresh
    ST7735_COLMOD , 1      ,  // 15: set color mode, 1 arg, no delay:
      0x05 },                 //     16-bit color

  init_cmds2[] = {            // Init for 7735R, part 2 (1.44" display)
    2,                        //  2 commands in list:
    ST7735_CASET  , 4      ,  //  1: Column addr set, 4 args, no delay:
      0x00, 0x00,             //     XSTART = 0
      0x00, 0x7F,             //     XEND = 127
    ST7735_RASET  , 4      ,  //  2: Row addr set, 4 args, no delay:
      0x00, 0x00,             //     XSTART = 0
      0x00, 0x7F },           //     XEND = 127

  init_cmds3[] = {            // Init for 7735R, part 3 (red or green tab)
    4,                        //  4 commands in list:
    ST7735_GMCTRP1, 16      , //  1: Gamma Adjustments (pos. polarity), 16 args, no delay:
      0x02, 0x1c, 0x07, 0x12,
      0x37, 0x32, 0x29, 0x2d,
      0x29, 0x25, 0x2B, 0x39,
      0x00, 0x01, 0x03, 0x10,
    ST7735_GMCTRN1, 16      , //  2: Gamma Adjustments (neg. polarity), 16 args, no delay:
      0x03, 0x1d, 0x07, 0x06,
      0x2E, 0x2C, 0x29, 0x2D,
      0x2E, 0x2E, 0x37, 0x3F,
      0x00, 0x00, 0x02, 0x10,
    ST7735_NORON  ,    DELAY, //  3: Normal display on, no args, w/delay
      10,                     //     10 ms delay
    ST7735_DISPON ,    DELAY, //  4: Main screen turn on, no args w/delay
      100 };                  //     100 ms delay


void DisplayDriver::select(){
	HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET);
}

void DisplayDriver::unselect(){
	HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET);
}

void DisplayDriver::reset(){
    HAL_GPIO_WritePin(RESET_GPIO_Port, RESET_Pin, GPIO_PIN_RESET);
    HAL_Delay(5);
    HAL_GPIO_WritePin(RESET_GPIO_Port, RESET_Pin, GPIO_PIN_SET);
}

void DisplayDriver::writeData(const uint8_t* data, uint16_t size){
	HAL_GPIO_WritePin(Command_GPIO_Port, Command_Pin, GPIO_PIN_SET);
	SPIHal::getInstance().transmit(data, size);
}

void DisplayDriver::writeCommand(uint8_t cmd){
    HAL_GPIO_WritePin(Command_GPIO_Port, Command_Pin, GPIO_PIN_RESET);
    SPIHal::getInstance().transmit(&cmd, sizeof(cmd));
}

void DisplayDriver::sendDataChunked(const uint8_t* data, size_t size){
    size_t offset = 0;
    HAL_GPIO_WritePin(Command_GPIO_Port, Command_Pin, GPIO_PIN_SET);
    while (offset < size) {
        size_t remaining = size - offset;
        size_t toSend = (remaining > SPI_MAX_CHUNK) ? SPI_MAX_CHUNK : remaining;
        SPIHal::getInstance().transmit(&data[offset], toSend);
        offset += toSend;
    }
}



void DisplayDriver::executeCommandList(const uint8_t *addr){
    uint8_t numCommands, numArgs;
    uint16_t ms;

    numCommands = *addr++;
    while(numCommands--) {
        uint8_t cmd = *addr++;
        writeCommand(cmd);

        numArgs = *addr++;
        // If high bit set, delay follows args
        ms = numArgs & DELAY;
        numArgs &= ~DELAY;
        if(numArgs) {
        	writeData((uint8_t*)addr, numArgs);
            addr += numArgs;
        }

        if(ms) {
            ms = *addr++;
            if(ms == 255) ms = 500;
            HAL_Delay(ms);
        }
    }
}

void DisplayDriver::init(){
	select();
	reset();
	executeCommandList(init_cmds1);
	executeCommandList(init_cmds2);
	executeCommandList(init_cmds3);
	unselect();
}

void DisplayDriver::setAddressWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1){
    // column address set
	writeCommand(ST7735_CASET);
    uint8_t data[] = { 0x00, x0 + ST7735_XSTART, 0x00, x1 + ST7735_XSTART };
    writeData(data, sizeof(data));

    // row address set
    writeCommand(ST7735_RASET);
    data[1] = y0 + ST7735_YSTART;
    data[3] = y1 + ST7735_YSTART;
    writeData(data, sizeof(data));

    // write to RAM
    writeCommand(ST7735_RAMWR);
}

void DisplayDriver::drawWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, const uint8_t* data, size_t size){
	select();
	setAddressWindow(x0, y0, x1, y1);
	sendDataChunked(data, size);
	unselect();
}
void DisplayDriver::fillWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color){
	uint8_t line_width = (x1 - x0) + 1;
	uint8_t line_height = (y1 - y0) + 1;

	uint8_t hi = color >> 8;
    uint8_t lo = color & 0xFF;
    uint8_t lineBuffer[line_width * 2];
    for (int i = 0; i < line_width; i++) {
        lineBuffer[i * 2]     = hi;
        lineBuffer[i * 2 + 1] = lo;
    }

    select();
    setAddressWindow(x0, y0, x1, y1);
    HAL_GPIO_WritePin(Command_GPIO_Port, Command_Pin, GPIO_PIN_SET);

    for (int y = 0; y < line_height; y++) {
    	SPIHal::getInstance().transmit(lineBuffer, line_width * 2);
    }
    unselect();
}


void DisplayDriver::fillScreen(uint16_t color){
	fillWindow(0, 0, ST7735_WIDTH, ST7735_HEIGHT, color);
}


