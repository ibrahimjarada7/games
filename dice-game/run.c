#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "run.h"
#include "disp.h"

int run(void) {
    char command;
    while (1) {
        printf("Press 'r' to roll, 'a' to average and reset, or 'q' to quit:\n");
        if (scanf(" %c", &command) != 1) return EXIT_SUCCESS;
        switch (command) {
            case 'r': {
                if (roll_count == capacity) {
                    if (capacity > SIZE_MAX / (2 * sizeof(*rolls))) {
                        fprintf(stderr, "Roll history is too large.\n");
                        return EXIT_FAILURE;
                    }
                    size_t next_capacity = capacity * 2;
                    int *expanded = realloc(rolls, sizeof(*rolls) * next_capacity);
                    if (expanded == NULL) {
                        fprintf(stderr, "Unable to expand roll history.\n");
                        return EXIT_FAILURE;
                    }
                    rolls = expanded;
                    capacity = next_capacity;
                }
                int value = (rand() % 6) + 1;
                rolls[roll_count++] = value;
                sum += (unsigned int)value;
                display_dice(value);
                break;
            }
            case 'a':
                if (roll_count == 0) {
                    printf("No rolls yet. Roll the die first.\n");
                } else {
                    printf("Average of your last %zu rolls: %.2f\n",
                           roll_count, (double)sum / roll_count);
                    roll_count = 0;
                    sum = 0;
                }
                break;
            case 'q': return EXIT_SUCCESS;
            default: printf("Invalid command. Please try again.\n"); break;
        }
    }
}
