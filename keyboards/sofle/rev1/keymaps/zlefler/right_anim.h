#pragma once

#define ANIM_FRAME_COUNT 72

// Draws one frame of the 128x32 animation into the OLED buffer, advancing the
// frame every FRAME_DURATION ms. Safe to call every oled_task_user tick.
void render_right_anim(void);
