#ifndef DISPLAY_H
#define DISPLAY_H

#define WINDOW_W 1024
#define WINDOW_H 768

void *display_init();
int display_deinit();
int display_draw(void *window);
int display_window_closing();

#endif // UI_DISPLAY_H
