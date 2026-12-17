/* Copyright 2020 Christopher Courtney, aka Drashna Jael're  (@drashna) <drashna@live.com>
 * Copyright 2019 Sunjun Kim
 * Copyright 2020 Ploopy Corporation
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

/* The Ploopy board reads these in its pointing-device hook at run time. */
#ifndef __ASSEMBLER__
extern int ploopy_profile_is_windows(void);
#endif

#define DYNAMIC_KEYMAP_LAYER_COUNT 8
#define POINTING_DEVICE_ROTATION_180
//#define POINTING_DEVICE_INVERT_X
//#define POINTING_DEVICE_INVERT_Y

// Trackball scrolling: override the A+ defaults (H 1.0, V 0.3).
#undef PLOOPY_DRAGSCROLL_DIVISOR_H
#undef PLOOPY_DRAGSCROLL_DIVISOR_V
// Trackball scrolling Geschwindigkeit, desto größer desto langsamer
#define PLOOPY_DRAGSCROLL_DIVISOR_H (ploopy_profile_is_windows() ? 6.0 : 24.0)
#define PLOOPY_DRAGSCROLL_DIVISOR_V (ploopy_profile_is_windows() ? 6.0 : 24.0)

/* Only Windows uses the high-resolution wheel report; macOS uses low-res ticks. */
#undef POINTING_DEVICE_HIRES_SCROLL_MULTIPLIER
#define POINTING_DEVICE_HIRES_SCROLL_MULTIPLIER 10

#define RGBLIGHT_LAYERS_OVERRIDE_RGB_OFF
