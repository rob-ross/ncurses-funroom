//  x_direct.c
//
//  Created by Rob Ross on 11/22/26.
//
//  Copyright (c) 2026.  All rights reserved.

#define _XOPEN_SOURCE_EXTENDED
#include <ncurses.h>
#include <stdlib.h>

void print_gradient() {

    const char * s="/\\";
    int slen = 2;

    for (int colnum = 0; colnum<77; colnum++) {
        int r = 255-(colnum*255/76);
        int g = (colnum*510/76);
        int b = (colnum*255/76);
        if (g>255) g = 510-g;
        printf("\033[48;2;%d;%d;%dm", r,g,b);
        printf("\033[38;2;%d;%d;%dm", 255-r,255-g,255-b);
        printf("%c\033[0m", s[ (int)(colnum % 2) ]) ;
    }
    printf("\n");

}

int main() {
    // Tell ncurses 6+ to use 24-bit direct RGB color indexing
    setenv("TERM", "xterm-direct", 1);
    print_gradient();
    initscr();
    start_color();

    // Pair 1: Bright orange (0xFF6600) on dark navy (0x101828)
    init_extended_pair(1, 0xFF6600, 0x101828);

    attron(COLOR_PAIR(1));
    printw("COLORS available: %d\n", COLORS);
    attroff(COLOR_PAIR(1));
    getch();
    refresh();
    getch();
    endwin();
    return 0;
}

