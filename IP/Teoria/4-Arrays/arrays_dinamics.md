
# 🧠 Memòria Dinàmica en C (Tema 5)

> [!abstract] Resum
> La memòria dinàmica permet reservar espai en temps d'execució. A diferència de la memòria estàtica (Stack), la mida es decideix mentre el programa s'executa i es gestiona manualment al Heap.

---

## 1. Estàtica vs Dinàmica (Stack vs Heap)

| Característica | Memòria Estàtica (Stack / Pila) | Memòria Dinàmica (Heap / Munt) |
| :--- | :--- | :--- |
| **Quan es decideix?** | Temps de compilació | Temps d'execució |
| **On es guarda?** | Stack (Pila) | Heap (Munt) |
| **Assignació** | Automàtica (variables locals) | Manual (`malloc`, `calloc`, `realloc`) |
| **Alliberament** | Automàtica (en sortir de la funció) | Manual (`free`) |
| **Flexibilitat** | Rígida (mida fixa) | Flexible (pot créixer o minvar) |

> [!example] Exemple d'inicialització
> La memòria dinàmica **NO s'inicialitza** automàticament. Conté "escombraries" de processos anteriors. Si volem que comenci a zero, hem d'usar `calloc()` o un bucle.

---

## 2. Funcions Bàsiques de Gestió de Memòria

### 🔹 `malloc()` (Memory Allocation)
Reserva un nombre específic de bytes al Heap.
*   **Sintaxi:** `void *malloc(size_t size);`
*   **Retorn:** Un punter a l'inici del bloc (o `NULL` si falla).
*   **Fórmula:** `nombre_elements * sizeof(tipus_de_dada)`

```c
int *p = malloc(5 * sizeof(int)); // Reserva espai per a 5 enters
if (p == NULL) {
    // GESTIÓ D'ERROR: No hi ha prou memòria
    return 1; 
}
```

> [!warning] Regla d'Or
> El punter **no és la memòria**, només conté l'adreça. Si perds el punter (el reassignes sense fer `free`), perdràs l'accés al bloc per sempre i es produirà una **fuita de memòria**.

### 🔹 `free()` (Alliberar memòria)
Retorna el bloc de memòria al sistema operatiu.
*   **Sintaxi:** `void free(void *ptr);`
*   **Bona pràctica:** Després d'alliberar, assigna `NULL` al punter per evitar "punter penjant" (dangling pointer).

```c
free(p);
p = NULL; // Bona pràctica: evita usar-lo per error després
```

> [!danger] Errors mortals amb `free()`
> 1. **Fuita de memòria:** No alliberar mai el bloc.
> 2. **Ús després d'alliberar:** Accedir a `p[i]` després de `free(p)`.
> 3. **Doble alliberament:** Cridar `free(p)` dues vegades (el programa peta).
> 4. **Alliberar estàtica:** Fer `free()` d'un punter a una variable local (Stack).

### 🔹 `realloc()` (Redimensionar)
Canvia la mida d'un bloc reservat.
*   **Sintaxi:** `void *realloc(void *ptr, size_t new_size);`
*   **Comportament:** Pot moure el bloc a una altra adreça de memòria.

> [!important] El punter auxiliar
> **MAI** facis `p = realloc(p, ...)`. Si falla, `realloc` retorna `NULL`, perdràs l'adreça original i faràs una fuita de memòria. Fes servir un punter temporal!
> ```c
> int *aux = realloc(p, nova_mida * sizeof(int));
> if (aux != NULL) {
>     p = aux; // Només actualitzem si ha funcionat
>     n = nova_mida; // NO OBLIDIS ACTUALITZAR LA VARIABLE DE LA MIDA
> }
> ```

---

## 3. El gran embolic: Punters a Punters (`**`)

> [!question] Per què necessitem passar punters a punters (`int **`)?
> A C, **tot es passa per valor** (es fa una còpia).
> *   Si passes un punter simple (`int *p`), pots modificar el *valor* al qual apunta (`*p = 5`), però **no pots canviar la seva adreça** (`p = nova_adreca`), perquè només modifiques la còpia local.
> *   Si necessites que una funció et canviï el punter original (ex: per assignar-li un `malloc` o canviar a quin sensor apunta), has de passar-li **l'adreça del punter** (`int **`).

```c
// MALAMENT: 'p' al main seguirà sent NULL
void reservar_mal(int *p) {
    p = malloc(5 * sizeof(int)); 
}

// BÉ: Repem l'adreça del punter
void reservar_be(int **p) {
    *p = malloc(5 * sizeof(int)); 
}

int main() {
    int *array = NULL;
    reservar_be(&array); // Passem l'adreça de l'array
}
```

---

## 4. Arrays Dinàmics Bidimensionals (El "Mètode de l'Array de Punters")

Quan volem una matriu dinàmica (`float **matriu`), no és un bloc únic, sinó un **array de punters**.

1.  **Reserva de l'array de punters:** Creem les files (cada element és una adreça).
2.  **Reserva de les files:** Per a cada fila, reservem l'espai de les columnes.

```c
float **matriu = malloc(files * sizeof(float *)); // 1. Array de punters

for (int i = 0; i < files; i++) {
    matriu[i] = malloc(columnes * sizeof(float)); // 2. Bloc de floats per a cada fila
}
```
> [!tip] Visualització Mental
> Imagina un taulell d'hotel. El `float **` és el taulell amb els números d'habitació. Cada número (punter) et porta a una habitació (la fila) on hi ha llits (els floats). Les habitacions NO estan juntes a l'edifici (memòria fragmentada).

> [!warning] Alliberament per a matrius 2D
> S'ha de fer en ordre invers: Primer s'alliberen les habitacions (files), després el taulell.
> ```c
> for (int i = 0; i < files; i++) free(matriu[i]);
> free(matriu);
> ```

---

## 5. Exercici Complet Resolt: Sensors de Temperatura

**Enunciat:** Un hivernacle té sensors de temperatura. Es desconeix el nombre de sensors (files) i mesures (columnes) per endavant.

```c
#include <stdio.h>
#include <stdlib.h>

// 1. Reservar matriu
float **reservar_matriu(int files, int columnes) {
    if (files <= 0 || columnes <= 0) return NULL;
    
    float **m = malloc(files * sizeof(float *));
    if (m == NULL) return NULL;
    
    for (int i = 0; i < files; i++) {
        m[i] = malloc(columnes * sizeof(float));
        if (m[i] == NULL) return NULL; // (Idealment caldria alliberar el que s'ha creat abans de retornar NULL)
    }
    return m;
}

// 2. Llegir dades
int llegir_temperatures(float **m, int files, int columnes) {
    if (m == NULL) return 0;
    int lectures = 0;
    for (int i = 0; i < files; i++) {
        for (int j = 0; j < columnes; j++) {
            // Si scanf falla (l'usuari fica una lletra), aturem i retornem
            if (scanf("%f", &m[i][j]) == 1) {
                lectures++;
            } else {
                return lectures; 
            }
        }
    }
    return lectures;
}

// 3. Calcular mitjana d'un sol sensor
int calcular_mitjana(float **m, int sensor, int columnes, float *mitjana) {
    if (m == NULL || mitjana == NULL) return -1;
    if (sensor < 0 || columnes <= 0) return -1;

    *mitjana = 0.0; // INICIALITZAR SEMPRE ABANS DE SUMAR
    for (int i = 0; i < columnes; i++) {
        *mitjana += m[sensor][i];
    }
    *mitjana = *mitjana / (float)columnes; // DIVIDIR PEL TOTAL
    return 0;
}

// 4. Mostrar mitjanes de tots
void mostrar_mitjanes(float **m, int files, int columnes) {
    if (m != NULL) {
        for (int i = 0; i < files; i++) {
            float mitjana = 0;
            // Guardem el resultat per comprovar si ha anat bé (0)
            if (calcular_mitjana(m, i, columnes, &mitjana) == 0) {
                printf("Mitjana sensor %d: %.3f\n", i, mitjana);
            }
        }
    }
}

// 5. Alliberar matriu
void alliberar_matriu(float **m, int files) {
    if (m != NULL) {
        for (int i = 0; i < files; i++) {
            free(m[i]);
        }
        free(m);
        m = NULL; // Bona pràctica (encara que només afecta la còpia local)
    }
}
```

---

## 6. Eines de Depuració: Valgrind

Valgrind és una eina (nativa de Linux, però executable a Windows via WSL) que analitza fuites de memòria.

*   **Compilació per depurar:** Sempre compila amb `-g` (informació de depuració) i `-O0` (zero optimitzacions, per no perdre el fil de les línies de codi).
    `gcc -Wall -Wextra -g -O0 programa.c -o programa`
*   **Execució:**
    `valgrind --leak-check=full ./programa`

> [!info] Què és `-O0`?
> És el nivell d'optimització zero de GCC. Li diu al compilador "no reordenis ni eliminis el meu codi, vull que l'executable segueixi exactament l'ordre del fitxer font" per poder veure exactament on peta.
