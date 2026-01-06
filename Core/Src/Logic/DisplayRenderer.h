/*
 * DisplayRenderer.h
 *
 *  Created on: Dec 11, 2025
 *      Author: manza
 */

#ifndef SRC_LOGIC_DISPLAYRENDERER_H_
#define SRC_LOGIC_DISPLAYRENDERER_H_

#include <cstdint>
#include <cstddef>
#include <vector>

enum class MaskId : uint8_t {
    RoundedCorner = 0,
    DicePip,
	MASKS_SIZE
};

enum class Rotation : uint8_t {
    Deg0,
    Deg90,
    Deg180,
    Deg270
};

class DisplayRenderer {
public:
	static DisplayRenderer& getInstance() {
		static DisplayRenderer instance;
		return instance;
	}

	struct Mask {
	    uint8_t width;
	    uint8_t height;
	    const uint8_t* data;
	};

	static Mask masks[static_cast<size_t>(MaskId::MASKS_SIZE)];

	struct DiceFace {
	    uint8_t count;
	    uint8_t pointPosition[];
	};

	static DiceFace diceFaces[6];



	void drawDiceFrame();
	void drawPips(uint8_t faceNumber);
	void convertMaskToRGB565(const uint8_t* mask, uint8_t size, uint8_t* outData);
	void rotateMask(MaskId id, uint8_t* outData, Rotation r);

private:
    DisplayRenderer() = default;

    DisplayRenderer(const DisplayRenderer&) = delete;
    DisplayRenderer& operator=(const DisplayRenderer&) = delete;

    static constexpr uint16_t BACKGROUND_COLOR = 0x0000;
    static constexpr uint16_t FOREGROUND_COLOR = 0xFFFF;
};



#endif /* SRC_LOGIC_DISPLAYRENDERER_H_ */
