#pragma once

#if __has_include("liblvgl/lvgl.h")
    #include "liblvgl/lvgl.h"
    #include "pros/misc.hpp"
    #define HAS_PROS 1
#elif __has_include("pros/apix.h")
    #include "pros/apix.h"
    #include "pros/misc.hpp"
    #define HAS_PROS 1
#elif __has_include("../lvgl/lvgl.h")
    #include "../lvgl/lvgl.h"
    #define HAS_PROS 0
#else
    #include "../lvgl/lvgl.h"
    #define HAS_PROS 0
#endif

enum class ActiveUiPage {
    Splash,
    Home,
    Auton,
    Stats
};

// Screens & Timers
inline lv_obj_t* SplashScreen = nullptr;
inline lv_obj_t* HomeScreen = nullptr;
inline lv_obj_t* AutonScreen = nullptr;
inline lv_obj_t* StatsScreen = nullptr;
inline lv_timer_t* SplashTimer = nullptr;

// Auton UI Labels
inline lv_obj_t* AutonStatusLabel = nullptr;
inline lv_obj_t* AutonDescLabel = nullptr;
inline lv_obj_t* AutonIndexLabel = nullptr;

// Stats UI Labels
inline lv_obj_t* StatBatteryLabel = nullptr;
inline lv_obj_t* StatDriveTempLabel = nullptr;
inline lv_obj_t* StatLiftTempLabel = nullptr;
inline lv_obj_t* StatHeadingLabel = nullptr;

inline ActiveUiPage CurrentUiPage = ActiveUiPage::Splash;
inline int SelectedAutonIndex = 3; // Matches Auto::LQRight by default

inline constexpr const char* AUTON_NAMES[] = {
    "FourPin",
    "Left",
    "Skills",
    "LQRight",
    "RQLeft",
    "Tune",
    "None"
};

inline constexpr const char* AUTON_DESCS[] = {
    "Scores four pins quickly from the starting tile.",
    "Standard left-side match autonomous.",
    "60-second Programming Skills routine.",
    "Left-side qualifier route finishing on the right.",
    "Right-side qualifier route finishing on the left.",
    "PID / odometry tuning test routine.",
    "Do nothing during autonomous period."
};

inline constexpr int AUTON_COUNT = sizeof(AUTON_NAMES) / sizeof(AUTON_NAMES[0]);

inline const char* GetSelectedAutonName() {
    if (SelectedAutonIndex < 0 || SelectedAutonIndex >= AUTON_COUNT) return "None";
    return AUTON_NAMES[SelectedAutonIndex];
}

inline void RefreshAutonLabel() {
    if (SelectedAutonIndex < 0) SelectedAutonIndex = AUTON_COUNT - 1;
    if (SelectedAutonIndex >= AUTON_COUNT) SelectedAutonIndex = 0;

    if (AutonStatusLabel) {
        lv_label_set_text_fmt(AutonStatusLabel, "%s", AUTON_NAMES[SelectedAutonIndex]);
    }
    if (AutonDescLabel) {
        lv_label_set_text(AutonDescLabel, AUTON_DESCS[SelectedAutonIndex]);
    }
    if (AutonIndexLabel) {
        lv_label_set_text_fmt(AutonIndexLabel, "%d / %d", SelectedAutonIndex + 1, AUTON_COUNT);
    }
}

inline void UpdateStatsDisplay(
    int batteryPct,
    double driveTempC,
    double liftTempC,
    double headingDeg
) {
    if (StatBatteryLabel) {
        lv_label_set_text_fmt(StatBatteryLabel, "%d%%", batteryPct);
    }
    if (StatDriveTempLabel) {
        lv_label_set_text_fmt(StatDriveTempLabel, "%.0f C", driveTempC);
    }
    if (StatLiftTempLabel) {
        lv_label_set_text_fmt(StatLiftTempLabel, "%.0f C", liftTempC);
    }
    if (StatHeadingLabel) {
        lv_label_set_text_fmt(StatHeadingLabel, "%.1f deg", headingDeg);
    }
}

inline void OpenUiPage(ActiveUiPage page) {
    if (page != ActiveUiPage::Splash && SplashTimer) {
        lv_timer_delete(SplashTimer);
        SplashTimer = nullptr;
    }

    CurrentUiPage = page;
    if (page == ActiveUiPage::Splash && SplashScreen) {
        lv_screen_load(SplashScreen);
    } else if (page == ActiveUiPage::Home && HomeScreen) {
        lv_screen_load(HomeScreen);
    } else if (page == ActiveUiPage::Auton && AutonScreen) {
        RefreshAutonLabel();
        lv_screen_load(AutonScreen);
    } else if (page == ActiveUiPage::Stats && StatsScreen) {
        lv_screen_load(StatsScreen);
    }
}

#if HAS_PROS
inline void HandleUiDpadInput(pros::Controller& ctrl) {
    if (ctrl.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_RIGHT)) {
        if (CurrentUiPage == ActiveUiPage::Stats) {
            OpenUiPage(ActiveUiPage::Home);
        } else if (CurrentUiPage == ActiveUiPage::Auton) {
            SelectedAutonIndex++;
            RefreshAutonLabel();
        } else {
            OpenUiPage(ActiveUiPage::Auton);
        }
    } else if (ctrl.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)) {
        if (CurrentUiPage == ActiveUiPage::Auton) {
            SelectedAutonIndex--;
            RefreshAutonLabel();
        } else if (CurrentUiPage == ActiveUiPage::Home) {
            OpenUiPage(ActiveUiPage::Stats);
        } else {
            OpenUiPage(ActiveUiPage::Home);
        }
    }
}
#endif

inline lv_obj_t* MakeCurvedBtn(
    lv_obj_t* parent,
    const char* text,
    int x,
    int y,
    int w,
    int h,
    lv_color_t fillColor,
    lv_color_t borderColor,
    lv_event_cb_t cb
) {
    lv_obj_t* btn = lv_button_create(parent);
    lv_obj_set_pos(btn, x, y);
    lv_obj_set_size(btn, w, h);

    lv_obj_set_style_radius(btn, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_bg_color(btn, fillColor, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(btn, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(btn, 2, LV_PART_MAIN);
    lv_obj_set_style_border_color(btn, borderColor, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(btn, 0, LV_PART_MAIN);

    lv_obj_set_style_bg_color(btn, lv_color_darken(fillColor, 35), LV_STATE_PRESSED);
    lv_obj_set_style_translate_y(btn, 2, LV_STATE_PRESSED);

    if (cb) lv_obj_add_event_cb(btn, cb, LV_EVENT_CLICKED, nullptr);

    lv_obj_t* lbl = lv_label_create(btn);
    lv_label_set_text(lbl, text);
    lv_obj_set_style_text_color(lbl, lv_color_white(), LV_PART_MAIN);
    lv_obj_center(lbl);
    return btn;
}

inline lv_obj_t* MakeStatCard(
    lv_obj_t* parent,
    const char* title,
    const char* initialValue,
    int x,
    int y,
    int w,
    int h,
    lv_color_t accentColor
) {
    lv_obj_t* card = lv_obj_create(parent);
    lv_obj_set_pos(card, x, y);
    lv_obj_set_size(card, w, h);
    lv_obj_set_style_radius(card, 12, LV_PART_MAIN);
    lv_obj_set_style_bg_color(card, lv_color_hex(0x1E2534), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(card, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(card, 1, LV_PART_MAIN);
    lv_obj_set_style_border_color(card, lv_color_hex(0x334155), LV_PART_MAIN);
    lv_obj_set_style_pad_all(card, 0, LV_PART_MAIN);
    lv_obj_remove_flag(card, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t* titleLbl = lv_label_create(card);
    lv_label_set_text(titleLbl, title);
    lv_obj_set_pos(titleLbl, 14, 10);
    lv_obj_set_style_text_color(titleLbl, lv_color_hex(0x94A3B8), LV_PART_MAIN);

    lv_obj_t* valLbl = lv_label_create(card);
    lv_label_set_text(valLbl, initialValue);
    lv_obj_set_pos(valLbl, 14, 34);
    lv_obj_set_style_text_color(valLbl, accentColor, LV_PART_MAIN);
    lv_obj_set_style_text_font(valLbl, &lv_font_montserrat_24, LV_PART_MAIN);

    return valLbl;
}

inline void StyleScreenBg(lv_obj_t* scr, lv_color_t bgColor) {
    lv_obj_set_style_bg_color(scr, bgColor, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, LV_PART_MAIN);
}

inline void MakeCloudPuff(lv_obj_t* parent, int x, int y, int w, int h, int radius) {
    lv_obj_t* puff = lv_obj_create(parent);
    lv_obj_set_pos(puff, x, y);
    lv_obj_set_size(puff, w, h);
    lv_obj_set_style_radius(puff, radius, LV_PART_MAIN);
    lv_obj_set_style_bg_color(puff, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(puff, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(puff, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(puff, 0, LV_PART_MAIN);
    lv_obj_remove_flag(puff, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(puff, LV_OBJ_FLAG_CLICKABLE);
}

inline void CreateDaydreamSplashScreen(lv_color_t bgDark) {
    SplashScreen = lv_obj_create(nullptr);
    StyleScreenBg(SplashScreen, bgDark);
    lv_obj_remove_flag(SplashScreen, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t* logoBox = lv_obj_create(SplashScreen);
    lv_obj_set_size(logoBox, 300, 165);
    lv_obj_center(logoBox);
    lv_obj_set_style_bg_opa(logoBox, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(logoBox, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(logoBox, 0, LV_PART_MAIN);
    lv_obj_remove_flag(logoBox, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(logoBox, LV_OBJ_FLAG_CLICKABLE);

    MakeCloudPuff(logoBox, 52, 52, 74, 74, LV_RADIUS_CIRCLE);
    MakeCloudPuff(logoBox, 96, 20, 102, 102, LV_RADIUS_CIRCLE);
    MakeCloudPuff(logoBox, 168, 46, 80, 80, LV_RADIUS_CIRCLE);
    MakeCloudPuff(logoBox, 42, 74, 216, 62, 31);

    lv_obj_t* logoText = lv_label_create(logoBox);
    lv_label_set_text(logoText, "Daydream");
    lv_obj_set_style_text_color(logoText, lv_color_hex(0xFF6B00), LV_PART_MAIN);
#if LV_FONT_MONTSERRAT_28
    lv_obj_set_style_text_font(logoText, &lv_font_montserrat_28, LV_PART_MAIN);
#else
    lv_obj_set_style_text_font(logoText, &lv_font_montserrat_24, LV_PART_MAIN);
#endif
    lv_obj_set_style_text_letter_space(logoText, 2, LV_PART_MAIN);
    lv_obj_align(logoText, LV_ALIGN_CENTER, 4, 14);

    lv_obj_add_event_cb(SplashScreen, [](lv_event_t* e) {
        if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
            OpenUiPage(ActiveUiPage::Home);
        }
    }, LV_EVENT_CLICKED, nullptr);
}

inline void StartSplashToHomeTimer(uint32_t durationMs = 2200) {
    if (SplashTimer) {
        lv_timer_delete(SplashTimer);
        SplashTimer = nullptr;
    }
    SplashTimer = lv_timer_create([](lv_timer_t* timer) {
        lv_timer_delete(timer);
        SplashTimer = nullptr;
        if (CurrentUiPage == ActiveUiPage::Splash) {
            OpenUiPage(ActiveUiPage::Home);
        }
    }, durationMs, nullptr);
    lv_timer_set_repeat_count(SplashTimer, 1);
}

inline void CreateHomeAndAutonScreens() {
    const lv_color_t bgDark = lv_color_hex(0x12161F);
    const lv_color_t accentOrange = lv_color_hex(0xFF6B00);
    const lv_color_t accentTeal = lv_palette_main(LV_PALETTE_TEAL);
    const lv_color_t neutralBtn = lv_color_hex(0x283142);
    const lv_color_t lightBorder = lv_color_hex(0x475569);

    // 1. Daydream Splash Screen
    CreateDaydreamSplashScreen(bgDark);

    // 2. Home Screen
    HomeScreen = lv_obj_create(nullptr);
    StyleScreenBg(HomeScreen, bgDark);
    lv_obj_remove_flag(HomeScreen, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t* homeHeader = lv_obj_create(HomeScreen);
    lv_obj_set_pos(homeHeader, 24, 16);
    lv_obj_set_size(homeHeader, 432, 28);
    lv_obj_set_flex_flow(homeHeader, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(homeHeader, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(homeHeader, 8, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(homeHeader, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(homeHeader, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(homeHeader, 0, LV_PART_MAIN);
    lv_obj_remove_flag(homeHeader, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t* homeBrand = lv_label_create(homeHeader);
    lv_obj_set_style_text_color(homeBrand, accentOrange, LV_PART_MAIN);
    lv_label_set_text(homeBrand, "Daydream");

    lv_obj_t* homeHint = lv_label_create(homeHeader);
    lv_obj_set_style_text_color(homeHint, lv_color_hex(0xCBD5E1), LV_PART_MAIN);
    lv_label_set_text(homeHint, "|  D-Pad: Left Stats / Right Auton");

    MakeCurvedBtn(
        HomeScreen, "Auton", 44, 76, 185, 92,
        accentOrange, lv_color_hex(0xFF9E44),
        [](lv_event_t* e) {
            if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
                OpenUiPage(ActiveUiPage::Auton);
            }
        }
    );

    MakeCurvedBtn(
        HomeScreen, "Stats", 251, 76, 185, 92,
        accentTeal, lv_palette_lighten(LV_PALETTE_TEAL, 1),
        [](lv_event_t* e) {
            if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
                OpenUiPage(ActiveUiPage::Stats);
            }
        }
    );

    // 3. Auton Screen
    AutonScreen = lv_obj_create(nullptr);
    StyleScreenBg(AutonScreen, bgDark);
    lv_obj_remove_flag(AutonScreen, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t* activeBadge = lv_obj_create(AutonScreen);
    lv_obj_set_pos(activeBadge, 24, 18);
    lv_obj_set_size(activeBadge, 78, 26);
    lv_obj_set_style_radius(activeBadge, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_bg_color(activeBadge, lv_color_hex(0x14532D), LV_PART_MAIN);
    lv_obj_set_style_border_width(activeBadge, 1, LV_PART_MAIN);
    lv_obj_set_style_border_color(activeBadge, lv_color_hex(0x22C55E), LV_PART_MAIN);
    lv_obj_remove_flag(activeBadge, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t* badgeLbl = lv_label_create(activeBadge);
    lv_label_set_text(badgeLbl, "ACTIVE");
    lv_obj_set_style_text_color(badgeLbl, lv_color_hex(0x4ADE80), LV_PART_MAIN);
    lv_obj_center(badgeLbl);

    AutonIndexLabel = lv_label_create(AutonScreen);
    lv_obj_align(AutonIndexLabel, LV_ALIGN_TOP_RIGHT, -28, 22);
    lv_obj_set_style_text_color(AutonIndexLabel, lv_color_hex(0x94A3B8), LV_PART_MAIN);

    AutonStatusLabel = lv_label_create(AutonScreen);
    lv_obj_set_pos(AutonStatusLabel, 24, 54);
    lv_obj_set_style_text_color(AutonStatusLabel, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_text_font(AutonStatusLabel, &lv_font_montserrat_24, LV_PART_MAIN);

    AutonDescLabel = lv_label_create(AutonScreen);
    lv_obj_set_pos(AutonDescLabel, 24, 88);
    lv_obj_set_width(AutonDescLabel, 432);
    lv_obj_set_style_text_color(AutonDescLabel, lv_color_hex(0x94A3B8), LV_PART_MAIN);

    RefreshAutonLabel();

    MakeCurvedBtn(
        AutonScreen, "Prev", 28, 146, 130, 62,
        neutralBtn, lightBorder,
        [](lv_event_t* e) {
            if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
                SelectedAutonIndex--;
                RefreshAutonLabel();
            }
        }
    );

    MakeCurvedBtn(
        AutonScreen, "Next", 175, 146, 130, 62,
        accentOrange, lv_color_hex(0xFF9E44),
        [](lv_event_t* e) {
            if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
                SelectedAutonIndex++;
                RefreshAutonLabel();
            }
        }
    );

    MakeCurvedBtn(
        AutonScreen, "Home", 322, 146, 130, 62,
        neutralBtn, lightBorder,
        [](lv_event_t* e) {
            if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
                OpenUiPage(ActiveUiPage::Home);
            }
        }
    );

    // 4. Stats Dashboard Screen
    StatsScreen = lv_obj_create(nullptr);
    StyleScreenBg(StatsScreen, bgDark);
    lv_obj_remove_flag(StatsScreen, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t* statsHeader = lv_obj_create(StatsScreen);
    lv_obj_set_pos(statsHeader, 24, 10);
    lv_obj_set_size(statsHeader, 432, 24);
    lv_obj_set_flex_flow(statsHeader, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(statsHeader, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(statsHeader, 8, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(statsHeader, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(statsHeader, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(statsHeader, 0, LV_PART_MAIN);
    lv_obj_remove_flag(statsHeader, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t* statsTitle = lv_label_create(statsHeader);
    lv_obj_set_style_text_color(statsTitle, lv_color_white(), LV_PART_MAIN);
    lv_label_set_text(statsTitle, "Robot Stats  |");

    lv_obj_t* statsBrand = lv_label_create(statsHeader);
    lv_obj_set_style_text_color(statsBrand, accentOrange, LV_PART_MAIN);
    lv_label_set_text(statsBrand, "Daydream");

    StatBatteryLabel   = MakeStatCard(StatsScreen, "BATTERY",     "--%",      24,  38,  210, 72, lv_color_hex(0x4ADE80));
    StatDriveTempLabel = MakeStatCard(StatsScreen, "DRIVE TEMP",  "-- C",     246, 38,  210, 72, accentOrange);
    StatLiftTempLabel  = MakeStatCard(StatsScreen, "LIFT / PTO",  "-- C",     24,  118, 210, 72, accentTeal);
    StatHeadingLabel   = MakeStatCard(StatsScreen, "IMU HEADING", "--.- deg", 246, 118, 210, 72, lv_color_hex(0x60A5FA));

#if !HAS_PROS
    UpdateStatsDisplay(87, 38, 41, 12.4);
#endif

    MakeCurvedBtn(
        StatsScreen, "Home", 172, 198, 136, 34,
        accentTeal, lv_palette_lighten(LV_PALETTE_TEAL, 1),
        [](lv_event_t* e) {
            if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
                OpenUiPage(ActiveUiPage::Home);
            }
        }
    );

    OpenUiPage(ActiveUiPage::Splash);
}
