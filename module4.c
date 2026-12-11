#include "module4.h"
#include <stdio.h>
#include <string.h>

#define COL_INNER_WIDTH 22  // Ширина содержимого внутри одной колонки (в символах)

// Подсчёт реального количества символов UTF-8 (обычный strlen считает байты,
// из-за чего русские буквы занимают 2 байта и ломают выравнивание столбцов)
static int utf8_strlen(const char *s) {
    int len = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        // В UTF-8 дополнительные байты символа начинаются с битов 10xxxxxx (0x80).
        // Считаем только стартовые байты каждого символа.
        if ((s[i] & 0xC0) != 0x80) len++;
    }
    return len;
}

// Печатает текст в ячейке и добивает её пробелами справа до фиксированной ширины
static void print_padded_cell(FILE *out, const char *text, int width) {
    int vis_len = utf8_strlen(text);
    fprintf(out, " %s", text);
    for (int i = vis_len; i < width; i++) {
        fputc(' ', out);
    }
    fputc(' ', out);
}

// Выводит строку str указанное число раз (нужно для рисования горизонтальных линий рамки)
static void print_repeat(FILE *out, const char *str, int times) {
    for (int i = 0; i < times; i++) {
        fputs(str, out);
    }
}

// Формирует строку "#id Название" и безопасно обрезает её по ширине колонки,
// не разрезая многобайтовые символы UTF-8 посередине
static void format_task_cell(const Task *t, char *buf, size_t buf_size) {
    char full[256];
    snprintf(full, sizeof(full), "#%d %s", t->id, t->title);

    int vis_len = 0;
    size_t byte_pos = 0;
    while (full[byte_pos] != '\0' && vis_len < COL_INNER_WIDTH && byte_pos + 5 < buf_size) {
        unsigned char c = (unsigned char)full[byte_pos];
        // Определяем, сколько байт занимает текущий символ UTF-8 (от 1 до 4)
        size_t char_bytes = (c < 0x80) ? 1 : ((c & 0xE0) == 0xC0) ? 2 : ((c & 0xF0) == 0xE0) ? 3 : 4;
        if (byte_pos + char_bytes >= buf_size) break;

        // Копируем символ целиком побайтово
        for (size_t k = 0; k < char_bytes; k++) {
            buf[byte_pos + k] = full[byte_pos + k];
        }
        byte_pos += char_bytes;
        vis_len++;
    }
    buf[byte_pos] = '\0'; // Завершаем строку нуль-терминатором
}

// Универсальная функция отрисовки доски в любой поток (в консоль stdout или в файл)
static void write_board_to_stream(FILE *out, const Task *tasks, int count) {
    // Три массива указателей для распределения задач по колонкам (без копирования структур)
    const Task *todo[MAX_TASKS];
    const Task *work[MAX_TASKS];
    const Task *done[MAX_TASKS];
    int n_todo = 0, n_work = 0, n_done = 0;

    // Распределяем задачи по статусам
    if (tasks != NULL && count > 0) {
        for (int i = 0; i < count; i++) {
            if (strcmp(tasks[i].status, "ToDo") == 0 && n_todo < MAX_TASKS) {
                todo[n_todo++] = &tasks[i];
            } else if (strcmp(tasks[i].status, "Work") == 0 && n_work < MAX_TASKS) {
                work[n_work++] = &tasks[i];
            } else if (strcmp(tasks[i].status, "Done") == 0 && n_done < MAX_TASKS) {
                done[n_done++] = &tasks[i];
            }
        }
    }

    // Находим высоту таблицы — по самой заполненной колонке
    int max_rows = n_todo;
    if (n_work > max_rows) max_rows = n_work;
    if (n_done > max_rows) max_rows = n_done;
    if (max_rows == 0) max_rows = 1; // Хотя бы одна пустая строка, если задач нет

    // Рисуем шапку таблицы с названиями колонок
    fputs("┌─ ToDo ", out);
    print_repeat(out, "─", COL_INNER_WIDTH - 5);
    fputs("┬─ Work ", out);
    print_repeat(out, "─", COL_INNER_WIDTH - 5);
    fputs("┬─ Done ", out);
    print_repeat(out, "─", COL_INNER_WIDTH - 5);
    fputs("┐\n", out);

    // Построчно выводим содержимое всех трёх колонок
    char cell_todo[128], cell_work[128], cell_done[128];
    for (int r = 0; r < max_rows; r++) {
        // Если в колонке есть задача для текущей строки — форматируем её, иначе оставляем ячейку пустой
        if (r < n_todo) format_task_cell(todo[r], cell_todo, sizeof(cell_todo));
        else cell_todo[0] = '\0';

        if (r < n_work) format_task_cell(work[r], cell_work, sizeof(cell_work));
        else cell_work[0] = '\0';

        if (r < n_done) format_task_cell(done[r], cell_done, sizeof(cell_done));
        else cell_done[0] = '\0';

        // Печатаем строку таблицы с вертикальными разделителями
        fputs("│", out);
        print_padded_cell(out, cell_todo, COL_INNER_WIDTH);
        fputs("│", out);
        print_padded_cell(out, cell_work, COL_INNER_WIDTH);
        fputs("│", out);
        print_padded_cell(out, cell_done, COL_INNER_WIDTH);
        fputs("│\n", out);
    }

    // Рисуем нижнюю границу таблицы (+2 учитывает пробелы-отступы слева и справа внутри ячейки)
    fputs("└", out);
    print_repeat(out, "─", COL_INNER_WIDTH + 2);
    fputs("┴", out);
    print_repeat(out, "─", COL_INNER_WIDTH + 2);
    fputs("┴", out);
    print_repeat(out, "─", COL_INNER_WIDTH + 2);
    fputs("┘\n", out);
}

// Главная функция модуля: выводит доску на экран и сохраняет её в текстовый файл
void render_and_export_board(const Task *tasks, int count, const char *board_filename) {
    printf("\n");
    write_board_to_stream(stdout, tasks, count); // Вывод в консоль

    if (board_filename == NULL || board_filename[0] == '\0') {
        printf("[Ошибка] Не указано имя файла для выгрузки доски.\n");
        return;
    }

    // Открываем файл на запись и дублируем в него ту же самую доску
    FILE *fp = fopen(board_filename, "w");
    if (fp == NULL) {
        printf("[Ошибка] Не удалось создать файл '%s'.\n", board_filename);
        return;
    }

    write_board_to_stream(fp, tasks, count);
    fclose(fp); // Обязательно закрываем файл
    printf("[Успех] Отчёт доски выгружен в файл '%s'.\n", board_filename);
}
