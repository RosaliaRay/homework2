#include <stdio.h>

#define MAX_RESULTS 100
#define INPUT_FILE "results.txt" //имя входного файла.
#define OUTPUT_FILE "report.txt" //имя файла для сохранения.

typedef struct {
    int id;
    int score;
} Result;

int load(const char *filename, Result data[], int *size) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Load error: cannot open file\n");
        return 0;
    }

    *size = 0;

    while (1) {
        int id, score;
        int r1 = fscanf(f, "%d", &id);

        if (r1 == EOF) {
            break;
        }
        if (r1 != 1) {
            printf("Load error: expected id, fscanf returned %d\n", r1);
            fclose(f);
            return 0;
        }

        int r2 = fscanf(f, "%d", &score);
        if (r2 != 1) {
            printf("Load error: expected score for id=%d, fscanf returned %d\n", id, r2);
            fclose(f);
            return 0;
        }

        if (id < 1 || id > 9999) {
            printf("Load error: id out of range: %d\n", id);
            fclose(f);
            return 0;
        } //Проверяем диапазоны: id от 1 до 9999, score от 0 до 100.
        if (score < 0 || score > 100) {
            printf("Load error: score out of range: %d\n", score);
            fclose(f);
            return 0;
        }

        if (*size >= MAX_RESULTS) {
            printf("Load error: more than %d records\n", MAX_RESULTS);
            fclose(f);
            return 0;
        }

        int duplicate = 0;
        for (int i = 0; i < *size; i++) {
            if (data[i].id == id) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate) {
            printf("Load error: duplicate id %d\n", id);
            fclose(f);
            return 0;
        }

        data[*size].id = id;
        data[*size].score = score;
        (*size)++;
    }

    fclose(f);
    return 1;
}

void show(const Result data[], int size) {
    if (size == 0) {
        printf("No data\n");
        return;
    }

    for (int i = 0; i < size; i++) {
        printf("%d %d\n", data[i].id, data[i].score);
    }
}

void statistics(const Result data[], int size) {
    if (size == 0) {
        printf("No data\n");
        return;
    }

    int sum = 0; //сумма баллов.
    int passed = 0; //сколько баллов >= 60
    int minIndex = 0;
    int maxIndex = 0; //индексы минимальной и максимальной записей.

    for (int i = 0; i < size; i++) {
        sum += data[i].score;

        if (data[i].score >= 60) {
            passed++;
        }

        if (i > 0) {
            if (data[i].score < data[minIndex].score) {
                minIndex = i;
            }
            if (data[i].score > data[maxIndex].score) {
                maxIndex = i;
            }
        }
    }

    printf("Count: %d\n", size);
    printf("Average: %.2f\n", (double)sum / size);
    printf("Passed: %d\n", passed);
    printf("Min: %d %d\n", data[minIndex].id, data[minIndex].score);
    printf("Max: %d %d\n", data[maxIndex].id, data[maxIndex].score);
}

void find(const Result data[], int size, int id) { //Ищет запись по id.
    for (int i = 0; i < size; i++) {
        if (data[i].id == id) {
            printf("%d %d\n", data[i].id, data[i].score);
            return;
        }
    }
    printf("Not found\n");
}

void individual(const Result data[], int size) { //индивидуальный вариант.
    if (size == 0) {
        printf("No data\n");
        return;
    }

    int found = 0;

    for (int i = 0; i < size; i++) {
        int distance = data[i].score - 60;
        if (distance < 0) {
            distance = -distance;
        }

        if (distance <= 5) {
            printf("%d %d\n", data[i].id, data[i].score);
            found = 1;
        }
    }

    if (!found) {
        printf("No matches\n");
    }
}

int save(const char *filename, const Result data[], int size) { //Сохраняет все записи в файл.
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Save error\n");
        return 0;
    }

    int ok = 1;

    for (int i = 0; i < size; i++) {
        if (fprintf(f, "%d %d\n", data[i].id, data[i].score) < 0) {
            ok = 0;
            break;
        }
    }

    if (fclose(f) != 0) {
        ok = 0;
    }

    if (!ok) {
        printf("Save error\n");
        return 0;
    }

    printf("Saved\n");
    return 1;
}

int main(void) {
    Result data[MAX_RESULTS];
    int size = 0;

    if (!load(INPUT_FILE, data, &size)) {
        return 1;
    }

    int command;

    while (1) { //меню
        printf("\n1 - show\n");
        printf("2 - statistics\n");
        printf("3 - find\n");
        printf("4 - variant 11\n");
        printf("5 - save\n");
        printf("0 - exit\n");
        printf("Command: ");

        if (scanf("%d", &command) != 1) {
            printf("Input error\n");
            return 1;
        } 

        switch (command) {
            case 0:
                return 0;

            case 1:
                show(data, size);
                break; //Показать все записи.

            case 2:
                statistics(data, size);
                break; //Статистика.

            case 3: {
                int id;
                printf("id: ");
                if (scanf("%d", &id) != 1) {
                    printf("Input error\n");
                    return 1;
                }
                find(data, size, id);
                break;
            } //Поиск.

            case 4:
                individual(data, size);
                break; //Вариант 11.

            case 5:
                save(OUTPUT_FILE, data, size);
                break; //Сохранение в report.txt.

            default:
                printf("Unknown command\n");
                break; //Неизвестная числовая команда — Unknown command, меню повторяется.
        }
    }

    return 0;
}