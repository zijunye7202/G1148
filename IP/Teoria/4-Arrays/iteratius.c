/* // esquema iteratiu amb arrays

#include <stdio.h>
#define TAMANY 10

int main(void){

    char pos[TAMANY][TAMANY] = {"primer", "segon", "tercer", "quart", "cinquè", 
                        "sisè", "setè", "vuitè", "novè", "desè"};

    int n[TAMANY] = {0};

    for (int idx = 0; idx < TAMANY; idx++){

        printf("Introdueix el %s valor enter: ", pos[idx]);
        scanf("%d", &n[idx]);

    }

    for (int idx = 0; idx < TAMANY; idx++){

        printf("El %s valor és: %d\n", pos[idx], n[idx]);

    }

    return 0;
}

 */


// indicar si un nombre per teclat es troba en un array

/* #include <stdio.h>
#include <stdbool.h>

#define TAMANY 8

int main(void){

    int n[TAMANY] = {3, 4, 8, 9, 5, 2, 1, 0};

    bool trobat = false;
    int idx = 0;
    int num;

    printf("Introdueix un valor enter: ");
    scanf("%d", &num);

    while(idx < TAMANY && !trobat){

        if (n[idx] == num){

            
            trobat = true;
        }
            
        else{

            idx++;
        }

    }

    if (trobat) printf("El nombre %d es troba dins l'array a la posicio %d\n", n[idx], idx+1);
    else printf("Numero no trobat.\n");

    return 0;

} */

/* // exercici 1: funcio que llegeix nombres decimals y emmagatzemar en array

#include <stdio.h>
#define TAMANY 10


int main(void){


    const char pos[TAMANY][TAMANY] = {"primer", "segon", "tercer", "quart", "cinquè", 
    "sisè", "setè", "vuitè", "novè", "desè"};

    int n[TAMANY] = {0};
    
    for(int i = 0; i < TAMANY; i++){

        printf("Introdueix el %s nombre: ", pos[i]);
        scanf("%d", &n[i]);

    }

    for (int i = 0; i < TAMANY; i++){

        printf("%d ", n[i]);

    }

    return 0;


} */


/* // exercici 2: loteria de 6 digits, mostrar els nombres encertats

#include <stdio.h>
#include <stdbool.h>

#define TAMANY 6

int main(void){

    int lot[TAMANY] = {6, 9, 1, 3, 2, 5};
    int num[TAMANY] = {0};
    int encerts = 0;

    const char pos[TAMANY][10] = {"primer", "segon", "tercer", "quart", "cinquè", "sisè"};

    for (int i = 0; i < TAMANY; i++){

        printf("Introdueix un %s valor enter: ", pos[i]);

        scanf("%d", &num[i]);

    }

    for (int j = 0; j < TAMANY; j ++){

        if (num[j] == lot[j]){

            encerts++;
        
        }

    }

    printf("Has encertat %d digits dels %d totals.", encerts, TAMANY);

    return 0;

} */


