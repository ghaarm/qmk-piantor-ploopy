// Copyright 2026
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "keymap_german.h"
#include "dual_os.h"
#include "usb_device_state.h"
#include "unicode.h"

/* Only the USB host side makes profile decisions; each half runs the same UF2. */
static os_profile_t active_profile = PROFILE_MAC;
static bool manual_override = false;
static bool profile_pending = false;
static os_profile_t pending_profile;
static uint16_t pending_since;
static bool usb_was_configured = false;
static bool usb_was_suspended = false;
static bool usb_reinitialized = false;

/* The two physical chord positions are on the left half: (0,0) and (3,5).
 * Change these two arrays to choose another OS toggle chord later. */
const uint16_t PROGMEM os_toggle_mac[] = {MAC_HYPR_TAB, MAC_GUI_ENT, COMBO_END};
const uint16_t PROGMEM os_toggle_win[] = {WIN_HYPR_TAB, CTL_ENT, COMBO_END};
const uint16_t PROGMEM email_combo[]  = {KC_Q, KC_W, COMBO_END};
const uint16_t PROGMEM xc_leader_combo[] = {KC_X, KC_C, COMBO_END};

combo_t key_combos[] = {
    [EM_EMAIL] = COMBO_ACTION(email_combo),
    [XC_LEADER] = COMBO(xc_leader_combo, QK_LEAD),
    [OS_COMBO_MAC] = COMBO(os_toggle_mac, OS_TOGGLE),
    [OS_COMBO_WIN] = COMBO(os_toggle_win, OS_TOGGLE),
};

uint16_t get_combo_term(uint16_t combo_index, combo_t *combo) {
    return combo_index == OS_COMBO_MAC || combo_index == OS_COMBO_WIN ? 50 : COMBO_TERM;
}

bool get_combo_must_tap(uint16_t combo_index, combo_t *combo) {
    return combo_index == OS_COMBO_MAC || combo_index == OS_COMBO_WIN;
}

bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    if (combo_index == OS_COMBO_MAC) return active_profile == PROFILE_MAC;
    return active_profile == PROFILE_WIN;
}

void process_combo_event(uint16_t combo_index, bool pressed) {
    if (active_profile == PROFILE_WIN) win_process_combo_event(combo_index, pressed);
}

static void request_profile(os_profile_t profile, bool manual) {
    if (manual) manual_override = true;
    pending_profile = profile;
    pending_since = timer_read();
    profile_pending = true;
}

static bool all_keys_released(void) {
    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        if (matrix_get_row(row)) return false;
    }
    return true;
}

static void apply_os_profile(os_profile_t profile) {
    if (profile == active_profile) return;

    /* No physical keys are down. Clear synthetic holds and temporary layers
     * before changing the default layer so no old release reaches the host. */
    clear_keyboard();
    clear_oneshot_mods();
    clear_oneshot_locked_mods();
    reset_oneshot_layer();
    key_override_off();
    layer_clear();
    mac_profile_reset();
    win_profile_reset();
    active_profile = profile;
    default_layer_set(1UL << (profile == PROFILE_MAC ? _MAC_BASE : _WIN_BASE));
    unicode_config.input_mode = profile == PROFILE_MAC ? UNICODE_MODE_MACOS : UNICODE_MODE_WINCOMPOSE;
    unicode_input_mode_set_kb(unicode_config.input_mode);
    key_override_on();
}

void keyboard_post_init_user(void) {
    /* Never write the OS selection to EEPROM. */
    default_layer_set(1UL << _MAC_BASE);
    unicode_config.input_mode = UNICODE_MODE_MACOS;
    unicode_input_mode_set_kb(unicode_config.input_mode);
}

bool process_detected_host_os_user(os_variant_t detected_os) {
    if (!manual_override) {
        if (detected_os == OS_MACOS) request_profile(PROFILE_MAC, false);
        if (detected_os == OS_WINDOWS) request_profile(PROFILE_WIN, false);
    }
    return true;
}

void notify_usb_device_state_change_user(struct usb_device_state state) {
    if (state.configure_state == USB_DEVICE_STATE_SUSPEND) {
        usb_was_suspended = true;
    } else if (state.configure_state == USB_DEVICE_STATE_INIT && usb_was_configured) {
        erase_wlength_data();
        usb_was_configured = false;
        usb_was_suspended = false;
        usb_reinitialized = true;
    } else if (state.configure_state == USB_DEVICE_STATE_CONFIGURED) {
        if (usb_reinitialized && !usb_was_suspended) {
            manual_override = false;
            profile_pending = false;
        }
        usb_reinitialized = false;
        usb_was_configured = true;
        usb_was_suspended = false;
    }
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    return active_profile == PROFILE_MAC ? mac_get_tapping_term(keycode, record) : TAPPING_TERM;
}

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return active_profile == PROFILE_MAC ? mac_get_hold_on_other_key_press(keycode, record)
                                         : win_get_hold_on_other_key_press(keycode, record);
}

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    return active_profile == PROFILE_MAC ? mac_get_quick_tap_term(keycode, record) : QUICK_TAP_TERM;
}

bool remember_last_key_user(uint16_t keycode, keyrecord_t *record, uint8_t *remembered_mods) {
    return active_profile == PROFILE_MAC ? mac_remember_last_key_user(keycode, record, remembered_mods)
                                         : win_remember_last_key_user(keycode, record, remembered_mods);
}

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    return active_profile == PROFILE_WIN ? win_pre_process_record_user(keycode, record) : true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == OS_TOGGLE) {
        if (record->event.pressed) request_profile(active_profile == PROFILE_MAC ? PROFILE_WIN : PROFILE_MAC, true);
        return false;
    }
    return active_profile == PROFILE_MAC ? mac_process_record_user(keycode, record)
                                         : win_process_record_user(keycode, record);
}

void matrix_scan_user(void) {
    if (active_profile == PROFILE_WIN) win_matrix_scan_user();
    /* Tap-only combos fire on the first release. Wait for the second release
     * and for QMK's tap-hold pipeline to finish before changing keymaps. */
    if (profile_pending && timer_elapsed(pending_since) >= 5 && all_keys_released()) {
        profile_pending = false;
        apply_os_profile(pending_profile);
    }
}

void leader_end_user(void) {
    if (active_profile == PROFILE_WIN) win_leader_end_user();
}

extern const key_override_t mac_meh_f_to_wheel_up;
extern const key_override_t mac_meh_p_to_wheel_down;
extern const key_override_t mac_alt_a_to_ae;
extern const key_override_t mac_alt_o_to_oe;
extern const key_override_t mac_alt_u_to_ue;
extern const key_override_t mac_alt_s_to_ss;
extern const key_override_t mac_lshift_lgui_space_to_lctl_enter;
extern const key_override_t mac_hyper_nuhs_to_shift_minus;
extern const key_override_t win_meh_f_to_wheel_up;
extern const key_override_t win_meh_p_to_wheel_down;
extern const key_override_t win_lalt_q_to_lgui_1;
extern const key_override_t win_lalt_w_to_lgui_2;
extern const key_override_t win_lalt_f_to_lgui_3;
extern const key_override_t win_lalt_p_to_lgui_4;
extern const key_override_t win_lalt_b_to_lgui_5;
extern const key_override_t win_lalt_d_to_lgui_d;
extern const key_override_t win_lshift_lgui_space_to_lctl_enter;
extern const key_override_t win_lgui_w_to_lalt_f4;
extern const key_override_t win_lgui_backspace_to_delete_line_to_start;

const key_override_t *key_overrides[] = {
    &mac_meh_f_to_wheel_up,
    &mac_meh_p_to_wheel_down,
    &mac_alt_a_to_ae,
    &mac_alt_o_to_oe,
    &mac_alt_u_to_ue,
    &mac_alt_s_to_ss,
    &mac_lshift_lgui_space_to_lctl_enter,
    &mac_hyper_nuhs_to_shift_minus,
    &win_meh_f_to_wheel_up,
    &win_meh_p_to_wheel_down,
    &win_lalt_q_to_lgui_1,
    &win_lalt_w_to_lgui_2,
    &win_lalt_f_to_lgui_3,
    &win_lalt_p_to_lgui_4,
    &win_lalt_b_to_lgui_5,
    &win_lalt_d_to_lgui_d,
    &win_lshift_lgui_space_to_lctl_enter,
    &win_lgui_w_to_lalt_f4,
    &win_lgui_backspace_to_delete_line_to_start,
    NULL,
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
[_MAC_BASE] = LAYOUT_split_3x6_3(
        MAC_HYPR_TAB,               KC_Q,       KC_W,       KC_F,       KC_P,       KC_B,                                                               KC_J,           KC_L,           KC_U,     KC_Z,    KC_RBRC,     MAC_HYPR_HASH,
        MT(MOD_LSFT, KC_ESC),   KC_A,       KC_R,       KC_S,       KC_T,       KC_G,                                                               KC_M,           KC_N,           KC_E,     KC_I,    KC_O,        KC_RSFT,
        KC_LCTL,                MAC_MEH_Y,      KC_X,       KC_C,       KC_D,       KC_V,                                                               KC_K,           KC_H,           KC_COMM,  KC_DOT,  MAC_MEH_SLSH,     MAC_CTL_BTN2,
                                                                    MAC_ALT_REP,    MAC_LOWER_DEL, MAC_GUI_ENT,                                      MAC_GUI_SPC, MAC_UPPER_BSPC,    KC_LALT
    ),

    [_MAC_LOWER] = LAYOUT_split_3x6_3(
        KC_GRV,     LSFT(KC_1), LSFT(KC_2), LSFT(KC_3),  LSFT(KC_4),  LSFT(KC_5),                                      LSFT(KC_6),         LSFT(KC_7),         LSFT(KC_8),           LSFT(KC_9),         LSFT(KC_0),     DE_QUES,
        _______,    KC_1,       KC_2,       KC_3,        KC_4,        KC_5,                                            KC_NUBS,            LSFT(LALT(KC_7)),   LALT(KC_8),           LALT(KC_9),         RALT(KC_0),     KC_EQL,
        _______,    KC_6,       KC_7,       KC_8,        KC_9,        KC_0,                                            LSFT(KC_NUBS),      LALT(KC_7),         LSFT(LGUI(KC_8)),     LSFT(LGUI(KC_9)),   KC_PIPE,        KC_PIPE,
                                                        _______,     _______,    _______,                    _______, _______, _______
    ),
    [_MAC_UPPER] = LAYOUT_split_3x6_3(
        QK_BOOT,   KC_NO,      KC_NO,      KC_NO,      LGUI(LSFT(KC_4)), KC_NO,                                       LGUI(KC_LEFT),      LGUI(KC_UP),        LGUI(KC_DOWN),       LGUI(KC_RGHT),      KC_NO,          QK_BOOT,
        _______,   KC_NO,      KC_BRIU,    KC_MPRV,    KC_MNXT,    KC_MPLY,                                           KC_LEFT,            KC_DOWN,            KC_UP,              KC_RGHT,            LALT(KC_HOME),  _______,
        KC_NO,     KC_NO,      KC_BRID,    KC_VOLD,    KC_VOLU,    KC_MUTE,                                           LALT(KC_LEFT),      KC_PGDN,            KC_PGUP,            LALT(KC_RGHT),      KC_NO,          KC_NO,
                                                        _______,    _______,    _______,                    _______,  _______,    _______

    ),

[_WIN_BASE] = LAYOUT_split_3x6_3(
        WIN_HYPR_TAB,                KC_Q,       KC_W,       KC_F,       KC_P,       KC_B,                                  KC_J,           KC_L,        KC_U,        KC_Z,        KC_RBRC,     WIN_HYPR_NUHS,
        WIN_SHIFT_ESC,              KC_A,       KC_R,       KC_S,       KC_T,       KC_G,                                  KC_M,           KC_N,        KC_E,        KC_I,        KC_O,        KC_RSFT,
        KC_LCTL,                 WIN_MEH_Y,      KC_X,       KC_C,       KC_D,       KC_V,                                  KC_K,           KC_H,        KC_COMM,     KC_DOT,      KC_SLSH,     KC_NUBS,
                                         ALT_REP,    WIN_LOWER_DEL,  CTL_ENT,                   CTL_SPC,  WIN_UPPER_BSPC,     KC_RALT
    ),

    [_WIN_LOWER] = LAYOUT_split_3x6_3(
        KC_GRV,       LSFT(KC_1), LSFT(KC_2), LSFT(KC_3),  LSFT(KC_4),  LSFT(KC_5),                                       LSFT(KC_6),         LSFT(KC_7),         LSFT(KC_8),     LSFT(KC_9), LSFT(KC_0), LSFT(KC_MINS),
        _______,      KC_1,       KC_2,       KC_3,        KC_4,        KC_5,                                             DE_LABK,        DE_BSLS,        DE_LCBR,    DE_RCBR, WIN_NEQ,    DE_ACUT,
        _______,      KC_6,       KC_7,       KC_8,        KC_9,        KC_0,                                             DE_RABK,        DE_PIPE,        DE_LBRC,    DE_RBRC, DE_QUOT,    DE_QUOT,
                                                        _______,     _______,    _______,                    _______, _______, _______
    ),
    [_WIN_UPPER] = LAYOUT_split_3x6_3(
        KC_NO,      KC_NO,       KC_NO,       KC_NO,        LGUI(LSFT(KC_S)),       QK_REP,                    KC_HOME,             LCTL(KC_HOME),       LCTL(KC_END),           KC_END,    KC_NO,      QK_BOOT,
         _______,   KC_NO,       KC_NO,       KC_NO,        KC_NO,       KC_NO,                                KC_LEFT,             KC_DOWN,             KC_UP,             KC_RGHT,   KC_NO,      KC_NO,
         _______,   KC_NO,       KC_NO,       KC_NO,        KC_NO,       KC_NO,                                LCTL(KC_LEFT),       KC_PGDN,             KC_PGUP,        LCTL(KC_RGHT),    KC_MNXT,    KC_MPLY,
         // _______,   KC_NO,       KC_NO,       KC_NO,        KC_NO,       KC_NO,                                LCTL(KC_LEFT),       MS_WHLD,             MS_WHLU,        LCTL(KC_RGHT),    KC_MNXT,    KC_MPLY,

                                                        _______,    _______,    _______,                    _______,  _______,    _______
    ),
    [_WIN_HYPR] = LAYOUT_split_3x6_3(
        KC_NO,      LGUI(KC_2), KC_NO,      MS_WHLU,      MS_WHLD,  LGUI(KC_1),                                            KC_NO,      KC_NO,      KC_NO,      KC_NO,     KC_NO,      KC_NO,
        _______,    KC_F1,      KC_F2,      KC_F3,      KC_F4,      KC_F5,                                            KC_NO,      KC_NO,      KC_NO,      KC_NO,      KC_SCLN,    QK_BOOT,
        QK_BOOT,    KC_F6,      KC_F7,      KC_F8,      KC_F9,      KC_F10,                                           KC_NO,      KC_MPRV,    KC_VOLD,    KC_VOLU,    KC_MNXT,    KC_MPLY,
                               _______,    LCTL(LALT(KC_DEL)),    KC_SPACE,                    _______,  _______,    _______


    )
};
