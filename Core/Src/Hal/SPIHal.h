/*
 * SPIHal.h
 *
 *  Created on: Dec 10, 2025
 *      Author: manza
 */

#ifndef SRC_HAL_SPIHAL_H_
#define SRC_HAL_SPIHAL_H_

#include <cstdint>
#include "spi.h"

extern volatile uint8_t spi_dma_busy;

class SPIHal {
public:
	static SPIHal& getInstance() {
		static SPIHal instance;
		return instance;
	}
	void transmit(const uint8_t* data, uint16_t size);


private:
	SPIHal() = default;

	SPIHal(const SPIHal&) = delete;
	SPIHal& operator=(const SPIHal&) = delete;
};

#endif /* SRC_HAL_SPIHAL_H_ */
