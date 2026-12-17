// Copyright 2026
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

/* Keep each profile's layers adjacent. LT() supports all these IDs (0-15). */
enum layers {
    _MAC_BASE,
    _MAC_LOWER,
    _MAC_UPPER,
    _WIN_BASE,
    _WIN_LOWER,
    _WIN_UPPER,
    _WIN_HYPR,
};

#define MAC_LAYER_MASK ((1UL << _MAC_BASE) | (1UL << _MAC_LOWER) | (1UL << _MAC_UPPER))
#define WIN_LAYER_MASK ((1UL << _WIN_BASE) | (1UL << _WIN_LOWER) | (1UL << _WIN_UPPER) | (1UL << _WIN_HYPR))

/* These exact dual-role keycodes are also the OS toggle combo inputs. */
#define MAC_HYPR_TAB  MT(MOD_HYPR, KC_TAB)      // left outer top, matrix (0,0)
#define MAC_HYPR_HASH MT(MOD_HYPR, KC_NUHS)
#define MAC_MEH_Y     MT(MOD_MEH, KC_Y)
#define MAC_MEH_SLSH  MT(MOD_MEH, KC_SLSH)
#define MAC_ALT_REP   MT(MOD_LALT, KC_0)
#define MAC_LOWER_DEL LT(_MAC_LOWER, KC_DEL)
#define MAC_UPPER_BSPC LT(_MAC_UPPER, KC_BSPC)
#define MAC_GUI_ENT   MT(MOD_LGUI, KC_ENT)      // left inner thumb, matrix (3,5)
#define MAC_GUI_SPC   MT(MOD_LGUI, KC_SPC)
#define MAC_CTL_BTN2  MT(MOD_LCTL, MS_BTN2)

#define WIN_HYPR_TAB  LT(_WIN_HYPR, KC_TAB)     // same physical position
#define WIN_HYPR_NUHS LT(_WIN_HYPR, KC_NUHS)
#define WIN_LOWER_DEL LT(_WIN_LOWER, KC_DEL)
#define WIN_UPPER_BSPC LT(_WIN_UPPER, KC_BSPC)
#define WIN_SHIFT_ESC MT(MOD_LSFT, KC_ESC)
#define WIN_MEH_Y     MEH_T(KC_Y)

enum custom_keycodes {
    CTL_ENT = SAFE_RANGE,
    CTL_SPC,
    WIN_NEQ,
    ALT_REP,
    OS_TOGGLE,
};

enum combo_events {
    EM_EMAIL,
    XC_LEADER,
    OS_COMBO_MAC,
    OS_COMBO_WIN,
};

typedef enum { PROFILE_MAC, PROFILE_WIN } os_profile_t;

uint16_t mac_get_tapping_term(uint16_t keycode, keyrecord_t *record);
bool mac_get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record);
uint16_t mac_get_quick_tap_term(uint16_t keycode, keyrecord_t *record);
bool mac_remember_last_key_user(uint16_t keycode, keyrecord_t *record, uint8_t *remembered_mods);
bool mac_process_record_user(uint16_t keycode, keyrecord_t *record);
void mac_profile_reset(void);

bool win_get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record);
bool win_remember_last_key_user(uint16_t keycode, keyrecord_t *record, uint8_t *remembered_mods);
bool win_pre_process_record_user(uint16_t keycode, keyrecord_t *record);
bool win_process_record_user(uint16_t keycode, keyrecord_t *record);
void win_matrix_scan_user(void);
void win_process_combo_event(uint16_t combo_index, bool pressed);
void win_leader_end_user(void);
void win_profile_reset(void);
