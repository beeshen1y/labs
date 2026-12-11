#include "module2.h"
#include <stdio.h>
#include <string.h>

static int status_rank(const char *status) {
if (strcmp(status, "ToDo") == 0) return 1;
if (strcmp(status, "Work") == 0) return 2;
if (strcmp(status, "Done") == 0) return 3;
return -1;
}

int move_task(Task *tasks, int count, int task_id, const char *new_status) {
if (tasks == NULL || count <= 0) {
printf("[Ошибка] Список задач пуст.\n");
return 0;
}
if (new_status == NULL || status_rank(new_status) == -1) {
printf("[Ошибка] Недопустимая колонка '%s'. Используйте: ToDo, Work или Done.\n",
new_status ? new_status : "NULL");
return 0;
}

int idx = -1;
for (int i = 0; i < count; i++) {
if (tasks[i].id == task_id) {
idx = i;
break;
}
}

if (idx == -1) {
printf("[Ошибка] Задача с номером #%d не найдена.\n", task_id);
return 0;
}

const char *old_status = tasks[idx].status;
if (strcmp(old_status, new_status) == 0) {
printf("[Инфо] Задача #%d уже находится в колонке '%s'.\n", task_id, new_status);
return 0;
}

int old_r = status_rank(old_status);
int new_r = status_rank(new_status);

// Разрешаем переход только в соседнюю колонку (разница рангов равна 1)
if (old_r == -1 || (new_r - old_r != 1 && old_r - new_r != 1)) {
printf("[Ошибка] Недопустимый переход для задачи #%d: '%s' -> '%s' (нельзя перескакивать через колонку Work).\n",
task_id, old_status, new_status);
return 0;
}

strncpy(tasks[idx].status, new_status, MAX_STATUS_LEN - 1);
tasks[idx].status[MAX_STATUS_LEN - 1] = '\0';
printf("[Успех] Задача #%d ('%s') перенесена: %s -> %s.\n",
task_id, tasks[idx].title, old_status, new_status);
return 1;
}