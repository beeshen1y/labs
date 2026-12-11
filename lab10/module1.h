#ifndef MODULE1_H
#define MODULE1_H

#include "task.h"

// Загружает задачи из файла (формат строки: id;title;status;priority;deadline)
// Возвращает количество успешно загруженных задач (или -1 при ошибке открытия файла)
int load_tasks(const char *filename, Task *tasks, int max_tasks);

// Сохраняет текущий массив задач обратно в файл
// Возвращает 1 при успехе, 0 при ошибке
int save_tasks(const char *filename, const Task *tasks, int count);

#endif // MODULE1_H