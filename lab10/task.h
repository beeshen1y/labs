#ifndef TASK_H
#define TASK_H

#define MAX_TASKS 100
#define MAX_TITLE_LEN 128
#define MAX_STATUS_LEN 16
#define MAX_DATE_LEN 16

typedef struct {
    int id;
    char title[MAX_TITLE_LEN];
    char status[MAX_STATUS_LEN];   // "ToDo", "Work", "Done"
    int priority;                  // Целое число >= 1 (1 - высший)
    char deadline[MAX_DATE_LEN];   // Формат "YYYY-MM-DD"
} Task;

#endif // TASK_H