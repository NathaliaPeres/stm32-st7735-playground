/*
 * AppEntry.cpp
 *
 *  Created on: Dec 10, 2025
 *      Author: manza
 */
extern "C" void AppStartCPP();

#include "App.h"

extern "C" void AppStartCPP() {
	App& app = App::getInstance();

	app.init();

    while (1) {
        app.loop();
    }
}


