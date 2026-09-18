/* This is a header file for display.c*/

#ifndef DISP_H
#define DISP_H

/* central definition of an item so all modules agree */
typedef struct Item {
    char *name;
    double price;
    int calories;
    char symbol;
    int quantity;
} Item;

/* display routines take their data to avoid hidden globals */
int display_menu(Item *menu, int length);
int display_cart(Item *cart, int cart_count);

#endif /* DISP_H */
