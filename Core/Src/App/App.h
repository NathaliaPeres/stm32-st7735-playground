/*
 * App.h
 *
 *  Created on: Dec 10, 2025
 *      Author: manza
 */

#ifndef SRC_APP_APP_H_
#define SRC_APP_APP_H_

#include <cstdint>
#include "SPIHal.h"

extern "C" {
#include "gpio.h"
}

class App {

public:
    static App& getInstance(){
        static App instance;
        return instance;
    }

    void init();
    void loop();


private:
    App() {}     // construtor privado (singleton)
};

#endif /* SRC_APP_APP_H_ */
