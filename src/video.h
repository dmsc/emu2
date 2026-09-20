#pragma once

#include <stdint.h>

// Returns 1 if video emulation is active.
int video_active(void);
// Writes a character to the video screen
void video_putch(char ch);
// Get current column in current page
int video_get_col(void);
// Initializes emulated video memory and tables
void video_init_mem(void);
