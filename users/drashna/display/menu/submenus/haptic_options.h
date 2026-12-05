
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Haptic

#ifdef HAPTIC_ENABLE
#    include "haptic.h"

extern haptic_config_t haptic_config;

bool menu_handler_haptic_enabled(menu_input_t input) {
    switch (input) {
        case menu_input_left:
        case menu_input_right:
        case menu_input_enter:
            haptic_toggle();
            return false;
        default:
            return true;
    }
}

__attribute__((weak)) void display_handler_haptic_enabled(char *text_buffer, size_t buffer_len) {
    snprintf(text_buffer, buffer_len - 1, "%s", haptic_get_enable() ? "on" : "off");
}

bool menu_handler_haptic_mode(menu_input_t input) {
    if (!haptic_get_enable()) {
        return false;
    }

    switch (input) {
        case menu_input_left:
            haptic_mode_decrease();
            return false;
        case menu_input_right:
        case menu_input_enter:
            haptic_mode_increase();
            return false;
        default:
            return true;
    }
}

__attribute__((weak)) void display_handler_haptic_mode(char *text_buffer, size_t buffer_len) {
    if (haptic_get_enable()) {
        snprintf(text_buffer, buffer_len - 1, "%s", get_haptic_drv2605l_effect_name(haptic_get_mode()));
    } else {
        snprintf(text_buffer, buffer_len - 1, "off");
    }
}

bool menu_handler_feedback_mode(menu_input_t input) {
    if (!haptic_get_enable()) {
        return false;
    }
    switch (input) {
        case menu_input_left:
        case menu_input_right:
        case menu_input_enter:
            haptic_feedback_toggle();
            return false;
        default:
            return true;
    }
}

__attribute__((weak)) void display_handler_feedback_mode(char *text_buffer, size_t buffer_len) {
    if (haptic_get_enable()) {
        switch (haptic_get_feedback()) {
            case 0:
                strncpy(text_buffer, "Press", buffer_len - 1);
                return;
            case 1:
                strncpy(text_buffer, "Both", buffer_len - 1);
                return;
            case 2:
                strncpy(text_buffer, "Release", buffer_len - 1);
                return;
        }
    } else {
        strncpy(text_buffer, "off", buffer_len - 1);
    }
}

#    ifdef HAPTIC_SOLENOID
bool menu_handler_haptic_buzz(menu_input_t input) {
    if (!haptic_get_enable()) {
        return false;
    }
    switch (input) {
        case menu_input_left:
        case menu_input_right:
        case menu_input_enter:
            haptic_buzz_toggle();
            return false;
        default:
            return true;
    }
}

__attribute__((weak)) void display_handler_haptic_buzz(char *text_buffer, size_t buffer_len) {
    snprintf(text_buffer, buffer_len - 1, "%d", haptic_get_buzz());
}

bool menu_handler_haptic_dwell(menu_input_t input) {
    switch (input) {
        case menu_input_left:
            haptic_dwell_decrease();
            return false;
        case menu_input_right:
        case menu_input_enter:
            haptic_dwell_increase();
            return false;
        default:
            return true;
    }
}

__attribute__((weak)) void display_handler_haptic_dwell(char *text_buffer, size_t buffer_len) {
    snprintf(text_buffer, buffer_len - 1, "%d", haptic_get_dwell());
}
#    endif // HAPTIC_SOLENOID

#    ifdef HAPTIC_DRV2605L
// clang-format off
#        define HAPTIC_MODE_EFFECTS(M) \
            M(STRONG_CLICK_100) M(STRONG_CLICK_60) M(STRONG_CLICK_30) \
            M(SHARP_CLICK_100) M(SHARP_CLICK_60) M(SHARP_CLICK_30) \
            M(SOFT_BUMP_100) M(SOFT_BUMP_60) M(SOFT_BUMP_30) \
            M(DOUBLE_CLICK_100) M(DOUBLE_CLICK_60) M(TRIPLE_CLICK_100) M(SOFT_FUZZ_60) M(STRONG_BUZZ_100) \
            M(750_MS_ALERT_100) M(1000_MS_ALERT_100) \
            M(STRONG_CLICK_1_100) M(STRONG_CLICK_2_80) M(STRONG_CLICK_3_60) M(STRONG_CLICK_4_30) \
            M(MEDIUM_CLICK_1_100) M(MEDIUM_CLICK_2_80) M(MEDIUM_CLICK_3_60) \
            M(SHARP_TICK_1_100) M(SHARP_TICK_2_80) M(SHARP_TICK_3_60) \
            M(SHORT_DOUBLE_CLICK_STRONG_1_100) M(SHORT_DOUBLE_CLICK_STRONG_2_80) M(SHORT_DOUBLE_CLICK_STRONG_3_60) M(SHORT_DOUBLE_CLICK_STRONG_4_30) \
            M(SHORT_DOUBLE_CLICK_MEDIUM_1_100) M(SHORT_DOUBLE_CLICK_MEDIUM_2_80) M(SHORT_DOUBLE_CLICK_MEDIUM_3_60) \
            M(SHORT_DOUBLE_SHARP_TICK_1_100) M(SHORT_DOUBLE_SHARP_TICK_2_80) M(SHORT_DOUBLE_SHARP_TICK_3_60) \
            M(LONG_DOUBLE_SHARP_CLICK_STRONG_1_100) M(LONG_DOUBLE_SHARP_CLICK_STRONG_2_80) M(LONG_DOUBLE_SHARP_CLICK_STRONG_3_60) M(LONG_DOUBLE_SHARP_CLICK_STRONG_4_30) \
            M(LONG_DOUBLE_SHARP_CLICK_MEDIUM_1_100) M(LONG_DOUBLE_SHARP_CLICK_MEDIUM_2_80) M(LONG_DOUBLE_SHARP_CLICK_MEDIUM_3_60) \
            M(LONG_DOUBLE_SHARP_TICK_1_100) M(LONG_DOUBLE_SHARP_TICK_2_80) M(LONG_DOUBLE_SHARP_TICK_3_60) \
            M(BUZZ_1_100) M(BUZZ_2_80) M(BUZZ_3_60) M(BUZZ_4_40) M(BUZZ_5_20) \
            M(PULSING_STRONG_1_100) M(PULSING_STRONG_2_60) M(PULSING_MEDIUM_1_100) M(PULSING_MEDIUM_2_60) M(PULSING_SHARP_1_100) M(PULSING_SHARP_2_60) \
            M(TRANSITION_CLICK_1_100) M(TRANSITION_CLICK_2_80) M(TRANSITION_CLICK_3_60) M(TRANSITION_CLICK_4_40) M(TRANSITION_CLICK_5_20) M(TRANSITION_CLICK_6_10) \
            M(TRANSITION_HUM_1_100) M(TRANSITION_HUM_2_80) M(TRANSITION_HUM_3_60) M(TRANSITION_HUM_4_40) M(TRANSITION_HUM_5_20) M(TRANSITION_HUM_6_10) \
            M(TRANSITION_RAMP_DOWN_LONG_SMOOTH_1_100) M(TRANSITION_RAMP_DOWN_LONG_SMOOTH_2_100) M(TRANSITION_RAMP_DOWN_MEDIUM_SMOOTH_1_100) M(TRANSITION_RAMP_DOWN_MEDIUM_SMOOTH_2_100) M(TRANSITION_RAMP_DOWN_SHORT_SMOOTH_1_100) M(TRANSITION_RAMP_DOWN_SHORT_SMOOTH_2_100) \
            M(TRANSITION_RAMP_DOWN_LONG_SHARP_1_100) M(TRANSITION_RAMP_DOWN_LONG_SHARP_2_100) M(TRANSITION_RAMP_DOWN_MEDIUM_SHARP_1_100) M(TRANSITION_RAMP_DOWN_MEDIUM_SHARP_2_100) M(TRANSITION_RAMP_DOWN_SHORT_SHARP_1_100) M(TRANSITION_RAMP_DOWN_SHORT_SHARP_2_100) \
            M(TRANSITION_RAMP_UP_LONG_SMOOTH_1_100) M(TRANSITION_RAMP_UP_LONG_SMOOTH_2_100) M(TRANSITION_RAMP_UP_MEDIUM_SMOOTH_1_100) M(TRANSITION_RAMP_UP_MEDIUM_SMOOTH_2_100) M(TRANSITION_RAMP_UP_SHORT_SMOOTH_1_100) M(TRANSITION_RAMP_UP_SHORT_SMOOTH_2_100) \
            M(TRANSITION_RAMP_UP_LONG_SHARP_1_100) M(TRANSITION_RAMP_UP_LONG_SHARP_2_100) M(TRANSITION_RAMP_UP_MEDIUM_SHARP_1_100) M(TRANSITION_RAMP_UP_MEDIUM_SHARP_2_100) M(TRANSITION_RAMP_UP_SHORT_SHARP_1_100) M(TRANSITION_RAMP_UP_SHORT_SHARP_2_100) \
            M(TRANSITION_RAMP_DOWN_LONG_SMOOTH_1_50) M(TRANSITION_RAMP_DOWN_LONG_SMOOTH_2_50) M(TRANSITION_RAMP_DOWN_MEDIUM_SMOOTH_1_50) M(TRANSITION_RAMP_DOWN_MEDIUM_SMOOTH_2_50) M(TRANSITION_RAMP_DOWN_SHORT_SMOOTH_1_50) M(TRANSITION_RAMP_DOWN_SHORT_SMOOTH_2_50) \
            M(TRANSITION_RAMP_DOWN_LONG_SHARP_1_50) M(TRANSITION_RAMP_DOWN_LONG_SHARP_2_50) M(TRANSITION_RAMP_DOWN_MEDIUM_SHARP_1_50) M(TRANSITION_RAMP_DOWN_MEDIUM_SHARP_2_50) M(TRANSITION_RAMP_DOWN_SHORT_SHARP_1_50) M(TRANSITION_RAMP_DOWN_SHORT_SHARP_2_50) \
            M(TRANSITION_RAMP_UP_LONG_SMOOTH_1_50) M(TRANSITION_RAMP_UP_LONG_SMOOTH_2_50) M(TRANSITION_RAMP_UP_MEDIUM_SMOOTH_1_50) M(TRANSITION_RAMP_UP_MEDIUM_SMOOTH_2_50) M(TRANSITION_RAMP_UP_SHORT_SMOOTH_1_50) M(TRANSITION_RAMP_UP_SHORT_SMOOTH_2_50) \
            M(TRANSITION_RAMP_UP_LONG_SHARP_1_50) M(TRANSITION_RAMP_UP_LONG_SHARP_2_50) M(TRANSITION_RAMP_UP_MEDIUM_SHARP_1_50) M(TRANSITION_RAMP_UP_MEDIUM_SHARP_2_50) M(TRANSITION_RAMP_UP_SHORT_SHARP_1_50) M(TRANSITION_RAMP_UP_SHORT_SHARP_2_50) \
            M(LONG_BUZZ_FOR_PROGRAMMATIC_STOPPING) \
            M(SMOOTH_HUM_1_50) M(SMOOTH_HUM_2_40) M(SMOOTH_HUM_3_30) M(SMOOTH_HUM_4_20) M(SMOOTH_HUM_5_10)

#        define HAPTIC_MODE_ENTRY(name, ...) \
            bool menu_handler_haptic_mode_##name(menu_input_t input) { \
                switch (input) { \
                    case menu_input_enter: \
                        haptic_set_mode(DRV2605L_EFFECT_##name); \
                        menu_handle_input(menu_input_back); \
                        return false; \
                    default: \
                        return true; \
                } \
            } \
            __attribute__((weak)) void display_handler_haptic_mode_##name(char *text_buffer, size_t buffer_len) { \
                snprintf(text_buffer, buffer_len - 1, "%s", get_haptic_drv2605l_effect_name(DRV2605L_EFFECT_##name)); \
            }
HAPTIC_MODE_EFFECTS(HAPTIC_MODE_ENTRY)
#        undef HAPTIC_MODE_ENTRY

menu_entry_t haptic_mode_entries[] = {
#        define HAPTIC_MODE_ENTRY(name) DISPLAY_MENU_ENTRY_CHILD("Mode", "Mode", haptic_mode_##name),
HAPTIC_MODE_EFFECTS(HAPTIC_MODE_ENTRY)
#        undef HAPTIC_MODE_ENTRY
};

uint8_t get_selected_haptic_mode_index(void) {
    uint8_t mode = haptic_get_mode();
    return mode > 0 ? mode - 1 : 0;
}

bool menu_handler_haptic_love_mode(menu_input_t input) {
    switch (input) {
        case menu_input_left:
        case menu_input_right:
        case menu_input_enter:
            haptic_toggle_continuous();
            return false;
        default:
            return true;
    }
}

__attribute__((weak)) void display_handler_haptic_love_mode(char *text_buffer, size_t buffer_len) {
    snprintf(text_buffer, buffer_len - 1, "%s", haptic_config.cont ? "Aaah! ;)" : "off");
}

bool menu_handler_haptic_love_intensity(menu_input_t input) {
    switch (input) {
        case menu_input_left:
            haptic_cont_increase();
            return false;
        case menu_input_right:
        case menu_input_enter:
            haptic_cont_decrease();
            return false;
        default:
            return true;
    }
}

__attribute__((weak)) void display_handler_haptic_love_intensity(char *text_buffer, size_t buffer_len) {
    if (haptic_config.cont) {
        snprintf(text_buffer, buffer_len - 1, "%d", haptic_config.amplitude);
    } else {
        snprintf(text_buffer, buffer_len - 1, "off");
    }
}
#    endif // HAPTIC_DRV2605L

menu_entry_t haptic_entries[] = {
    DISPLAY_MENU_ENTRY_CHILD("Haptic Enabled", "Enabled", haptic_enabled),
#    ifdef HAPTIC_DRV2605L
    DISPLAY_MENU_ENTRY_MULTI("Haptic Mode", "Mode", haptic_mode_entries, get_selected_haptic_mode_index, haptic_mode),
#    else
    DISPLAY_MENU_ENTRY_CHILD("Haptic Mode", "Mode", haptic_mode),
#    endif // HAPTIC_DRV2605L
    DISPLAY_MENU_ENTRY_CHILD("Feedback Mode", "Key", feedback_mode),
#    ifdef HAPTIC_SOLENOID
    DISPLAY_MENU_ENTRY_CHILD("Buzz", "Buzz", haptic_buzz),
    DISPLAY_MENU_ENTRY_CHILD("Dwell", "Dwell", haptic_dwell),
#    endif // HAPTIC_SOLENOID
#    ifdef HAPTIC_DRV2605L
    DISPLAY_MENU_ENTRY_CHILD("Continuous", "Cont", haptic_love_mode),
    DISPLAY_MENU_ENTRY_CHILD("Continuous Amplitude", "Intensity", haptic_love_intensity),
#    endif // HAPTIC_DRV2605L
};
#endif // HAPTIC_ENABLE
