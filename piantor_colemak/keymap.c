// Copyright 2022 beekeeb
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include  "keymap_german.h"

// Globale Variablen für die Backspace-Wiederholung
/* static bool backspace_active = false;  // Status der Backspace-Taste */
/* static uint16_t backspace_timer = 0;   // Timer für die Wiederholung */
/* static bool first_repeat = true;       // Status der ersten Wiederholung */


enum layers {
    _BASE,
    _LOWER,
    _UPPER
};

#define HYPR_TAB MT(MOD_HYPR, KC_TAB)
#define HYPR_HASH MT(MOD_HYPR, KC_NUHS)
#define MEH_Y MT(MOD_MEH, KC_Y)
#define MEH_SLSH MT(MOD_MEH, KC_SLSH)
#define ALT_REP MT(MOD_LALT, KC_0)
#define LOWER_DEL LT(_LOWER, KC_DEL)
#define UPPER_BSPC LT(_UPPER, KC_BSPC)
#define GUI_ENT MT(MOD_LGUI, KC_ENT)
#define GUI_SPC MT(MOD_LGUI, KC_SPC)
#define CTL_BTN2 MT(MOD_LCTL, MS_BTN2)
#define MEH_SCROLL_MODS (MOD_BIT(KC_LCTL) | MOD_BIT(KC_LALT) | MOD_BIT(KC_LSFT))
#define ZMK_HYPER_MODS (MOD_LGUI | MOD_LCTL | MOD_RALT | MOD_LSFT)

static uint8_t hyper_hold_count;

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case MEH_Y:
    case MEH_SLSH:
      return 250;
    case LOWER_DEL:
    case UPPER_BSPC:
    case CTL_BTN2:
      return 200;
    case HYPR_TAB:
    case HYPR_HASH:
    case GUI_ENT:
    case GUI_SPC:
    case MT(MOD_LSFT, KC_ESC):
      return 125;
    default:
      return TAPPING_TERM;
  }
}

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
  return keycode == LOWER_DEL || keycode == UPPER_BSPC || keycode == CTL_BTN2;
}

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case ALT_REP:
    case CTL_BTN2:
      return 0;
    case MEH_Y:
    case MEH_SLSH:
      return 200;
    default:
      return 150;
  }
}

// Use `ALT_REP` in your layout...
// https://getreuer.info/posts/keyboards/faqs/index.html#layer-tap-repeat-key
bool remember_last_key_user(uint16_t keycode, keyrecord_t* record,
                            uint8_t* remembered_mods) {
  if (keycode == ALT_REP) { return false; }
  return true;
}

#define KO_SUPPRESS(trigger_mods_, trigger_, replacement_, suppressed_mods_) \
    { \
        .trigger_mods      = (trigger_mods_), \
        .layers            = ~0, \
        .negative_mod_mask = MOD_MASK_CTRL | MOD_MASK_GUI, \
        .suppressed_mods   = (suppressed_mods_), \
        .options           = ko_options_default, \
        .trigger           = (trigger_), \
        .replacement       = (replacement_), \
        .custom_action     = NULL, \
        .context           = NULL, \
        .enabled           = NULL, \
    }

// Key Override
const key_override_t lshift_lgui_space_to_lctl_enter = ko_make_basic(MOD_MASK_SHIFT | MOD_MASK_GUI, KC_SPACE, G(KC_ENT));

// Key Override für Morph Umlaute
const key_override_t alt_a_to_ae = KO_SUPPRESS(MOD_BIT(KC_LALT), KC_A, DE_ADIA, MOD_BIT(KC_LALT));
const key_override_t alt_o_to_oe = KO_SUPPRESS(MOD_BIT(KC_LALT), KC_O, DE_ODIA, MOD_BIT(KC_LALT));
const key_override_t alt_u_to_ue = KO_SUPPRESS(MOD_BIT(KC_LALT), KC_U, DE_UDIA, MOD_BIT(KC_LALT));
const key_override_t alt_s_to_ss = KO_SUPPRESS(MOD_BIT(KC_LALT), KC_S, DE_SS, MOD_BIT(KC_LALT));

// Scroll only with exactly left Ctrl+Alt+Shift. Suppress those modifiers while
// the wheel is active so that macOS does not receive a modified scroll event.
const key_override_t meh_f_to_wheel_up = ko_make_with_layers_negmods_and_options(
    MEH_SCROLL_MODS, KC_F, MS_WHLU, ~0, (uint8_t)~MEH_SCROLL_MODS,
    ko_option_activation_trigger_down | ko_option_no_reregister_trigger);
const key_override_t meh_p_to_wheel_down = ko_make_with_layers_negmods_and_options(
    MEH_SCROLL_MODS, KC_P, MS_WHLD, ~0, (uint8_t)~MEH_SCROLL_MODS,
    ko_option_activation_trigger_down | ko_option_no_reregister_trigger);

/* const key_override_t hyper_nuhs_to_shift_minus = ko_make_with_layers_and_negmods( */
const key_override_t hyper_nuhs_to_shift_minus = ko_make_basic(
    MOD_HYPR,               // Erwarte Hyper (Ctrl + Alt + Shift + GUI)
    KC_NUHS,                // Erwarte NUHS
    LSFT(KC_MINS)          // Ersetze mit Shift + Minus
);
// Array von Key Overrides
const key_override_t *key_overrides[] = {
    &meh_f_to_wheel_up,
    &meh_p_to_wheel_down,
    // Key Override für Morph Umlaute
    &alt_a_to_ae,
    &alt_o_to_oe,
    &alt_u_to_ue,
    &alt_s_to_ss,

    &lshift_lgui_space_to_lctl_enter,
    &hyper_nuhs_to_shift_minus,
    NULL // Array muss mit NULL enden
};

bool process_record_user(uint16_t keycode, keyrecord_t* record) {
  if ((keycode == MEH_Y || keycode == MEH_SLSH) &&
      !record->tap.count && !record->event.pressed) {
    // Let key overrides see a modifier release before the Mod-Tap clears Meh.
    // This stops the wheel without typing F/P when Meh is released first.
    process_key_override(KC_LCTL, record);
  }

  switch (keycode) {
    case HYPR_TAB:
    case HYPR_HASH:
      if (!record->tap.count) {
        // QMK Mod-Tap cannot mix modifier sides. ZMK holds right Alt here.
        if (record->event.pressed) {
          if (hyper_hold_count++ == 0) {
            add_mods(ZMK_HYPER_MODS);
            send_keyboard_report();
          }
        } else if (hyper_hold_count && --hyper_hold_count == 0) {
          del_mods(ZMK_HYPER_MODS);
          send_keyboard_report();
        }
        return false;
      }
      break;
    case LOWER_DEL:
      if (record->tap.count) {
        if (record->event.pressed) {
          if (get_mods() & MOD_BIT(KC_LSFT)) {
            uint8_t mods = get_mods();
            del_mods(MOD_BIT(KC_LSFT));
            send_keyboard_report();
            tap_code(KC_BSPC);
            set_mods(mods);
            send_keyboard_report();
          } else {
            tap_code(KC_DEL);
          }
        }
        return false;
      }
      break;
    case ALT_REP:  // LALT on hold, Repeat Key on tap.
      if (record->tap.count) {  // On tap.
        repeat_key_invoke(&record->event);  // Repeat the last key.
        return false;  // Skip default handling.
      }
      break;

    // Other macros...
  }
  return true;  // Continue default handling.
}


// Custom keycodes
/* enum custom_keycodes { */
/*     MORPH_AE = SAFE_RANGE, */
/*     MORPH_OE, */
/*     MORPH_UE, */
/*     MORPH_SS, */
/*     MORPH_SPACE, */
/*     MORPH_BSPC */
/* }; */

// Custom behavior for morph keys
/* bool process_record_user(uint16_t keycode, keyrecord_t *record) { */
/*     if (record->event.pressed) { */
/*         bool alt_held = get_mods() & MOD_MASK_ALT;    // Prüfen, ob Alt gehalten wird */
/*         bool shift_held = get_mods() & MOD_BIT(KC_LSFT); // Prüfen, ob Shift gehalten wird */
        /* bool right_shift_held = get_mods() & MOD_BIT(KC_RSFT); // Prüfen, ob Shift gehalten wird */

        /* switch (keycode) { */
        /*     case MORPH_AE: */
        /*         if (alt_held && shift_held) { */
        /*             uint8_t mods = get_mods(); // Aktuelle Modifikatoren speichern */
        /*             del_mods(MOD_MASK_ALT | MOD_BIT(KC_LSFT)); // Alt und Shift entfernen */
        /*             tap_code16(S(DE_ADIA)); // Shift DE_ADIA -> Ä */
        /*             set_mods(mods); // Modifikatoren wiederherstellen */
        /*         } else if (alt_held) { */
        /*             uint8_t mods = get_mods(); // Aktuelle Modifikatoren speichern */
        /*             del_mods(MOD_MASK_ALT); // Alt entfernen */
        /*             tap_code(DE_ADIA); // DE_ADIA -> ä */
        /*             set_mods(mods); // Modifikatoren wiederherstellen */
        /*         } else { */
        /*             tap_code(KC_A); // Standard: A */
        /*         } */
        /*         return false; */
        /**/
        /*     case MORPH_OE: */
        /*         if (alt_held && shift_held) { */
        /*             uint8_t mods = get_mods(); // Aktuelle Modifikatoren speichern */
        /*             del_mods(MOD_MASK_ALT | MOD_BIT(KC_LSFT)); // Alt und Shift entfernen */
        /*             tap_code16(S(DE_ODIA)); // Shift DE_ADIA -> Ä */
        /*             set_mods(mods); // Modifikatoren wiederherstellen */
        /*         } else if (alt_held) { */
        /*             uint8_t mods = get_mods(); // Aktuelle Modifikatoren speichern */
        /*             del_mods(MOD_MASK_ALT); // Alt entfernen */
        /*             tap_code(DE_ODIA); // DE_ADIA -> ä */
        /*             set_mods(mods); // Modifikatoren wiederherstellen */
        /*         } else { */
        /*             tap_code(KC_O); // Standard: A */
        /*         } */
        /*         return false; */
        /**/
        /*     case MORPH_UE: */
        /*         if (alt_held && shift_held) { */
        /*             uint8_t mods = get_mods(); // Aktuelle Modifikatoren speichern */
        /*             del_mods(MOD_MASK_ALT | MOD_BIT(KC_LSFT)); // Alt und Shift entfernen */
        /*             tap_code16(S(DE_UDIA)); // Shift DE_ADIA -> Ä */
        /*             set_mods(mods); // Modifikatoren wiederherstellen */
        /*         } else if (alt_held) { */
        /*             uint8_t mods = get_mods(); // Aktuelle Modifikatoren speichern */
        /*             del_mods(MOD_MASK_ALT); // Alt entfernen */
        /*             tap_code(DE_UDIA); // DE_ADIA -> ä */
        /*             set_mods(mods); // Modifikatoren wiederherstellen */
        /*         } else { */
        /*             tap_code(KC_U); // Standard: A */
        /*         } */
        /*         return false; */
        /**/
        /*     case MORPH_SS: */
        /*         if (alt_held) { */
        /*             uint8_t mods = get_mods(); // Aktuelle Modifikatoren speichern */
        /*             del_mods(MOD_MASK_ALT| MOD_BIT(KC_LSFT)); // Alt und Shift entfernen */
        /*             tap_code(DE_SS); // DE_ADIA -> ä */
        /*             set_mods(mods); // Modifikatoren wiederherstellen */
        /*         } else { */
        /*             tap_code(KC_S); // Standard: A */
        /*         } */
        /*         return false; */

            /* case MORPH_SPACE: */
            /*     if (right_shift_held) { */
            /*         uint8_t mods = get_mods(); // Aktuelle Modifikatoren speichern */
            /*         del_mods(MOD_BIT(KC_RSFT)); // Alt und Shift entfernen */
            /*         tap_code(KC_RGUI); // DE_ADIA -> ä */
            /*         set_mods(mods); // Modifikatoren wiederherstellen */
            /*     } else { */
            /*         tap_code(KC_SPACE); // Standard: A */
            /*     } */
            /*     return false; */

            /* case MORPH_BSPC: */
            /*     if (shift_held) { */
            /*         uint8_t mods = get_mods(); // Aktuelle Modifikatoren speichern */
            /*         del_mods(MOD_BIT(KC_LSFT)); // Alt und Shift entfernen */
            /*         tap_code(KC_DEL); // DE_ADIA -> ä */
            /*         set_mods(mods); // Modifikatoren wiederherstellen */
            /*     } else { */
            /*         tap_code(KC_BSPC); // Standard: A */
            /*     } */
            /*     return false; */

            /* case MORPH_BSPC: */
            /*     if (shift_held) { */
            /*         uint8_t mods = get_mods(); // Aktuelle Modifikatoren speichern */
            /*         del_mods(MOD_BIT(KC_LSFT)); // Shift entfernen */
            /*         tap_code(KC_DEL); // Shift + Backspace -> Delete */
            /*         set_mods(mods); // Modifikatoren wiederherstellen */
            /*     } else { */
            /*         // Aktivieren der Wiederholung für Backspace */
            /*         backspace_active = true; // Markiere, dass Backspace gehalten wird */
            /*         backspace_timer = timer_read(); // Timer für Wiederholung starten */
            /*         first_repeat = true;            // Erste Wiederholung aktivieren */
            /*         tap_code(KC_BSPC); // Backspace initial senden */
            /*     } */
            /*     return false; */

        /*     default: */
        /*         break; */
        /* } */
    /* } else { */
    /*     switch (keycode) { */
    /*         case MORPH_BSPC: */
    /*             // Deaktivieren, wenn Taste losgelassen wird */
    /*             backspace_active = false; */
    /*             first_repeat = true; // Reset für die nächste Nutzung */
    /*             break; */
    /**/
    /*         default: */
    /*             break; */
    /**/
    /**/
    /*     } */
/*     } */
/*     return true; */
/* } */

// ZMK-Vorlage hat keinen Tri-Layer; LOWER und UPPER bleiben getrennt.


/* void matrix_scan_user(void) { */
/*     if (backspace_active && timer_elapsed(backspace_timer) > 150) { */
/*         tap_code(KC_BSPC); // Wiederhole Backspace */
/*         backspace_timer = timer_read(); // Timer zurücksetzen */
/*     } */
/* } */


/* void matrix_scan_user(void) { */
/*     static bool first_repeat = true; // Markiere, ob es die erste Wiederholung ist */
/**/
/*     if (backspace_active) { */
/*         if (first_repeat && timer_elapsed(backspace_timer) > 150) { // Initiale Verzögerung: 150 ms */
/*             tap_code(KC_BSPC);          // Sende erste Wiederholung */
/*             backspace_timer = timer_read(); */
/*             first_repeat = false;       // Wechsel zur schnelleren Wiederholung */
/*         } else if (!first_repeat && timer_elapsed(backspace_timer) > 85) { // Wiederholrate: 50 ms */
/*             tap_code(KC_BSPC); */
/*             backspace_timer = timer_read(); */
/*         } */
/*     } */
/* } */


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT_split_3x6_3(
        HYPR_TAB,               KC_Q,       KC_W,       KC_F,       KC_P,       KC_B,                                                               KC_J,           KC_L,           KC_U,     KC_Z,    KC_RBRC,     HYPR_HASH,
        MT(MOD_LSFT, KC_ESC),   KC_A,       KC_R,       KC_S,       KC_T,       KC_G,                                                               KC_M,           KC_N,           KC_E,     KC_I,    KC_O,        KC_RSFT,
        KC_LCTL,                MEH_Y,      KC_X,       KC_C,       KC_D,       KC_V,                                                               KC_K,           KC_H,           KC_COMM,  KC_DOT,  MEH_SLSH,     CTL_BTN2,
                                                                    ALT_REP,    LOWER_DEL, GUI_ENT,                                      GUI_SPC, UPPER_BSPC,    KC_LALT
    ),

    [_LOWER] = LAYOUT_split_3x6_3(
        KC_GRV,     LSFT(KC_1), LSFT(KC_2), LSFT(KC_3),  LSFT(KC_4),  LSFT(KC_5),                                      LSFT(KC_6),         LSFT(KC_7),         LSFT(KC_8),           LSFT(KC_9),         LSFT(KC_0),     DE_QUES,
        _______,    KC_1,       KC_2,       KC_3,        KC_4,        KC_5,                                            KC_NUBS,            LSFT(LALT(KC_7)),   LALT(KC_8),           LALT(KC_9),         RALT(KC_0),     KC_EQL,
        _______,    KC_6,       KC_7,       KC_8,        KC_9,        KC_0,                                            LSFT(KC_NUBS),      LALT(KC_7),         LSFT(LGUI(KC_8)),     LSFT(LGUI(KC_9)),   KC_PIPE,        KC_PIPE,
                                                        _______,     _______,    _______,                    _______, _______, _______
    ),
    [_UPPER] = LAYOUT_split_3x6_3(
        QK_BOOT,   KC_NO,      KC_NO,      KC_NO,      LGUI(LSFT(KC_4)), KC_NO,                                       LGUI(KC_LEFT),      LGUI(KC_UP),        LGUI(KC_DOWN),       LGUI(KC_RGHT),      KC_NO,          QK_BOOT,
        _______,   KC_NO,      KC_BRIU,    KC_MPRV,    KC_MNXT,    KC_MPLY,                                           KC_LEFT,            KC_DOWN,            KC_UP,              KC_RGHT,            LALT(KC_HOME),  _______,
        KC_NO,     KC_NO,      KC_BRID,    KC_VOLD,    KC_VOLU,    KC_MUTE,                                           LALT(KC_LEFT),      KC_PGDN,            KC_PGUP,            LALT(KC_RGHT),      KC_NO,          KC_NO,
                                                        _______,    _______,    _______,                    _______,  _______,    _______

    )

};
