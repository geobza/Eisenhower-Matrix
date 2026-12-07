#include "item.h"

TaskResult add_task(TaskList *list, const char *title, QuadrantId quad) {
    // when adding an item, create at x coordinate of inner box, stretch until end border
    // for each new item, the new item x pos must be starting at the end of the height of the prev item
    TaskResult a = {0};
    return a;
}
void remove_task(TaskList *list, int index) {
    return;
}
void search_task(TaskList *list, const char *text) {
    return;
} // match text by character like nvim // ctrl+f search
void free_list(TaskList *list) {
    return;
}