#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"
#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"

#ifdef _WIN32
#include <windows.h>
#endif

static void read_line(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) != NULL) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
    }
}

static int read_int(const char *prompt, int *out_val) {
    char buf[64];
    char *endptr;
    printf("%s", prompt);
    read_line(buf, sizeof(buf));
    if (buf[0] == '\0') return 0;

    long val = strtol(buf, &endptr, 10);
    if (*endptr != '\0') return 0;
    *out_val = (int)val;
    return 1;
}

static void count_by_status(const Task *tasks, int count, int *todo, int *work, int *done) {
    *todo = *work = *done = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(tasks[i].status, "ToDo") == 0) (*todo)++;
        else if (strcmp(tasks[i].status, "Work") == 0) (*work)++;
        else if (strcmp(tasks[i].status, "Done") == 0) (*done)++;
    }
}

static void print_menu(int count, int todo, int work, int done) {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════╗\n");
    printf("║             КАНБАН-ДОСКА ЗАДАЧ (TASK BOARD)          ║\n");
    printf("╠══════════════════════════════════════════════════════╣\n");
    printf("║  Всего задач: %-3d | ToDo: %-2d | Work: %-2d | Done: %-2d   ║\n",
           count, todo, work, done);
    printf("╠══════════════════════════════════════════════════════╣\n");
    printf("║  [1] Показать доску и выгрузить в board.txt          ║\n");
    printf("║  [2] Перенести задачу между колонками                ║\n");
    printf("║  [3] Показать задачи по приоритету                   ║\n");
    printf("║  [4] Показать задачи по сроку выполнения             ║\n");
    printf("║  [5] Показать просроченные задачи                    ║\n");
    printf("║  [6] Сохранить изменения в tasks.txt                 ║\n");
    printf("║  [0] Выход из программы                              ║\n");
    printf("╚══════════════════════════════════════════════════════╝\n");
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Task tasks[MAX_TASKS];
    int count = load_tasks("tasks.txt", tasks, MAX_TASKS);
    if (count < 0) {
        count = 0;
        printf("[Инфо] Работа начата с пустым списком задач.\n");
    } else {
        printf("[OK] Загружено задач из 'tasks.txt': %d\n", count);
    }

    while (1) {
        int todo, work, done;
        count_by_status(tasks, count, &todo, &work, &done);
        print_menu(count, todo, work, done);

        int choice;
        if (!read_int("➤ Выберите пункт меню: ", &choice)) {
            printf("[Ошибка] Введите число от 0 до 6.\n");
            continue;
        }

        if (choice == 0) {
            printf("\nЗавершение работы. До свидания!\n");
            break;
        } else if (choice == 1) {
            render_and_export_board(tasks, count, "board.txt");
        } else if (choice == 2) {
            int id;
            char new_status[MAX_STATUS_LEN];
            if (!read_int("➤ Введите ID задачи: ", &id)) {
                printf("[Ошибка] ID задачи должен быть целым числом.\n");
                continue;
            }
            printf("➤ Введите целевую колонку (ToDo / Work / Done): ");
            read_line(new_status, sizeof(new_status));
            move_task(tasks, count, id, new_status);
        } else if (choice == 3) {
            show_tasks_by_priority(tasks, count);
        } else if (choice == 4) {
            show_tasks_by_deadline(tasks, count);
        } else if (choice == 5) {
            char cur_date[MAX_DATE_LEN];
            printf("➤ Введите текущую дату (YYYY-MM-DD, например 2026-12-04): ");
            read_line(cur_date, sizeof(cur_date));
            show_overdue_tasks(tasks, count, cur_date);
        } else if (choice == 6) {
            if (save_tasks("tasks.txt", tasks, count)) {
                printf("[Успех] Все задачи сохранены в 'tasks.txt'.\n");
            }
        } else {
            printf("[Ошибка] Пункта [%d] нет в меню. Введите от 0 до 6.\n", choice);
        }
    }

    return 0;
}
