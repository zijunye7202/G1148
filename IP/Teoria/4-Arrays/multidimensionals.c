// arrays multidimensionals son arrays amb mes d'una dimensio
// per exemple, els bidimensionals tenen dues dimensions: files i columnes
// serveixen per representar dades com les matrius

// els elements tenen 2 indexs: a[i][j]
// el primer index accedeix a la fila, el segon la columna (l'element de la fila)
// al llenguatge C es mostren totes les files en una mateixa fila

// matriu[2][3] = {{1, 2, 3}, {4, 5, 6}};
// cada fila de l'array bidimensional es un array unidimensional
// recordem que matriu fa referencia a la direccio de l'inici de memoria
// en aquest cas, matriu[0] i matriu fan referencia a l'inici de la zona de dades
// pero matriu es de tipus int(*)[3] o punter a un array de 3 enters (4 bytes/int)
// es a dir, si sumem matriu + 1, aquest avança 12 bytes de posicio, fins al segon array
// matriu[0] es un int * o un punter a un enter, apuntant en aquest cas al primer element
// de primer array, matriu[0] + 1 apuntaria al segon element del mateix array
// matriu[0][0] tambe apunta a l'inici de memoria, pero es de tipus int, a l'exemple val 1

/* exercici 1: funcio que donades les altures dels alumnes de diverses classes, 
calcular la mitjana de cada classe */
/* 
#include <stdio.h>
#define CLASSE 3
#define ALUMNES 3

void mitjanes(float altures[][ALUMNES], float mitj_classe[]){ 
    // punter a un array de floats i punter a floats

    for (int i = 0; i < CLASSE; i++){
        
        int alt_classe = 0; // sumem les altures de cada classe aqui

        for (int j = 0; j < ALUMNES; j++){

            alt_classe += altures[i][j];
            
        }

        mitj_classe[i] = (float) alt_classe/ALUMNES;

    }

}

int main(void){

    //array bidimensional amb classes i altures per classe
    float altures[CLASSE][ALUMNES] = {{0}};
    
    for (int i = 0; i < CLASSE; i++){

        for (int j = 0; j < ALUMNES; j++){

            printf("Introdueix l'altura de l'alumne %d de la classe %d: ", j+1, i+1);
            scanf("%f", &altures[i][j]);

        }
    }

    float mitj_classes [CLASSE] = {0};

    // cridem un funcio que calcula mitjanes de cada classe
    // farem copia per referencia per modificar un array de mitjanes 

    mitjanes(altures, mitj_classes);

    for (int i = 0; i < CLASSE; i++){

        printf("La mitjana de la classe %d es: %.3f\n", i+1, mitj_classes[i]);
    
    }

    return 0;
}
 */

// array de cadenes: array bidimensional de tipus char, on cada fila te una cadena de caracters
// array bidimensional [nombre de cadenes][longitud maxima]

// char noms[3][6] = {{"Juan"}, {"Maria"}, {"Jose"}};

// arrays tridimensionals: arrays de tres dimensions
// per definir [matrius][files][columnes]
// per recorrer l'array es requereixen 3 iteracions aniuats 
// (N dimensions = N iteracions aniuats)

/* #include <stdio.h>
#include <assert.h>
#include <stdbool.h>

#define CONTINENTS 4
#define ESPECIES 3

void comp_potes(int potes[][ESPECIES]){ // punter a array d'enters

    for(int i = 0; i < CONTINENTS; i++){

        for (int j = 0; j < ESPECIES; j++){

            assert(((potes[i][j] >= 0) && (potes[i][j] <= 6)) == true); 
        }

    }

    printf("Les potes de totes les formigues estan entre 0 i 6.\n");

}


int main(void){

    typedef enum {AMERICA, AFRICA, ASIA, EUROPA} Continent;
    typedef enum {VERMELLA, MARRO, NEGRA} Especie;

    char continents[CONTINENTS][10] = {"America", "Africa", "Asia", "Europa"};
    char especies[ESPECIES][10] = {"Vermella", "Marro", "Negra"};

    int potes[CONTINENTS][ESPECIES] = { // podem assignar cada fila i columna amb els enums
        [AMERICA] = {[VERMELLA] = 6, [MARRO] = 6, [NEGRA] = 6}, 
        [AFRICA] = {[VERMELLA] = 6, [MARRO] = 5, [NEGRA] = 6}, 
        [ASIA] = {[VERMELLA] = 6, [MARRO] = 6, [NEGRA] = 4}, 
        [EUROPA] = {[VERMELLA] = 6, [MARRO] = 6, [NEGRA] = 5}
    };

    comp_potes(potes);

    for (int i = 0; i < CONTINENTS; i++){

        for (int j = 0; j < ESPECIES; j++){

            printf("A %s, la formiga %s te %d potes.\n", continents[i], especies[j], potes[i][j]);
        }
    }

    return 0;
} */








