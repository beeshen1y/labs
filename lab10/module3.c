#include "module3.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Проверяет формат даты (YYYY-MM-DD) и извлекает год, месяц и день
static int parse_date(const char *date_str, int *year, int *month, int *day) {
    if (date_str == NULL || strlen(date_str) != 10) return 0;

    // Проверка символов: на 4-й и 7-й позициях должны быть дефисы, остальные — цифры
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (date_str[i] != '-') return 0;
        } else if (!isdigit((unsigned char)date_str[i])) {
            return 0;
        }
    }

    // Разбираем строку в числа и проверяем адекватность значений
    if (sscanf(date_str, "%4d-%2d-%2d", year, month, day) != 3) return 0;
    if (*year < 1970 || *year > 2100 || *month < 1 || *month > 12 || *day < 1 || *day > 31) {
        return 0;
    }
    return 1;
}

// Сравнивает две даты: возвращает < 0 (d1 раньше), 0 (равны) или > 0 (d1 позже)
static int compare_dates(const char *d1, const char *d2) {
    int y1, m1, day1, y2, m2, day2;
    parse_date(d1, &y1, &m1, &day1);
    parse_date(d2, &y2, &m2, &day2);

    if (y1 != y2) return y1 - y2;
    if (m1 != m2) return m1 - m2;
    return day1 - day2;
}

// Компаратор для qsort: сортирует задачи по возрастанию приоритета
static int cmp_priority(const void *a, const void *b) {
    return ((const Task *)a)->priority - ((const Task *)b)->priority;
}

// Компаратор для qsort: сортирует задачи от раннего дедлайна к позднему
static int cmp_deadline(const void *a, const void *b) {
    return compare_dates(((const Task *)a)->deadline, ((const Task *)b)->deadline);
}

// Выводит задачи, отсортированные по приоритету (не изменяя исходный массив)
void show_tasks_by_priority(const Task *tasks, int count) {
    if (tasks == NULL || count <= 0) {
        printf("Список задач пуст.\n");
        return;
    }

    // Выделяем память под копию массива, чтобы сохранить оригинальный порядок задач
    Task *copy = (Task *)malloc((size_t)count * sizeof(Task));
    if (copy == NULL) {
        printf("[Ошибка] Не удалось выделить память.\n");
        return;
    }

    // Фильтрация: копируем только задачи с корректным приоритетом (> 0)
    int valid = 0;
    for (int i = 0; i < count; i++) {
        if (tasks[i].priority > 0) {
            copy[valid++] = tasks[i];
        }
    }

    // Стандартная быстрая сортировка валидных задач
    qsort(copy, (size_t)valid, sizeof(Task), cmp_priority);

    printf("\n=== Задачи по приоритету ===\n");
    if (valid == 0) {
        printf("Корректных задач нет.\n");
    } else {
        for (int i = 0; i < valid; i++) {
            printf("#%d | Приоритет: %d | %s [%s] (до %s)\n",
                   copy[i].id, copy[i].priority, copy[i].title, copy[i].status, copy[i].deadline);
        }
    }
    free(copy);
}

// Выводит задачи, отсортированные по сроку выполнения (дедлайну)
void show_tasks_by_deadline(const Task *tasks, int count) {
    if (tasks == NULL || count <= 0) {
        printf("Список задач пуст.\n");
        return;
    }

    // Создаём копию массива для безопасной сортировки
    Task *copy = (Task *)malloc((size_t)count * sizeof(Task));
    if (copy == NULL) {
        printf("[Ошибка] Не удалось выделить память.\n");
        return;
    }

    // Отбираем только задачи с корректно заданной датой
    int valid = 0, y, m, d;
    for (int i = 0; i < count; i++) {
        if (parse_date(tasks[i].deadline, &y, &m, &d)) {
            copy[valid++] = tasks[i];
        }
    }

    qsort(copy, (size_t)valid, sizeof(Task), cmp_deadline);

    printf("\n=== Задачи по сроку ===\n");
    if (valid == 0) {
        printf("Задач с корректной датой нет.\n");
    } else {
        for (int i = 0; i < valid; i++) {
            printf("#%d | Срок: %s | %s [%s] (приоритет %d)\n",
                   copy[i].id, copy[i].deadline, copy[i].title, copy[i].status, copy[i].priority);
        }
    }
    free(copy);
}

// Ищет и выводит невыполненные задачи, срок которых уже прошёл
void show_overdue_tasks(const Task *tasks, int count, const char *current_date) {
    if (tasks == NULL || count <= 0) {
        printf("Список задач пуст.\n");
        return;
    }

    // Проверяем, что переданная текущая дата имеет правильный формат
    int y, m, d;
    if (!parse_date(current_date, &y, &m, &d)) {
        printf("[Ошибка] Некорректная текущая дата '%s'. Ожидается YYYY-MM-DD.\n",
               current_date ? current_date : "NULL");
        return;
    }

    printf("\n=== Просроченные задачи (на %s) ===\n", current_date);
    int found = 0;
    for (int i = 0; i < count; i++) {
        // Пропускаем уже выполненные задачи и задачи с битой датой
        if (strcmp(tasks[i].status, "Done") == 0) continue;
        if (!parse_date(tasks[i].deadline, &y, &m, &d)) continue;

        // Если дедлайн меньше текущей даты — задача просрочена
        if (compare_dates(tasks[i].deadline, current_date) < 0) {
            printf("#%d | ПРОСРОЧЕНО (%s) | %s [%s] (приоритет %d)\n",
                   tasks[i].id, tasks[i].deadline, tasks[i].title, tasks[i].status, tasks[i].priority);
            found++;
        }
    }

    if (found == 0) {
        printf("Просроченных задач нет.\n");
    }
}
