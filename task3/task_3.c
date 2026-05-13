#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <strings.h>

//просто побайтовое сравнение
int cmp_plain(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

//обратное
int cmp_rplain(const void *a, const void *b) {
    return strcmp(*(const char **)b, *(const char **)a);
}

//лексикографическое
int cmp_lex(const void *a, const void *b) {
    return strcasecmp(*(const char **)a, *(const char **)b);
}

//обратное
int cmp_rlex(const void *a, const void *b) {
    return strcasecmp(*(const char **)b, *(const char **)a);
}

int has_visible_chars(const char *str) {
    while (*str) {
        if (!isspace((unsigned char)*str)) {
            return 1;
        }
        str++;
    }
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr,"использование: %s <in_file> <out_file> <sort_mode>\n", argv[0]);
        return 1;
    }

    const char *in_filename=argv[1];
    const char *out_filename=argv[2];
    const char *sort_mode=argv[3];

    int (*cmp_func)(const void *, const void *) = NULL;

    if (strcmp(sort_mode,"plain")==0) {
        cmp_func= cmp_plain;
    } else if (strcmp(sort_mode,"lex")==0) {
        cmp_func = cmp_lex;
    } else if (strcmp(sort_mode,"rplain")==0) {
        cmp_func = cmp_rplain;
    } else if (strcmp(sort_mode,"rlex")==0) {
        cmp_func = cmp_rlex;
    } else {
        perror("Неизвестный метод сортировки. Используйте: plain, lex, rplain, rlex\n");
        return 1;
    }

    FILE *fin = fopen(in_filename, "r");
    if (!fin) {
        perror("Ошибка открытия входного файла");
        return 1;
    }

    size_t capacity = 10;
    size_t count = 0;
    char **lines = malloc(capacity * sizeof(char *));
    if (!lines) {
        perror("Malloc\n");
        fclose(fin);
        return EXIT_FAILURE;
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t read_bytes;

    while ((read_bytes = getline(&line, &len, fin)) != -1) {
        if (has_visible_chars(line)) {
            if (count >= capacity) {
                capacity *= 2;
                char **new_lines = realloc(lines, capacity * sizeof(char *));
                if (!new_lines) {
                    perror("Ошибка перераспределения памяти\n");
                    free(line);
                    fclose(fin);
                    return 1;
                }
                lines = new_lines;
            }
            lines[count++] = strdup(line);
        }
    }
    
    free(line);
    fclose(fin);

    qsort(lines, count, sizeof(char *), cmp_func);

    FILE *fout = fopen(out_filename, "w");
    if (!fout) {
        perror("Ошибка открытия выходного файла\n");
        for (size_t i = 0; i < count; i++) free(lines[i]);
        free(lines);
        return 1;
    }

    for (size_t i = 0; i < count; i++) {
        fputs(lines[i], fout);
        free(lines[i]);
    }

    fclose(fout);
    free(lines);

    return 0;
}