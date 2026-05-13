#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>


#define MATRIX_SIZE 100

volatile sig_atomic_t curr_i = 0;
volatile sig_atomic_t curr_j = 0;
volatile sig_atomic_t curr_k = 0;

void sigint_handler(int signum) {
    if (signum == SIGINT) {
        printf("\n%d %d\n%d %d\n%d %d\n", 
               curr_i + 1, curr_k + 1, 
               curr_k + 1, curr_j + 1, 
               curr_i + 1, curr_j + 1);

        signal(SIGINT, SIG_DFL);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Использование: %s --signal | --sigaction\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "--signal") == 0) {
        if (signal(SIGINT, sigint_handler) == SIG_ERR) {
            perror("Ошибка установки signal");
            return EXIT_FAILURE;
        }
    } else if (strcmp(argv[1], "--sigaction") == 0) {
        struct sigaction sa;
        sa.sa_handler = sigint_handler;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = SA_RESTART; 

        if (sigaction(SIGINT, &sa, NULL) == -1) {
            perror("Ошибка установки sigaction");
            return EXIT_FAILURE;
        }
    } else {
        fprintf(stderr, "Неизвестный параметр. Используйте --signal или --sigaction\n");
        return EXIT_FAILURE;
    }

    static int A[MATRIX_SIZE][MATRIX_SIZE];
    static int B[MATRIX_SIZE][MATRIX_SIZE];
    static int C[MATRIX_SIZE][MATRIX_SIZE];

    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            A[i][j] = 1;
            B[i][j] = 1;
            C[i][j] = 0;
        }
    }

    printf("Начинаю умножение матриц. Нажмите Ctrl+C для перехвата сигнала...\n");

    for (curr_i = 0; curr_i < MATRIX_SIZE; curr_i++) {
        for (curr_j = 0; curr_j < MATRIX_SIZE; curr_j++) {
            for (curr_k = 0; curr_k < MATRIX_SIZE; curr_k++) {
                
                C[curr_i][curr_j] += A[curr_i][curr_k] * B[curr_k][curr_j];

                usleep(500000); 
            }
        }
    }

    printf("Умножение завершено.\n");
    return EXIT_SUCCESS;
}