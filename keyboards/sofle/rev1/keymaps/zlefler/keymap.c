// Sofle RGB custom keymap
// Layers: QWERTY (Mac) | LOWER (symbols/numpad) | RAISE (nav/media) | WINDOWS (toggle) | GAMING (toggle)
// Combos: K+L = Enter | 9+0+- = toggle Windows | .+/+RShift = toggle Gaming
// Encoders: Left = Volume | Right = Scroll wheel
// rules.mk needs: COMBO_ENABLE = yes, ENCODER_MAP_ENABLE = yes, MOUSEKEY_ENABLE = yes

#include QMK_KEYBOARD_H

#include "moon.h"

enum sofle_layers {
    _QWERTY,
    _LOWER,
    _RAISE,
    _WINDOWS,
    _GAMING,
};

// --- Combos ---
const uint16_t PROGMEM kl_combo[]   = {KC_K, KC_L, COMBO_END};
const uint16_t PROGMEM win_combo[]  = {KC_9, KC_0, KC_MINS, COMBO_END};
const uint16_t PROGMEM game_combo[] = {KC_DOT, KC_SLSH, KC_PGUP, COMBO_END};
const uint16_t PROGMEM eq_combo[]   = {KC_0, KC_MINS, COMBO_END};
// red   blue    white.        equals red, parens/braces yellow

combo_t key_combos[] = {
    COMBO(kl_combo,   KC_ENT),
    COMBO(win_combo,  TG(_WINDOWS)),
    COMBO(game_combo, TG(_GAMING)),
    COMBO(eq_combo, KC_EQL)
};


enum custom_keycodes {
    CK_OSMOD = SAFE_RANGE,
    CK_FXNX,  // jump to next rgb effect family
    CK_FXPV,  // jump to previous rgb effect family
};

#ifdef RGBLIGHT_ENABLE
// UG_NEXT steps one mode at a time, and the 10 enabled effects expand to 42 modes
// (static gradient alone is 10 near-identical neighbours). These jump between the
// first mode of each effect instead, so browsing takes 10 presses rather than 42.
static const uint8_t rgb_families[] = {
    RGBLIGHT_MODE_STATIC_LIGHT,
#    ifdef RGBLIGHT_EFFECT_BREATHING
    RGBLIGHT_MODE_BREATHING,
#    endif
#    ifdef RGBLIGHT_EFFECT_RAINBOW_MOOD
    RGBLIGHT_MODE_RAINBOW_MOOD,
#    endif
#    ifdef RGBLIGHT_EFFECT_RAINBOW_SWIRL
    RGBLIGHT_MODE_RAINBOW_SWIRL,
#    endif
#    ifdef RGBLIGHT_EFFECT_SNAKE
    RGBLIGHT_MODE_SNAKE,
#    endif
#    ifdef RGBLIGHT_EFFECT_KNIGHT
    RGBLIGHT_MODE_KNIGHT,
#    endif
#    ifdef RGBLIGHT_EFFECT_CHRISTMAS
    RGBLIGHT_MODE_CHRISTMAS,
#    endif
#    ifdef RGBLIGHT_EFFECT_STATIC_GRADIENT
    RGBLIGHT_MODE_STATIC_GRADIENT,
#    endif
#    ifdef RGBLIGHT_EFFECT_RGB_TEST
    RGBLIGHT_MODE_RGB_TEST,
#    endif
#    ifdef RGBLIGHT_EFFECT_ALTERNATING
    RGBLIGHT_MODE_ALTERNATING,
#    endif
#    ifdef RGBLIGHT_EFFECT_TWINKLE
    RGBLIGHT_MODE_TWINKLE,
#    endif
};
#    define RGB_FAMILY_COUNT (sizeof(rgb_families) / sizeof(rgb_families[0]))

static void rgb_family_step(bool forward) {
    uint8_t mode = rgblight_get_mode();
    uint8_t idx  = 0;
    // the current family is the last base mode that is still <= the current mode
    for (uint8_t i = 0; i < RGB_FAMILY_COUNT; i++) {
        if (rgb_families[i] <= mode) {
            idx = i;
        }
    }
    idx = forward ? (idx + 1) % RGB_FAMILY_COUNT
                  : (idx + RGB_FAMILY_COUNT - 1) % RGB_FAMILY_COUNT;
    rgblight_mode(rgb_families[idx]);
}
#endif

// blue. green.           blue, orange, blue *(red) orange
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
#ifdef RGBLIGHT_ENABLE
        case CK_FXNX:
            if (record->event.pressed) rgb_family_step(true);
            return false;
        case CK_FXPV:
            if (record->event.pressed) rgb_family_step(false);
            return false;
#endif
        case CK_OSMOD: // allows raised semicolon to work as ctrl+shift when on windows layer
            if (record->event.pressed) {
                if (IS_LAYER_ON(_WINDOWS)) {
                    register_mods(MOD_BIT(KC_LCTL) | MOD_BIT(KC_LSFT));
                } else {
                    register_mods(MOD_BIT(KC_LALT) | MOD_BIT(KC_LSFT));
                }
            } else {
                unregister_mods(MOD_BIT(KC_LCTL) | MOD_BIT(KC_LSFT) | MOD_BIT(KC_LALT));
            }
            return false;
        case LSFT_T(KC_F24):
            if (record->tap.count && record->event.pressed) {
                caps_word_on();
                return false;  // skip sending F24
            }
            return true;  // let mod-tap handle hold normally
    }
    return true;
}

// --- Keymaps ---
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/*
 * QWERTY (Mac base)
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  `   |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  |  -   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |CapsWd|   Q  |   W  |   E  |   R  |   T  |                    |   Y  |   U  |   I  |   O  |   P  |  \   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |LShift|   A  |   S  |   D  |   F  |   G  |-------.    ,-------|   H  |   J  |   K  |   L  | ;/Sft|  '   |
 * |------+------+------+------+------+------|  MUTE |    |       |------+------+------+------+------+------|
* |LCtrl  |   Z  |   X  |   C  |   V  |   B  |-------|    |-------|   N  |   M  |   ,  |   .  |   /  |RShift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            | Esc  | LCtl | LAlt |LWR/En|/Cmd/Tab/       \S/Bsp \  |RSE/Sp| Del  |  =   |  -   |
 *            |      |      |      |      |/      /         \      \ |      |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_QWERTY] = LAYOUT(
  QK_GESC,   KC_1,    KC_2,     KC_3,    KC_4,    KC_5,                   KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS,
  CW_TOGG,   KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                               KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSLS,
  KC_LSFT,  KC_A,    KC_S,     KC_D,    KC_F,    KC_G,                               KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
  KC_TAB,  MT(MOD_LALT,KC_Z), KC_X,    KC_C,    KC_V,    KC_B,    KC_MUTE,          XXXXXXX, KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_PGUP,
              KC_ESC, KC_LCTL, KC_LALT, LT(_LOWER,KC_ENT), MT(MOD_LGUI,KC_TAB),  MT(MOD_LSFT,KC_BSPC), LT(_RAISE,KC_SPC), KC_DEL, KC_EQL, KC_PGDN
),

/*
 * LOWER — symbols on left, numpad on right
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * | Esc  |  F1  |  F2  |  F3  |  F4  |  F5  |                    |  F6  |  F7  |  F8  |  F9  | F10  | F11  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |  `   |   !  |   @  |   #  |   $  |   %  |                    |   7  |   8  |   9  |   -  |   /  | F12  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |   ^  |   &  |   *  |   (  |   )  |-------.    ,-------|   4  |   5  |   6  |   +  |   *  | Bspc |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |      |   [  |   ]  |   {  |   }  |-------|    |-------|   1  |   2  |   3  |   .  |   =  |Enter |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |      |      |/       /         \      \  |   0  |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_LOWER] = LAYOUT(
  KC_ESC,   KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                              KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
  KC_GRV,   KC_EXLM, KC_AT,   KC_LBRC, KC_RBRC,  KC_DLR,                            KC_SLSH, KC_7,    KC_8,    KC_9,    KC_MINS, KC_F12,
  _______,  KC_CIRC, KC_AMPR, KC_LPRN, KC_RPRN, KC_PERC,                         KC_BSPC, KC_4,    KC_5,    KC_6,    KC_PLUS, KC_ASTR,
  _______,  _______, KC_ASTR, KC_LCBR, KC_RCBR, KC_HASH, KC_LPRN,          _______, KC_EQL,  KC_1,    KC_2,    KC_3,    KC_DOT,  KC_ENT,
                      _______, _______, _______, _______, _______,          KC_DEL, KC_0,    _______, _______, _______
),

/*
 * RAISE — RGB + media on left, navigation on right
 * Top two rows are RGB: "up" variants on the number row, "down" variants directly below.
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |RGBtog|Mode+ |Hue+  |Sat+  |Val+  |Spd+  |                    |      |      |      |      |      | BOOT |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |Mode- |Hue-  |Sat-  |Val-  |Spd-  |                    | PgUp | Home |  Up  | End  |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |Fam-  |Fam+  |      | Prev | Next |-------.    ,-------|PgDn  | Left | Down |Right |OSMod |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |      |      |      | Play |      |-------|    |-------|      |CS-Tab| C-Tab|      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |      |      |/       /         \      \  |      |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_RAISE] = LAYOUT(
  UG_TOGG,  UG_NEXT, UG_HUEU, UG_SATU, UG_VALU, UG_SPDU,                            _______, _______, _______, _______, _______, QK_BOOT,
  _______,  UG_PREV, UG_HUED, UG_SATD, UG_VALD, UG_SPDD,                            KC_PGUP, KC_HOME, KC_UP,   KC_END,  _______, _______,
  _______,  CK_FXPV, CK_FXNX, _______, KC_MPRV, KC_MNXT,                            KC_PGDN, KC_LEFT, KC_DOWN, KC_RGHT, CK_OSMOD,  _______,
  _______,  _______, _______, _______, KC_MPLY, _______, _______,          _______, _______, C(S(KC_TAB)), C(KC_TAB), _______, _______, _______,
                      _______, _______, _______, _______, _______,          _______, _______, _______, _______, _______
),

/*
 * WINDOWS — toggle overlay, swaps GUI/Ctrl, Z-hold = Alt
 * Combo: 9 + 0 + - (top row far right)
 */
[_WINDOWS] = LAYOUT(
  _______,  _______, _______, _______, _______, _______,                            _______, _______, _______, _______, _______, _______,
  _______,  _______, _______, _______, _______, _______,                            _______, _______, _______, _______, _______, _______,
  _______,  _______, _______, _______, _______, _______,                            _______, _______, _______, _______, _______, _______,
  _______,  MT(MOD_LALT,KC_Z), _______, _______, _______, _______, _______,_______, _______, _______, _______, _______, _______, _______,
              _______, KC_LGUI, _______, _______, MT(MOD_LCTL,KC_TAB),     _______, _______, _______, _______, _______
),

/*
 * GAMING — toggle overlay, ESDF arrows, G=F, 5=VolUp, T=VolDn
 * Combo: . + / + RShift (bottom row far right)
 */
[_GAMING] = LAYOUT(
  _______,  _______, _______, _______, _______, _______,                            _______, _______, _______, _______, _______, _______,
  _______,  _______, _______, KC_UP,   _______, _______,                            _______, _______, _______, _______, _______, _______,
  _______,  _______, KC_LEFT, KC_DOWN, KC_RGHT, KC_F,                               _______, _______, _______, _______, _______, _______,
  _______,  _______, _______, _______, _______, _______, _______,          _______, _______, _______, _______, _______, _______, _______,
                      _______, _______, _______, KC_SPC, _______,          _______, _______, _______, _______, _______
),

};

// --- Encoders ---
#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_QWERTY]  = { ENCODER_CCW_CW(KC_VOLU, KC_VOLD), ENCODER_CCW_CW(MS_WHLU, MS_WHLD) },
    [_LOWER]   = { ENCODER_CCW_CW(KC_VOLU, KC_VOLD), ENCODER_CCW_CW(MS_WHLU, MS_WHLD) },
    [_RAISE]   = { ENCODER_CCW_CW(KC_VOLU, KC_VOLD), ENCODER_CCW_CW(MS_WHLU, MS_WHLD) },
    [_WINDOWS] = { ENCODER_CCW_CW(KC_VOLU, KC_VOLD), ENCODER_CCW_CW(MS_WHLU, MS_WHLD) },
    [_GAMING]  = { ENCODER_CCW_CW(KC_VOLU, KC_VOLD), ENCODER_CCW_CW(MS_WHLU, MS_WHLD) },
};
#endif

// --- OLED ---
#ifdef OLED_ENABLE

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    if (!is_keyboard_master()) {
        return OLED_ROTATION_270; // rotate right side
    }
    return rotation;
}

static void render_layer_name(void) {
    switch (get_highest_layer(layer_state)) {
        case _QWERTY:
            oled_write_ln_P(PSTR("MAC"), false);
            break;
        case _LOWER:
            oled_write_ln_P(PSTR("lower"), false);
            break;
        case _RAISE:
            oled_write_ln_P(PSTR("raise"), false);
            break;
        case _WINDOWS:
            oled_write_ln_P(PSTR("WIN"), false);
            break;
        case _GAMING:
            oled_write_ln_P(PSTR("GAME"), false);
            break;
        default:
            oled_write_ln_P(PSTR("???"), false);
    }
}

// moon animation - rotate 270
static int c_frame = 0;
bool first_render = true;
static void render_moon_anim(void) {
    
    if (first_render) {
        oled_write_raw_P( frame, ANIM_SIZE);
        first_render = 0;
    } else {
        change_frame_bytewise(c_frame);
    }
    c_frame = c_frame+1 > IDLE_FRAMES ? 0 : c_frame+1;
}

bool oled_task_user(void) {
    if (last_input_activity_elapsed() > OLED_TIMEOUT){
        oled_off();
        return false;
    }
    if (is_keyboard_master()) {
        oled_write_ln_P(PSTR("Layer:"), false);
        render_layer_name();
    } else {
        // render_bongo_cat();
        render_moon_anim();
    }
    return false;
}


// ---- RGB ----
static uint32_t key_timer;           // timer for last keyboard activity, use 32bit value and function to make longer idle time possible
static void refresh_rgb(void);       // refreshes the activity timer and RGB, invoke whenever any activity happens
static void check_rgb_timeout(void); // checks if enough time has passed for RGB to timeout
bool is_rgb_timeout = false;         // store if RGB has timed out or not in a boolean

void refresh_rgb(void) {
    key_timer = timer_read32(); // store time of last refresh
    if (is_rgb_timeout)
    {
        is_rgb_timeout = false;
        rgblight_wakeup();
    }
}
void check_rgb_timeout(void) {
    if (!is_rgb_timeout && timer_elapsed32(key_timer) > RGBLIGHT_TIMEOUT) // check if RGB has already timeout and if enough time has passed
    {
        rgblight_suspend();
        is_rgb_timeout = true;
    }
}
/* Then, call the above functions from QMK's built in post processing functions like so */
/* Runs at the end of each scan loop, check if RGB timeout has occurred or not */
void housekeeping_task_user(void) {
#ifdef RGBLIGHT_TIMEOUT
    check_rgb_timeout();
#endif
}
/* Runs after each key press, check if activity occurred */
void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
#ifdef RGBLIGHT_TIMEOUT
    if (record->event.pressed)
        refresh_rgb();
#endif
}
/* Runs after each encoder tick, check if activity occurred */
void post_encoder_update_user(uint8_t index, bool clockwise) {
#ifdef RGBLIGHT_TIMEOUT
    refresh_rgb();
#endif
}

#endif