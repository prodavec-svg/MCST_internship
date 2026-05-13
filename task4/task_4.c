#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>

// Массив допустимых значений для опции --elbrus
const char *valid_elbrus[] = {"1c+", "2c+", "2c3", "4c", "8c", "16c"};
const int valid_elbrus_count = 6;

int main(int argc, char *argv[]) {
    char shorts[256];
    int shorts_cnt = 0;

    char longs[256][256];
    int longs_cnt = 0;

    struct option long_options[] = {
        {"elbrus", required_argument, 0, 'e'}, 
        {0, 0, 0, 0}
    };

    opterr = 0;

    int opt;
    int option_index = 0;

    while ((opt = getopt_long(argc, argv, "tms", long_options, &option_index)) != -1) {
        switch (opt) {
            case 't':
            case 'm':
            case 's':
                shorts[shorts_cnt++] = opt;
                break;

            case 'e': {
                int is_valid = 0;
                for(size_t i = 0; optarg[i]; i++) {
                    if((unsigned char)optarg[i] == 0xd1 && (unsigned char)optarg[i+1] == 0x81) {
                        optarg[i] = 'c';
                    }
                }

                for (int i = 0; i < valid_elbrus_count; i++) {
                    if (strcmp(optarg, valid_elbrus[i]) == 0) {
                        is_valid = 1;
                        break;
                    }
                }

                if (!is_valid) {
                    printf("Incorrect option: 'elbrus=%s'\n", optarg);
                    return EXIT_FAILURE;
                }
                
                snprintf(longs[longs_cnt++], 256, "elbrus=%s", optarg);
                break;
            }

            case '?':
                if (optopt != 0) {
                    printf("Incorrect option: '%c'\n", optopt);
                } else {
                    const char *bad_opt = argv[optind - 1];
                    if (strncmp(bad_opt, "--", 2) == 0) bad_opt += 2;
                    else if (strncmp(bad_opt, "-", 1) == 0) bad_opt += 1;
                    
                    printf("Incorrect option: '%s'\n", bad_opt);
                }
                return EXIT_FAILURE;
        }
    }
    printf("Short options:");
    for (int i = 0; i < shorts_cnt; i++) {
        printf(" '%c'", shorts[i]);
    }
    printf("\n");

    printf("Long options:");
    for (int i = 0; i < longs_cnt; i++) {
        printf(" '%s'", longs[i]);
    }
    printf("\n");

    printf("Non options:");
    for (int i = optind; i < argc; i++) {
        printf(" '%s'", argv[i]);
    }
    printf("\n");

    return EXIT_SUCCESS;
}