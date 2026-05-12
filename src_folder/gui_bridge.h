#ifndef GUI_BRIDGE_H
#define GUI_BRIDGE_H

void setup_gui(int argc, char *argv[]);
void update_ui_result(const char *result);

// Declare the Zig function so C knows it exists
extern void calculate_and_display_fib(const char *input);

#endif