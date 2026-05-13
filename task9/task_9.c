#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int capacity = 10;
    int size = 0;
    long long *arr = malloc(capacity * sizeof(long long));
    if (!arr) {
        perror("Ошибка выделения памяти");
        return EXIT_FAILURE;
    }

    char *line = NULL;
    size_t len = 0;
    if (getline(&line, &len, stdin) == -1) {
        free(arr);
        free(line);
        return EXIT_SUCCESS;
    }

    char *ptr = line;
    char *endptr;
    while (1) {
        long long num = strtoll(ptr, &endptr, 10);
        
        if (ptr == endptr) break;

        if (size >= capacity) {
            capacity *= 2;
            long long *new_arr = realloc(arr, capacity * sizeof(long long));
            if (!new_arr) {
                perror("Ошибка realloc");
                free(arr);
                free(line);
                return EXIT_FAILURE;
            }
            arr = new_arr;
        }
        arr[size++] = num;
        ptr = endptr;
    }
    free(line);

    if (size == 0) {
        free(arr);
        return EXIT_SUCCESS;
    }

    int best_start = 0;
    int best_len = 1;
    long long best_sum = arr[0];

    int curr_start = 0;
    int curr_len = 1;
    long long curr_sum = arr[0];

    for (int i = 1; i < size; i++) {
        if (arr[i] > arr[i - 1]) {
            curr_len++;
            curr_sum += arr[i];
        } else {
            if (curr_len > best_len || (curr_len == best_len && curr_sum > best_sum)) {
                best_len = curr_len;
                best_sum = curr_sum;
                best_start = curr_start;
            }
            curr_start = i;
            curr_len = 1;
            curr_sum = arr[i];
        }
    }

    if (curr_len > best_len || (curr_len == best_len && curr_sum > best_sum)) {
        best_len = curr_len;
        best_sum = curr_sum;
        best_start = curr_start;
    }

    for (int i = 0; i < best_len; i++) {
        printf("%lld ", arr[best_start + i]);
    }
    printf("\n");

    free(arr);
    return EXIT_SUCCESS;
}