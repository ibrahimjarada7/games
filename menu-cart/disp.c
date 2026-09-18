#include <stdio.h>
#include "disp.h"


int display_menu(Item *source, int length){
    printf("\n");
    for (int i = 0; i < length; i++){
        printf("  %s |  $%.2f | %d cal | Order Symbol: '%c'\n", source[i].name, 
            source[i].price, source[i].calories, source[i].symbol);
        for (int d = 0; d < 72; d++){
            printf("-");
        }
        printf("\n");
    }
    return 0;
}

int display_cart(Item *cart, int cart_count){
    printf("\n");
    printf("Current cart:\n\n");
    
    if (cart_count == 0){
        printf("There are currently no items in the cart\n");
        return 0;
    }

    for (int i = 0; i < cart_count; i++){
        printf("%s |  Quantity = %d | Subtotal = $%.2f\n", cart[i].name, cart[i].quantity, cart[i].price * cart[i].quantity);

    }
    printf("\n");
    return 0;
}