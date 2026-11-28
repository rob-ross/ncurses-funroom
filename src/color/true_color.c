//  true_color.c
//
//  Created by Rob Ross on 11/22/26.
//
//  Copyright (c) 2026.  All rights reserved.

#define _XOPEN_SOURCE_EXTENDED
#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// call after start_color()
bool has_truecolor(void) {
    const char *ct = getenv("COLORTERM");
    return ct && (strcmp(ct, "truecolor") == 0 || strcmp(ct, "24bit") == 0) ;
}

int main(void) {
    bool truecolor = has_truecolor();
    if (truecolor) {
        setenv("TERM", "xterm-direct", 1);
    }

    initscr();
    start_color();

    if (truecolor && COLORS >= 16777216) {
        // 24-bit RGB mode (Ghostty, iTerm2, etc.)
        init_extended_pair(1, 0xFF6600, 0x101828);
    } else {
        // 256-color fallback (macOS Terminal.app)
        // Color 208 is orange, Color 17 is dark navy in the standard xterm-256 palette
        init_pair(1, 208, 17);
    }
    getch();
    attron(COLOR_PAIR(1));
    printw("TrueColor: %s | COLORS: %d\n", truecolor ? "yes" : "no", COLORS);
    attroff(COLOR_PAIR(1));

    refresh();
    getch();
    getch();
    endwin();
    return 0;
}

