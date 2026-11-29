/* 
memoria dinamica: permet reservar memoria redimensionada en la zona anomenada heat
requereixen funcions per assignar, gestionar i lliberar memoria de forma manual.

*/

// malloc(): funcio que reserva un bloc de memoria dinamica
// que es fa per nombre de bytes i no elements
// retorna una direccio de l'inici del bloc de memoria reservada
// per tant l'assignacio es un punter a un tipus de dada especificada

#include <stdlib.h>

int main(void){

    // podem reservar memoria amb elements segons el sizeof del tipus de dada    
    int *p = malloc(5 * sizeof(int)); // bloc dinamic de 4 enters = 5 * 4 bytes = 20 bytes

    // el punter guarda una direccio i no pas el bloc de memoria
    // si reassignem el punter a un altre objecte perdem la direccio
    // llavors la reserva de memoria es permanent (fins que termini la funcio o el programa)

    // calloc(): funcio similar a malloc pero amb 2 parametres, nombre d'elements nmemb 
    // i mida d'elements size
    // com que malloc() nomes reserva memoria pero no inicialitza (el bloc conte dades escombraria)
    // llavors fem servir calloc per inicialitzar el bloc dinamic amb 0.

    int *q = calloc(5, sizeof(int));

    // malloc pot retornar la direccio del primer byte del bloc o NULL
    // NULL implica que no s'ha pogut reservar memoria
    // llavors es important comprovar que el punter no sigui NULL abans d'accedir els blocs
    // no fer p[0] per accedir al primer element del bloc, ja que petara el programa

    if (p == NULL){

        return 1;
    }

    /* 
    
    aqui si que podem accedir als blocs dinamics p[0] ... p[n-1] 
    l'acces als elements es fa amb notacio d'arrays,
    i el nombre d'elements es conserva en una variable separat, degut a que malloc
    no sap el nombre d'elements que vols emmatgatzemar (nomes reconeix bytes)
    
    */

    int n = 5;
    
    for (int i = 0; i < n; i++){

        p[i] = i * 10; // iterem segons el nombre d'elements n, modificant cada bloc d'enter

    }

    /* 
    free(): funcio que allibera la memoria dinamica utilitzada, on alliberar vol dir desvincular 
    la reserva del bloc de memoria perque el sistema el pogui fer servir (no netegem les dades)
    com que el bloc es alliberat, es necessari netejar la direccio del punter que apunta al bloc
    previ, al contrari provocaria comportaments indeterminats si es fa reassignacions
    */ 

    free(p); // free(* ptr) admet com a parametre el punter del bloc dinamic alliberat
    p = NULL; // bona practica per netejar la direccio del punter antic

    /* 
    realloc(): redimensiona el bloc de memoria reservada previament
    rep el punter al bloc actual i una nova mida de bytes
    retorna una direccio del nou bloc reservat, que pot no coincidir amb l'antic
    (el sistema pot cercar espais de memoria en altres llocs)

    en ampliar, les dades previes es mantenen i la nova zona no es inicialitzat (conte escombraries)
    en disminuir, les dades fora del bloc reservat es perden
    
    */

    int *aux = realloc(p, (n+2) * sizeof(int));

    /* 
    fem servir punters auxiliars, ja que com a malloc, el punters poden retornar NULL,
    cosa que implica que la direccio del punter antic es perd i la direccio actual es nula
    per evitar aixo, sempre comprovar amb un punter auxiliar que no sigui buida per despres
    reassignar el punter previ a la nova direccio
    
    */

    int nova_mida = n + 2;

    if (aux != NULL){

        p = aux;
        n = nova_mida; // reassignem la nova mida del bloc reservat
    
    }

    else {

        // p segueix apuntant la direccio previa
    }

    /*
    
    ampliar un array: fem un realloc amb una nova mida major

    if (aux != NULL){
    
        p = aux;
        n = nova_mida; 

        p[n] = 4;
        p[n+1] = 14;
    
    }

    com que hem ampliat el bloc (8 bytes) llavors el bloc admet 2 elements, accedides amb
    index [n] i [n+1] ja que l'interval d'indexs es [0 - n+2)

    reduir un array: fem un realloc amb una mida menor

    for (int i = k, i < n - 1; i++){

        p[i] = p[i+1] // substituim l'element k pel següent i movem els elements posteriors        

    }

    nova_mida = n - 1;

    // un cop hem eliminat i desplaçat els elements actualitzem el punter i la nova mida

    if (aux != NULL){
    
        p = aux;
        n = nova_mida;  
    
    }
    
    */

    /* 
    
    punters a punters

    int a = 18;
    int *p = &a; // punter a int
    int **q = &p; // punter a punter a int

    **q = 100; // contingut de l'objecte apuntat (punter a enter)
    printf("%d", a); // 100

    
    
    
    */

}







