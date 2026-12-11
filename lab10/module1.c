#include "module1.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static int is_positive_integer(const char *str) {
    if (str == NULL || *str == '\0') return 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isdigit((unsigned char)str[i])) return 0;
    }
    return atoi(str) > 0;
}

static int is_valid_status(const char *status) {
    return strcmp(status, "ToDo") == 0 ||
           strcmp(status, "Work") == 0 ||
           strcmp(status, "Done") == 0;
}

static int is_valid_date_format(const char *d) {
    if (d == NULL || strlen(d) != 10) return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (d[i] != '-') return 0;
        } else if (!isdigit((unsigned char)d[i])) {
            return 0;
        }
    }
    int y, m, day;
    if (sscanf(d, "%4d-%2d-%2d", &y, &m, &day) != 3) return 0;
    return (y >= 1970 && y <= 2100 && m >= 1 && m <= 12 && day >= 1 && day <= 31);
}

static void trim(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r' || s[len - 1] == ' ' || s[len - 1] == '\t')) {
        s[--len] = '\0';
    }
    char *start = s;
    while (*start == ' ' || *start == '\t') start++;
    if (start != s) memmove(s, start, strlen(start) + 1);
}

int load_tasks(const char *filename, Task *tasks, int max_tasks) {
    if (filename == NULL || tasks == NULL || max_tasks <= 0) return -1;

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("[Ошибка] Не удалось открыть файл '%s'.\n", filename);
        return -1;
    }

    char line[512];
    int count = 0;
    int line_num = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        line_num++;
        trim(line);
        if (line[0] == '\0') continue;

        char *parts[5];
        int part_idx = 0;
        char *token = strtok(line, ";");
        while (token != NULL && part_idx < 5) {
            trim(token);
            parts[part_idx++] = token;
            token = strtok(NULL, ";");
        }

        if (part_idx != 5 || token != NULL) {
            printf("[Предупреждение] Строка %d пропущена: неверное количество полей (ожидалось 5).\n", line_num);
            continue;
        }

        if (!is_positive_integer(parts[0])) {
            printf("[Предупреждение] Строка %d пропущена: некорректный номер задачи '%s'.\n", line_num, parts[0]);
            continue;
        }
        if (strlen(parts[1]) == 0) {
            printf("[Предупреждение] Строка %d пропущена: пустой заголовок.\n", line_num);
            continue;
        }
        if (!is_valid_status(parts[2])) {
            printf("[Предупреждение] Строка %d пропущена: неизвестный статус '%s'.\n", line_num, parts[2]);
            continue;
        }
        if (!is_positive_integer(parts[3])) {
            printf("[Предупреждение] Строка %d пропущена: некорректный приоритет '%s'.\n", line_num, parts[3]);
            continue;
        }
        if (!is_valid_date_format(parts[4])) {
            printf("[Предупреждение] Строка %d пропущена: некорректная дата '%s'.\n", line_num, parts[4]);
            continue;
        }

        if (count >= max_tasks) {
            printf("[Предупреждение] Достигнут лимит задач (%d).\n", max_tasks);
            break;
        }

        tasks[count].id = atoi(parts[0]);
        strncpy(tasks[count].title, parts[1], MAX_TITLE_LEN - 1);
        tasks[count].title[MAX_TITLE_LEN - 1] = '\0';
        strncpy(tasks[count].status, parts[2], MAX_STATUS_LEN - 1);
        tasks[count].status[MAX_STATUS_LEN - 1] = '\0';
        tasks[count].priority = atoi(parts[3]);
        strncpy(tasks[count].deadline, parts[4], MAX_DATE_LEN - 1);
        tasks[count].deadline[MAX_DATE_LEN - 1] = '\0';
        count++;
    }

    fclose(fp);

    if (line_num == 0) {
        printf("[Предупреждение] Файл '%s' пуст.\n", filename);
    }
    return count;
}

int save_tasks(const char *filename, const Task *tasks, int count) {
    if (filename == NULL || tasks == NULL || count < 0) return 0;

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("[Ошибка] Не удалось открыть файл '%s' для записи.\n", filename);
        return 0;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d;%s;%s;%d;%s\n",
                tasks[i].id,
                tasks[i].title,
                tasks[i].status,
                tasks[i].priority,
                tasks[i].deadline);
    }

    fclose(fp);
    return 1;
}
