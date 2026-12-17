// Copyright 2022 beekeeb
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "dual_os.h"
#undef ko_make_basic
#define ko_make_basic(mods, key, replacement) ko_make_with_layers(mods, key, replacement, MAC_LAYER_MASK)
#include  "keymap_german.h"

// Globale Variablen für die Backspace-Wiederholung
/* static bool backspace_active = false;  // Status der Backspace-Taste */
/* static uint16_t backspace_timer = 0;   // Timer für die Wiederholung */
/* static bool first_repeat = true;       // Status der ersten Wiederholung */



#define MEH_SCROLL_MODS (MOD_BIT(KC_LCTL) | MOD_BIT(KC_LALT) | MOD_BIT(KC_LSFT))
#define ZMK_HYPER_MODS (MOD_LGUI | MOD_LCTL | MOD_RALT | MOD_LSFT)

static uint8_t hyper_hold_count;

uint16_t mac_get_tapping_term(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case MAC_MEH_Y:
    case MAC_MEH_SLSH:
      return 250;
    case MAC_LOWER_DEL:
    case MAC_UPPER_BSPC:
    case MAC_CTL_BTN2:
      return 200;
    case MAC_HYPR_TAB:
    case MAC_HYPR_HASH:
    case MAC_GUI_ENT:
    case MAC_GUI_SPC:
    case MT(MOD_LSFT, KC_ESC):
      return 125;
    default:
      return TAPPING_TERM;
  }
}

bool mac_get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
  return keycode == MAC_LOWER_DEL || keycode == MAC_UPPER_BSPC || keycode == MAC_CTL_BTN2;
}

uint16_t mac_get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case MAC_ALT_REP:
    case MAC_CTL_BTN2:
      return 0;
    case MAC_MEH_Y:
    case MAC_MEH_SLSH:
      return 200;
    default:
      return 150;
  }
}

// Use `MAC_ALT_REP` in your layout...
// https://getreuer.info/posts/keyboards/faqs/index.html#layer-tap-repeat-key
bool mac_remember_last_key_user(uint16_t keycode, keyrecord_t* record,
                            uint8_t* remembered_mods) {
  if (keycode == MAC_ALT_REP) { return false; }
  return true;
}

#define KO_SUPPRESS(trigger_mods_, trigger_, replacement_, suppressed_mods_) \
    { \
        .trigger_mods      = (trigger_mods_), \
        .layers            = MAC_LAYER_MASK, \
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
const key_override_t mac_lshift_lgui_space_to_lctl_enter = ko_make_basic(MOD_MASK_SHIFT | MOD_MASK_GUI, KC_SPACE, G(KC_ENT));

// Key Override für Morph Umlaute
const key_override_t mac_alt_a_to_ae = KO_SUPPRESS(MOD_BIT(KC_LALT), KC_A, DE_ADIA, MOD_BIT(KC_LALT));
const key_override_t mac_alt_o_to_oe = KO_SUPPRESS(MOD_BIT(KC_LALT), KC_O, DE_ODIA, MOD_BIT(KC_LALT));
const key_override_t mac_alt_u_to_ue = KO_SUPPRESS(MOD_BIT(KC_LALT), KC_U, DE_UDIA, MOD_BIT(KC_LALT));
const key_override_t mac_alt_s_to_ss = KO_SUPPRESS(MOD_BIT(KC_LALT), KC_S, DE_SS, MOD_BIT(KC_LALT));

// Scroll only with exactly left Ctrl+Alt+Shift. Suppress those modifiers while
// the wheel is active so that macOS does not receive a modified scroll event.
const key_override_t mac_meh_f_to_wheel_up = ko_make_with_layers_negmods_and_options(
    MEH_SCROLL_MODS, KC_F, MS_WHLU, MAC_LAYER_MASK, (uint8_t)~MEH_SCROLL_MODS,
    ko_option_activation_trigger_down | ko_option_no_reregister_trigger);
const key_override_t mac_meh_p_to_wheel_down = ko_make_with_layers_negmods_and_options(
    MEH_SCROLL_MODS, KC_P, MS_WHLD, MAC_LAYER_MASK, (uint8_t)~MEH_SCROLL_MODS,
    ko_option_activation_trigger_down | ko_option_no_reregister_trigger);

/* const key_override_t mac_hyper_nuhs_to_shift_minus = ko_make_with_layers_and_negmods( */
const key_override_t mac_hyper_nuhs_to_shift_minus = ko_make_basic(
    MOD_HYPR,               // Erwarte Hyper (Ctrl + Alt + Shift + GUI)
    KC_NUHS,                // Erwarte NUHS
    LSFT(KC_MINS)          // Ersetze mit Shift + Minus
);
// Array von Key Overrides


bool mac_process_record_user(uint16_t keycode, keyrecord_t* record) {
  if ((keycode == MAC_MEH_Y || keycode == MAC_MEH_SLSH) &&
      !record->tap.count && !record->event.pressed) {
    // Let key overrides see a modifier release before the Mod-Tap clears Meh.
    // This stops the wheel without typing F/P when Meh is released first.
    process_key_override(KC_LCTL, record);
  }

  switch (keycode) {
    case MAC_HYPR_TAB:
    case MAC_HYPR_HASH:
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
    case MAC_LOWER_DEL:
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
    case MAC_ALT_REP:  // LALT on hold, Repeat Key on tap.
      if (record->tap.count) {  // On tap.
        repeat_key_invoke(&record->event);  // Repeat the last key.
        return false;  // Skip default handling.
      }
      break;

    // Other macros...
  }
  return true;  // Continue default handling.
}



void mac_profile_reset(void) {
    hyper_hold_count = 0;
}
