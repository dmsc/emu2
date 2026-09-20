#pragma once
#include <stdint.h>

int getch(int detect_brk);
int kbhit(void);
void suspend_keyboard(void);
// Disable throttling the next keyboard calls
void keyb_wakeup(void);
