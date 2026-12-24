#include "ui.h"
#include "autonSelector.hpp"

extern "C" void ui_init(void) {
    CreateHomeAndAutonScreens();
    StartSplashToHomeTimer(2200);
}
