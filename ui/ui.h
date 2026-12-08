#ifndef UI_H
#define UI_H

#include <ncurses.h>
#include <panel.h>
#include <stdbool.h>
#include "item/item.h"
#define QUADRANT_WIDTH 100
#define QUADRANT_HEIGHT 100


/*
 * UI PLAN: *
 * - be able to navigate UI through typing commands, and through arrow keys / vim motions
 * - render quadrants as their own windows and combine or as one?
 * 
 * Q = quit
 * TAB, LEFT, RIGHT, UP, DOWN = move between quadrants
 * ENTER = select quadrant 
 * UP / DOWN = move up / down between items in the quadrant
 * ENTER = select item, BACKSPACE = remove item,
 * command to add item in quadrant?
 * 
 * 
 * when it comes to selecting items in the quadrant:
 * - should be able to shift items up / down
 * - should be able to move items to different quadrants (after confirmation to avoid misinput)
 * 
*/

enum commands { ENTER, A, R, M, ESC };
enum direction { UP, DOWN, RIGHT, LEFT }; 
static Quadrant q[4];
static int active = 0;

void init_screen(void);
static void init_quadrant(Quadrant *q, const char *title, int h, int w, int y, int x);
void draw_screen(WINDOW *win, Quadrant q, const TaskList *tasks, int count, int selected, int scroll); // refresh upon updating
void delete_screen(void);
void handle_key(int ch);

void action_confirmation_prompt(Quadrant *q);

void add_item_prompt(Quadrant *q);

void remove_item_prompt(Quadrant *q);

static void draw_title(const Quadrant *q, bool highlighted) {
    if (highlighted) wattron(q->box, A_REVERSE);
    mvwprintw(q->box, 0, 2, " %s ", q->title);
    if (highlighted) wattroff(q->box, A_REVERSE);
    wrefresh(q->box); 
}

static void highlight_title(const Quadrant *q, bool highlighted) {
    if (highlighted) wattron(q->box, COLOR_PAIR(1) | A_REVERSE);
    mvwprintw(q->box, 0, 2, " %s ", q->title);
    if (highlighted) wattroff(q->box, COLOR_PAIR(1) | A_REVERSE);
    wrefresh(q->box);
}

#endif