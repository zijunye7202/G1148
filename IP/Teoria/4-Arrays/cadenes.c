// una cadena de caracters es un array de tipus char
// acabades amb un fi de cadena '\0'

/* #include <stdio.h>

int main(){

    char cadena[20]; // 20 caracters maxim incloent \0

    printf("Introdueix el teu nom: ");
    // podem limitar la lectura a uns caracters determinats
    scanf("%2s", cadena); // cadena es una direccio, llavors no cal &

    printf("El teu nom es %s\n", cadena);

    return 0;

} */

// funcio fgets(cadena, mida, stdin)
// permet llegir per teclat una cadena i controlar el nombre maxim de caracters
// stdin es l'entrada estandard, per teclat

/* #include <stdio.h>
#include <string.h>

int main(void){

    char cadena[20];

    printf("Introdueix el teu nom complet: "); 

    fgets(cadena, sizeof(cadena), stdin);
    // cada char val 1 byte llavors sizeof(cadena) = 20 (bytes)
    // fgets llegeix un salt de linia degut al enter
    // llavors cadena acaba amb \0 i \n

    //fem servir strcspn(s, reject) que busca la posicio del primer reject dins s
    
    cadena[strcspn(cadena, "\n")] = '\0';
    // aqui substituim el salt de linia trobat per el fi de cadena
    // aixi evitem doble salt de linia en cas de fer servir \n al printf

    printf("El teu nom complet es: %s", cadena);
    printf("El teu nom complet es: %s\n", cadena);

} */

// funcions cadenes: fer servir <string.h>

// char strcpy(char *desti, const char *origen); 
// *strcpy copia la cadena sencera *origen en *desti i retorna *desti

// char strncpy(char *desti, char *origen, int n);
// *strncpy copia com a maxim n caracters de la cadena *origen en *desti i retorna *desti
// cal tenir en compte el tamany de la cadena *origen
// si *origen te mes de n caracters llavors *desti no tindra \0 (cadena no valida)
// si *origen te menys de n caracters llavors *desti s'omplira de \0 al final

/* #include <stdio.h>
#include <string.h>
#define TAMANY 30

int main(){

    char origen[TAMANY] = "Hola mon";

    char desti1[TAMANY];
    char desti2[TAMANY];

    strcpy(desti1, origen);
    printf("Amb strcpy: %s\n", desti1);

    strncpy(desti2, origen, 4);

    desti2[4] = '\0';

    printf("Amb strncpy de 4 caracters: %s\n", desti2);

    return 0;

} */

// char *strcat(char *desti, const char *origen);
// strcat afegeix la cadena *origen al final de *desti i retorna *desti

// int strlen(char *cadena);
// strlen retorna la longitud de *cadena sense comptar \0

/* #include <stdio.h>
#include <string.h>

int main(){

    char cadena1[50] = "Hola";
    char cadena2[] = "mundo";

    int longitud = strlen(cadena1); // longitud sense \0
    printf("Longitud de la cadena1: %d\n", longitud);

    strcat(cadena1, cadena2);
    printf("Cadena concatenada: %s\n", cadena1);

    longitud = strlen(cadena1);
    printf("Nova longitud de la cadena1: %d\n", longitud);

    return 0;

} */

// atoi(), atol(), atof(): llibreries <stdlib.h>
// converteixen cadenes en valors numerics int, long, double respectivament

// tolower(), toupper(): llibreries <ctype.h>
// converteixen un caracter en minuscules i majuscules respectivament
// no podem convertir una cadena sencera en majuscules o minuscules (sense extensions)

/* #include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main(void){

    char num1[] = "25";
    char num2[] = "100000";
    char num3[] = "3.1416";

    printf("num1 amb atoi(): %d\n", atoi(num1));
    printf("num2 amb atol(): %ld\n", atol(num2));
    printf("num3 amb atof(): %.4f\n", atof(num3));

    char lletra1 = 'A';
    lletra1 = tolower(lletra1);
    printf("lletra1 amb tolower(): %c\n", lletra1);

    char lletra2 = 'b';
    lletra2 = toupper(lletra2);
    printf("lletra1 amb toupper(): %c\n", lletra2);

    return 0;
} */

















