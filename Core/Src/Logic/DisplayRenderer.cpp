/*
 * DisplayRenderer.cpp
 *
 *  Created on: Dec 11, 2025
 *      Author: manza
 */

#include "DisplayRenderer.h"
#include "DisplayDriver.h"

constexpr uint8_t roundedCornerMaskData[] = {
    0, 1, 1, 1,
    1, 1, 0, 0,
    1, 0, 0, 0,
    1, 0, 0, 0
};

constexpr uint8_t dicePipMaskData[] = {
    0, 0, 0, 1, 1, 1, 1, 0, 0, 0,
    0, 0, 1, 1, 1, 1, 1, 1, 0, 0,
    0, 1, 1, 1, 1, 1, 1, 1, 1, 0,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	0, 1, 1, 1, 1, 1, 1, 1, 1, 0,
	0, 0, 1, 1, 1, 1, 1, 1, 0, 0,
	0, 0, 0, 1, 1, 1, 1, 0, 0, 0,
};

DisplayRenderer::Mask DisplayRenderer::masks[static_cast<size_t>(MaskId::MASKS_SIZE)] = {
    { 4, 4, roundedCornerMaskData },
    { 10, 10, dicePipMaskData }
};



void DisplayRenderer::drawDiceFrame(){

	DisplayDriver::getInstance().fillScreen(BACKGROUND_COLOR);
	DisplayDriver::getInstance().fillWindow(56, 36, 103, 36, FOREGROUND_COLOR);
	DisplayDriver::getInstance().fillWindow(52, 40, 52, 87, FOREGROUND_COLOR);
	DisplayDriver::getInstance().fillWindow(56, 91, 103, 91, FOREGROUND_COLOR);
	DisplayDriver::getInstance().fillWindow(107, 40, 107, 87, FOREGROUND_COLOR);

	uint8_t data[sizeof(roundedCornerMaskData)*2];
	uint8_t maskData[sizeof(roundedCornerMaskData)];

	rotateMask(MaskId::RoundedCorner, maskData, Rotation::Deg0);
	convertMaskToRGB565(maskData, sizeof(maskData), data);
	DisplayDriver::getInstance().drawWindow(53, 37, 56, 40, data, sizeof(data));

	rotateMask(MaskId::RoundedCorner, maskData, Rotation::Deg90);
	convertMaskToRGB565(maskData, sizeof(maskData), data);
	DisplayDriver::getInstance().drawWindow(103, 37, 106, 40, data, sizeof(data));

	rotateMask(MaskId::RoundedCorner, maskData, Rotation::Deg270);
	convertMaskToRGB565(maskData, sizeof(maskData), data);
	DisplayDriver::getInstance().drawWindow(53, 87, 56, 90, data, sizeof(data));

	rotateMask(MaskId::RoundedCorner, maskData, Rotation::Deg180);
	convertMaskToRGB565(maskData, sizeof(maskData), data);
	DisplayDriver::getInstance().drawWindow(103, 87, 106, 90, data, sizeof(data));

	drawPips(6);
}

void DisplayRenderer::drawPips(uint8_t faceNumber){
	if (faceNumber < 1 || faceNumber > 6) return;
	uint8_t data[sizeof(dicePipMaskData)*2];
	convertMaskToRGB565(dicePipMaskData, sizeof(dicePipMaskData), data);
    switch (faceNumber) {
        case 1:
        	DisplayDriver::getInstance().drawWindow(75, 59, 84, 68, data, sizeof(data));
            break;

        case 2:
        	DisplayDriver::getInstance().drawWindow(63, 47, 72, 56, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(87, 71, 96, 80, data, sizeof(data));
            break;

        case 3:
        	DisplayDriver::getInstance().drawWindow(87, 47, 96, 56, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(75, 59, 84, 68, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(63, 71, 72, 80, data, sizeof(data));
            break;

        case 4:
        	DisplayDriver::getInstance().drawWindow(63, 47, 72, 56, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(87, 47, 96, 56, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(63, 71, 72, 80, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(87, 71, 96, 80, data, sizeof(data));
            break;

        case 5:
        	DisplayDriver::getInstance().drawWindow(63, 47, 72, 56, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(87, 47, 96, 56, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(75, 59, 84, 68, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(63, 71, 72, 80, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(87, 71, 96, 80, data, sizeof(data));
            break;

        case 6:
        	DisplayDriver::getInstance().drawWindow(63, 47, 72, 56, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(87, 47, 96, 56, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(63, 59, 72, 68, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(87, 59, 96, 68, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(63, 71, 72, 80, data, sizeof(data));
        	DisplayDriver::getInstance().drawWindow(87, 71, 96, 80, data, sizeof(data));
            break;

        default:
            break;
    }
}

void DisplayRenderer::convertMaskToRGB565(const uint8_t* mask, uint8_t size, uint8_t* outData)
{
    for (size_t i = 0; i < size; i++) {
        uint16_t color = mask[i] ? FOREGROUND_COLOR : BACKGROUND_COLOR;

        outData[i * 2]     = color >> 8;
        outData[i * 2 + 1] = color & 0xFF;
    }
}

void DisplayRenderer::rotateMask(MaskId id, uint8_t* outData, Rotation r){
	auto& mask = masks[static_cast<size_t>(id)];
	for (uint8_t y = 0; y < mask.height; y++) {
		for (uint8_t x = 0; x < mask.width; x++) {

			uint8_t srcIndex = y * mask.width + x;

			uint8_t dx = 0;
			uint8_t dy = 0;
			uint8_t dstW = mask.width;
			uint8_t dstH = mask.height;

			switch (r) {
				case Rotation::Deg0:
					dx = x;
					dy = y;
					dstW = mask.width;
					break;

				case Rotation::Deg90:
					dx = mask.height - 1 - y;
					dy = x;
					dstW = mask.height;
					break;

				case Rotation::Deg180:
					dx = mask.width - 1 - x;
					dy = mask.height - 1 - y;
					dstW = mask.width;
					break;

				case Rotation::Deg270:
					dx = y;
					dy = mask.width - 1 - x;
					dstW = mask.height;
					break;
			}

			uint8_t dstIndex = dy * dstW + dx;
			outData[dstIndex] = mask.data[srcIndex];
		}
	}
}

