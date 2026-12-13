#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "run.h"

size_t roll_count = 0;
size_t capacity = 10;
unsigned long long sum = 0;
int *rolls = NULL;

int main(void) {
    rolls = malloc(sizeof(*rolls) * capacity);
    if (rolls == NULL) {
        fprintf(stderr, "Unable to allocate roll history.\n");
        return EXIT_FAILURE;
    }
    srand((unsigned int)time(NULL));
    printf("Welcome to the Dice Game!\n");
    printf("Averaging clears the current batch of rolls.\n");
    int status = run();
    free(rolls);
    return status;
}
