/**
 * @file main.cpp
 * LVGL PC simulator for daydream auton selector.
 */

#if __has_include("../lvgl/lvgl.h")
#include "../lvgl/lvgl.h"
#elif __has_include("lvgl/lvgl.h")
#include "lvgl/lvgl.h"
#else
#include <lvgl.h>
#endif
#include "hal.h"
#include "ui/autonSelector.hpp"

#ifndef UI_HOR_RES
#define UI_HOR_RES 480
#endif
#ifndef UI_VER_RES
#define UI_VER_RES 240
#endif

#ifdef _WIN32
#include <windows.h>
static void msleep(uint32_t ms) { Sleep(ms); }
#else
#include <unistd.h>
static void msleep(uint32_t ms) { usleep(ms * 1000); }
#endif

int main(void)
{
    lv_init();

    hal_init(UI_HOR_RES, UI_VER_RES);

    lv_lock();
    CreateHomeAndAutonScreens();
    StartSplashToHomeTimer(2200);
    lv_unlock();

    while (1) {
        uint32_t idle_ms = lv_timer_handler();
        if (idle_ms == LV_NO_TIMER_READY) idle_ms = LV_DEF_REFR_PERIOD;
        msleep(idle_ms);
    }

    return 0;
}
