/*
 * SPIHal.cpp
 *
 *  Created on: Dec 10, 2025
 *      Author: manza
 */

#include "SPIHal.h"

volatile uint8_t spi_dma_busy = 0;

void SPIHal::transmit(const uint8_t* data, uint16_t size){
    spi_dma_busy = 1;
    HAL_SPI_Transmit_DMA(&hspi1, data, size);
    while (spi_dma_busy);
}

extern "C" void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    spi_dma_busy = 0;
}
