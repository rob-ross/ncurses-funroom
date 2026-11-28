//  mouse_pointer.c
//
//  Created by Rob Ross on 11/21/26.
//
//  Copyright (c) 2026.  All rights reserved.

#include <ncurses.h>
#include <stdio.h>
/*
Shape names. Modern terminals follow standard CSS cursor names such as default, pointer, text, crosshair,
wait, grab, grabbing, not-allowed, and resize arrows like ew-resize or ns-resize

Terminal support. OSC 22 works in Kitty, Ghostty, foot, xterm, Konsole, mintty, Rio, and newer versions of iTerm2.
It is not supported in macOS Terminal.app, Windows Terminal, Alacritty, WezTerm, VTE-based terminals
(like GNOME Terminal), or inside multiplexers like tmux and zellij
*/
void set_mouse_pointer(const char *shape) {
    printf("\033]22;%s\033\\", shape);
    fflush(stdout);
}




int main() {
    initscr();
    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, nullptr);

    // Change pointer to a hand (CSS cursor name)
    set_mouse_pointer("pointer");
    getch();
    printw("Move your mouse inside the terminal. Press any key to exit.");
    refresh();
    getch();

    // Always reset back to default before exiting
    set_mouse_pointer("default");
    endwin();
    return 0;
}

