/*
 * App.cpp
 *
 *  Created on: Dec 10, 2025
 *      Author: manza
 */

#include "App.h"
#include "DisplayRenderer.h"
#include "DisplayDriver.h"

void App::init() {
    DisplayDriver::getInstance().init();
    DisplayRenderer::getInstance().drawDiceFrame();
}

void App::loop() {
}


