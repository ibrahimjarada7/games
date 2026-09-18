#include <stdio.h>
#include <stdlib.h>
#include "run.h"
#include "disp.h"

int run(){
    while (1){
        switch (command)
        {
            case 'r':
                {
                    int rand_int = (rand() % 6) + 1;
                    display_dice(rand_int);
                    if(roll_count == capacity){
                        capacity++;
                        int *temp = realloc(rolls, sizeof(*rolls) * capacity);
                        rolls = temp;
                    }
                    
                    rolls[roll_count] = rand_int;
                    roll_count++;
                    sum += rand_int;
                    break;
                }
                case 'a':
                {
                    double average = (double)sum / roll_count;
                    printf("Average of your last %d rolls: %.2f\n", roll_count, average);
                    roll_count = 0;
                    sum = 0;
                    average = 0;
                    break;
                }
            case 'q':
                {
                    free(rolls);
                    return 0;
                }
            default:
                {
                    printf("Invalid command. Please try again.\n");
                    break;
                }
        }
        printf("Press 'r' to roll the dice, or 'a' to average the rolls, or 'q' to quit: \n");
        scanf(" %c", &command);
    }
    return 0;
}
