#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "disp.h"  /* pulls in Item definition and prototypes */

/* the struct Item is defined in disp.h; no need to redeclare */


int capacity = 1;
char user_sym;
int cart_count;
double total = 0.0;




int main(void){
    
    Item menu[4] = {{.name = "Turkey & Cheese Sandwich", .symbol = 't', .price = 10.99, .calories = 430}
    , {.name = "Cheese Pizza Slice", .symbol = 'c', .price = 4.95, .calories = 285}, {.name = "Apple", .symbol = 'a', .price = 1.49, .calories = 95}, {.name = "Water Bottle", .symbol = 'w', .price = 1.00}};
    
    int menu_length = sizeof(menu) / sizeof(menu[0]);
    
    printf("\n");
    printf("Welcome to the online cafe!\n");
    

    display_menu(menu, menu_length);

    printf("\n");

    Item *cart = malloc(sizeof(Item) * capacity);
    if (cart == NULL) {
        fprintf(stderr, "Unable to allocate cart storage.\n");
        return EXIT_FAILURE;
    }

    while(1){
        
        printf("Add any items you want into the cart using their symbols on the menu.\nTo check on your cart, type 'o'. To have another look at the menu, type 'm'.\nTo exit out of the cart and checkout, type 'q':\n");
        if (scanf(" %c", &user_sym) != 1) {
            free(cart);
            return EXIT_SUCCESS;
        }
        
        switch (user_sym){
            case 't':
            {
                int i;
                for (i = 0; i < cart_count; i++) {
                    if (cart[i].symbol == 't') {
                        cart[i].quantity++;  
                        break;               
                    }
                }

                if (i == cart_count) {
                    if (cart_count >= capacity) {
                        capacity++;
                        Item *temp = realloc(cart, sizeof(*cart) * capacity);
                        if (!temp) {
                            fprintf(stderr, "Unable to expand cart storage.\n");
                            free(cart);
                            return EXIT_FAILURE;
                        }
                        cart = temp;
                    }

                    cart[cart_count] = menu[0];
                    cart[cart_count].quantity++;
                    cart_count++;
                }

                printf("\n%s added to the cart.\n\n", menu[0].name);

                break;
            }
            case 'c':
            {
                int i;
                for (i = 0; i < cart_count; i++) {
                    if (cart[i].symbol == 'c') {
                        cart[i].quantity++;  
                        break;               
                    }
                }

                if (i == cart_count) {
                    if (cart_count >= capacity) {
                        capacity++;
                        Item *temp = realloc(cart, sizeof(*cart) * capacity);
                        if (!temp) {
                            fprintf(stderr, "Unable to expand cart storage.\n");
                            free(cart);
                            return EXIT_FAILURE;
                        }
                        cart = temp;
                    }

                    cart[cart_count] = menu[1];
                    cart[cart_count].quantity++;
                    cart_count++;
                }

                printf("\n%s added to the cart.\n\n", menu[1].name);

                break;
            }
            case 'a':
            {
                int i;
                for (i = 0; i < cart_count; i++) {
                    if (cart[i].symbol == 'a') {
                        cart[i].quantity++;  
                        break;               
                    }
                }

               
                if (i == cart_count) {
                    
                    if (cart_count >= capacity) {
                        capacity++;
                        Item *temp = realloc(cart, sizeof(*cart) * capacity);
                        if (!temp) {
                            fprintf(stderr, "Unable to expand cart storage.\n");
                            free(cart);
                            return EXIT_FAILURE;
                        }
                        cart = temp;
                    }

                   
                    cart[cart_count] = menu[2];
                    cart[cart_count].quantity++;
                    cart_count++;
                }

                
                printf("\n%s added to the cart.\n\n", menu[2].name);

                break;
            }
            case 'w':
            {
                int i;
                for (i = 0; i < cart_count; i++) {
                    if (cart[i].symbol == 'w') {
                        cart[i].quantity++;  
                        break;               
                    }
                }

                if (i == cart_count) {
                    if (cart_count >= capacity) {
                        capacity++;
                        Item *temp = realloc(cart, sizeof(*cart) * capacity);
                        if (!temp) {
                            fprintf(stderr, "Unable to expand cart storage.\n");
                            free(cart);
                            return EXIT_FAILURE;
                        }
                        cart = temp;
                    }

                    cart[cart_count] = menu[3];
                    cart[cart_count].quantity++;
                    cart_count++;
                }

                printf("\n%s added to the cart.\n\n", menu[3].name);

                break;
            }
            case 'o':
            {
                display_cart(cart, cart_count);
                break;
            }
            case 'm':
            {
                display_menu(menu, menu_length);
                break;
            }
            case 'q':
            {
                total = 0.0;
                for (int i = 0; i < cart_count; i++){
                    total += cart[i].price * cart[i].quantity;
                }
                printf("\n\n");
                printf("Your total is $%.2f\n\n\n", total);
                free(cart);
                return 0;
            }
            default:
            {
                printf("Invalid symbol. Try again.\n");
            }
        }

    
    }
    


    return 0;
}