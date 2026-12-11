#ifndef MODULE4_H
#define MODULE4_H

#include "task.h"

// Рисует доску из 3 колонок (ToDo, Work, Done) в консоль и сохраняет в board_filename
void render_and_export_board(const Task *tasks, int count, const char *board_filename);

#endif // MODULE4_H
