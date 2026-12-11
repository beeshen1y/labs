#ifndef MODULE3_H
#define MODULE3_H

#include "task.h"

void show_tasks_by_priority(const Task *tasks, int count);
void show_tasks_by_deadline(const Task *tasks, int count);
void show_overdue_tasks(const Task *tasks, int count, const char *current_date);

#endif // MODULE3_H
