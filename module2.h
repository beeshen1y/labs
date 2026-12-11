#ifndef MODULE2_H
#define MODULE2_H

#include "task.h"

// Переносит задачу с номером task_id в колонку new_status.
// Допустимые переходы: ToDo <-> Work, Work <-> Done (нельзя перепрыгнуть ToDo -> Done).
// Возвращает 1 при успехе, 0 при ошибке или недопустимом переходе.
int move_task(Task *tasks, int count, int task_id, const char *new_status);

#endif // MODULE2_H