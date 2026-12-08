#include "ui.h"

static void init_quadrant(Quadrant *q, const char *title, int h, int w, int y, int x) {
    q->title = title;
    q->box = newwin(h, w, y, x);
    box(q->box, 0, 0);
    q->inner = (derwin(q->box, h - 2, w - 2, 1, 1));
    q->count = 0;
    wrefresh(q->box);
}

void init_screen(void) {

    initscr();
    start_color();
    use_default_colors();
    init_pair(1, COLOR_GREEN, -1);
    set_escdelay(25);
    timeout(500);
    cbreak;
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    refresh();
    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    init_quadrant(&q[0], "Urgent & Important", rows / 2,        cols / 2,        0,               0);
    init_quadrant(&q[1], "Urgent & Not Important", rows / 2,        cols - cols / 2, 0,        cols / 2);
    init_quadrant(&q[2], "Not Urgent & Important", rows - rows / 2, cols / 2,        rows / 2,        0);
    init_quadrant(&q[3], "Not Urgent & Not Important", rows - rows / 2, cols - cols / 2, rows / 2, cols / 2);

    for (int i = 0; i < 4; i++) {
        draw_title(&q[i], i == active);
    }
}

void handle_key(int ch) { 
    static bool insert = false, blink_on = false;

    if (insert) {
        if (ch == ERR) {
            blink_on = !blink_on;
            highlight_title(&q[active], blink_on);
        } else if (ch == 27 || ch == KEY_ENTER || ch == '\n') { // leave insert mode
            insert = false;
            draw_title(&q[active], true);
        }
        return;
    }
    if (ch == '\t') {
        int prev = active;
        active = (active + 1) % 4;
        draw_title(&q[prev], false);
        draw_title(&q[active], true);
    }

    if (ch == KEY_RIGHT || ch == KEY_LEFT || ch == 'h' || ch == 'l') {
        int prev = active;
        active ^= 1;
        draw_title(&q[prev], false);
        draw_title(&q[active], true);
    }
    
    if (ch == KEY_UP || ch == KEY_DOWN || ch == 'k' || ch == 'j') {
        int prev = active;
        active ^= 2;
        draw_title(&q[prev], false);
        draw_title(&q[active], true);
    }

    if (ch == KEY_ENTER || ch == '\n' || ch == 'i') { // select and go into quadrant
        insert = true;
        blink_on = true;
        highlight_title(&q[active], blink_on);
    } 
    
    if ((ch == KEY_BACKSPACE || ch == 'd') && insert == true) { // should be paired with active hover state signal on item. should also have confirmation prompt (e.g., "are you sure?")
    // remove_item_prompt()
    }

    if (ch == 'a' && insert == true) {
        add_item_prompt(&q[active]);
    }
}

void add_item_prompt(Quadrant *q) {
    // draw blank canvas, prompt for title and optional description
    // once the user confirms their the choice the screen should delete and the item should be added

    // ability to configure future UI options: either through full window overlay or hovering panel with potential transparency

    return;
}
void remove_item_prompt(Quadrant *q) {
    return;
}
void action_confirmation_prompt(Quadrant *q) {
    return;
}

void delete_screen(void) {
    for (int i = 0; i < 4; i++) {
        delwin(q[i].inner); 
        delwin(q[i].box);
    }
    endwin();
}