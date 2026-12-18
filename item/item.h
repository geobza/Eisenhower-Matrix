#ifndef ITEM_H
#define ITEM_H

#define MAX_TASKS 100
#define MAX_TEXT 128

#include <stdbool.h>
#include <ncurses.h>
#include <iostream>

/* 
 *
 * ADD DYNAMIC ARRAY SPACING IN THE FUTURE
 * 
*/
typedef enum {
    Q_URGENT_IMPORTANT,
    Q_URGENT_NOT_IMPORTANT,
    Q_NOT_URGENT_IMPORTANT,
    Q_NOT_URGENT_NOT_IMPORTANT,
    Q_COUNT
} QuadrantId;

typedef enum {
    TASK_OK,
    TASK_ERR_FULL,
    TASK_ERR_INVALID
} TaskResult;

typedef struct {
    WINDOW *box;
    WINDOW *inner;
    const char *title;
    char items[32][64];
    int count;
} Quadrant;

typedef struct {
    char *title[MAX_TEXT];
    char *desc[MAX_TEXT];
    Quadrant quad;
    bool completed;
} Task;

typedef struct {
   Task *tasks[Q_COUNT][MAX_TASKS];
   int count[Q_COUNT];
} TaskList;

TaskResult add_task(TaskList *list, const char *title, QuadrantId q);
void remove_task(TaskList *list, int index);
void search_task(TaskList *list, const char *text); // match text by character like nvim // ctrl+f search
void free_list(TaskList *list);

#endif
