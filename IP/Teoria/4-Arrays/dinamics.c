/*

sensor_porta: controla si la porta esta oberta
sensor_finestra: controla si la finestra esta oberta

variable controlador que indica quin sensor esta actiu (nomes 1)

funcio canviar_sensor() que canvia el sensor actiu
rep controlador i el nou sensor que s'ha d'activar
i haura de desactivar el sensor previ (s'hi hi ha algun)

fer que controlador passi a indicar el nou sensor 
i activar-lo assignant valor true

inicialment cap dels sensors esta actiu

*/

/* #include <stdio.h>
#include <stdbool.h>

void canviar_sensor(bool **controlador, bool **nou_sensor){
    
    **controlador = false;
    **nou_sensor = true;

    bool *sensor_previ = *controlador;
    *controlador = *nou_sensor;
    *nou_sensor = sensor_previ;

}
int main(void){

    bool sensor_porta = false;
    bool sensor_finestra = false;

    printf("sensor_porta: %d\n", sensor_porta);
    printf("sensor_finestra: %d\n", sensor_finestra);

    bool *nou_sensor = &sensor_porta;
    bool *controlador = &sensor_finestra;

    for (int i = 0; i < 5; i++){

        canviar_sensor(&controlador, &nou_sensor);
        printf("sensor_porta: %d\n", sensor_porta);
        printf("sensor_finestra: %d\n", sensor_finestra);

    }

    return 0; 
    
} */

/* 
#include <stdio.h>
#include <stdbool.h>

void canviar_sensor(bool **controlador, bool *sensor_nou){

    if (*controlador != NULL){ // true si tenim la direccio del sensor previ

        **controlador = false; // desactivem el sensor previ

    }

    *sensor_nou = true;
    
    *controlador = sensor_nou;

}

int main(void){

    bool sensor_porta = false;
    bool sensor_finestra = false; // no fer servir * ja que no volem passar bool *
    
    bool *controlador = NULL; // cap sensor actiu inicialment

    for (int i = 0; i < 5; i++){

        canviar_sensor(&controlador, &sensor_porta);
        printf("sensor porta: %d\n", sensor_porta);
        printf("sensor finestra: %d\n", sensor_finestra);

        canviar_sensor(&controlador, &sensor_finestra);
        printf("sensor porta: %d\n", sensor_porta);
        printf("sensor finestra: %d\n", sensor_finestra);

    }

    return 0;

}
 */

/*

arrays dinamics bidimensionals amb punters a punters
reservem espai per als punters de les files
reservem per a cada fila, espai per als punters de les columnes (elements)
notacio array m[i][j]


*/


/* #include <stdio.h>
#include <stdlib.h>

int main(void){

    int files = 3;
    int columnes = 3;
    int **m;
    m = malloc(files * sizeof(int));
    if (m == NULL) return 1;
    
    for (int i = 0; i < files; i++){

        m[i] = malloc(columnes * sizeof(int));
        
    }

    // alliberar una matriu dinamica
    // alliberar cada fila i alliberar l'array de punters

    for (int i = 0; i < files; i++){

        free(m[i]);
    }

    free(m);
    m = NULL;

} */

/*

sensors de temperatura
nombre de sensors i mesuraments de cada sensor per teclat

matriu bidimensional que reservi memoria dinamica per emmagatzemar les temperatures

funcions per a reservar la memoria, introduir temperatures, calcular mitjana de cada sensor
alliberar tota la memoria al finalitzar

*/
/* 
#include <stdio.h>
#include <stdlib.h>

// reserva una matriu de files (sensors) i columnes (mesuraments)
// retorna un punter a la matriu
// si les files <= 0 i les columnes <= 0 o no hi ha memoria, retornar NULL    
float **reservar_matriu(int files, int columnes);

float **reservar_matriu(int files, int columnes){

    if (files <= 0 || columnes <= 0) return NULL;

    float **matriu; // array de punters, on cada punter apunta a un array de floats
    matriu = malloc(files * sizeof(float *)); // reservem espai pels punters (files)
    
    if (matriu == NULL) return NULL;
    
    for (int i = 0; i < files; i++){

        matriu[i] = malloc(columnes * sizeof(float)); // array de floats (columnes)

    }

    return matriu; // la funcio retorna float **, posar *matriu retornaria la primera fila

}

// llegeix per teclat (scanf) les temperatures a la matriu m
// retorna nombre de temperatures llegides(files*columnes si tot ha anat be)
// si m es NULL retornar 0, si retorna menys de files*columnes llavors l'entrada no era valida
int llegir_temperatures(float **m, int files, int columnes);

int llegir_temperatures(float **m, int files, int columnes){

    if (m == NULL) return 0;

    int lectures = 0;

    for (int i = 0; i < files; i++){

        for (int j = 0; j < columnes; j++){

            if(scanf("%f", &m[i][j]) == 1){ // si s'aconsegueix llegir un float

                lectures++;
            }

        }

    }

    return lectures;

}

// calcula la mitjana d'un sensor (una fila de m) i la guarda a *mitjana
// retornar 0 si OK
// retornar -1 si m o mitjana son NULL, sensor < 0 o columnes <= 0
int calcular_mitjana(float **m, int sensor, int columnes, float *mitjana);

int calcular_mitjana(float **m, int sensor, int columnes, float *mitjana){

    if (sensor < 0 || columnes <= 0) return -1;
    if (m == NULL || mitjana == NULL) return -1;

    *mitjana = 0.0; // inicialitzar, netejar les dades escombraries
    
    float suma = 0;

    for (int i = 0; i < columnes; i++){

        suma += m[sensor][i];
    
    }

    *mitjana = suma / (float)columnes;

    return 0;

}

// mostra per pantalla la mitjana de cada sensor (fer servir calcular_mitjana)
// retornar res
// si m es NULL no mostrar res; si falla el calcul d'un sensor, se'l salta
void mostrar_mitjanes(float **m, int files, int columnes);

void mostrar_mitjanes(float **m, int files, int columnes){

    if (m != NULL){

        for (int i = 0; i < files; i++){

            float mitjana = 0; 
            
            int resultat = calcular_mitjana(m, i, columnes, &mitjana);

            if (resultat == 0){

                printf("La mitjana del sensor %d es de %.3f graus", i+1, mitjana);
            
            }  

        }

    }   

}

// allibera cada fila de m, despres el vector (array) de punters
// retornar res
// si m es NULL no fa res (no te errors)
void lliberar_matriu(float **m, int files);

void lliberar_matriu(float **m, int files){

    if (m != NULL){

        for(int i = 0; i < files; i++){

            free(m[i]); // alliberem cada fila (punter)
        
        }

        free(m); // alliberem l'array de punters
        m = NULL; // netejem la direccio previa

    }

}

int main(void){

}


 */

/*

fuites de memoria o memory leaks: quan reservem memoria dinamica i no l'alliberem, on es perd
o sobreescriu el punter amb la direccio del bloc dinamic reservat

int *p = malloc(5 * sizeof(int));

// utilitzem p

p = NULL; // perdem l'adreça abans d'alliberar-la

sempre recordar alliberar amb free(p); abans de netejar l'adreça


podem detectar fuites de memoria amb valgrind, una eina externa que analitza l'execucio d'un
programa, informant blocs de memoria reservats que no s'han alliberat i d'altres errors.

gcc -Wall -Wextra -g -O0 programa.c -o programa valgrind --leak-check=full ./programa

(-g) compila amb informacio de depuracio perque l'informe indiqui les linies del codi
(-O0) optimizacio zero del codi font


*/