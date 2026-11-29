
# 📦 Arrays Estàtics en C (Tema 4)

> [!info] Què és un array?
> Un array és una variable que emmagatzema un conjunt de dades **del mateix tipus** en **posicions contigües de memòria**. Tots els elements comparteixen el mateix nom i s'identifiquen per un **índex** (que comença sempre a 0).
> 
> **Per què els necessitem?** Per no haver de declarar variables com `nota1`, `nota2`, `nota3`... `notaN`.

> [!warning] Regla d'Or
> La mida d'un array estàtic es defineix en **temps de compilació** i **MAI canvia** durant l'execució. Es guarden a la memòria **Stack (Pila)**.

---

## 1. Declaració i Inicialització

### Sintaxi
```c
tipus nom_array[mida];
```
El compilador reserva `mida` posicions consecutives per a valors d'aquell `tipus`. L'índex vàlid sempre va de `0` a `mida - 1`.

### Formes d'inicialitzar
```c
// 1. Inicialització completa
int valors[4] = {5, 23, 5, 1};

// 2. Mida deduïda pel compilador
int valors[] = {14, 32, 44, 12}; // Saps que tindrà mida 4

// 3. Inicialització parcial (la resta es posa a 0 automàticament)
int valors[6] = {5}; // valors[0]=5, valors[1..5]=0

// 4. Sense inicialitzar (PERILL!)
int valors[4]; 
// Si és una variable local, conté "escombraries" de la memòria.
// Si és una variable global, s'inicialitza a 0.
```

---

## 2. L'operador `sizeof()` i el seu parany

`sizeof()` ens permet calcular la mida en bytes.

*   **`sizeof(array)`**: Retorna la mida **total** de l'array en bytes.
*   **`sizeof(tipus)`**: Retorna la mida d'un sol element.
*   **Nombre d'elements**: `sizeof(array) / sizeof(tipus)`

> [!danger] EL PARANY MORTAL (Pàgina 13 del PDF)
> **MAI** intentis calcular la mida d'un array amb `sizeof()` dins d'una funció on l'array s'ha passat com a paràmetre.
> 
> Quan passes un array a una funció, aquest **decau a un punter**. Per tant, `sizeof(array)` dins la funció et retornarà la mida del punter (típicament 8 bytes en sistemes de 64 bits), no la mida real de l'array!
> 
> **Solució:** Sempre has de passar la mida de l'array com un paràmetre addicional (`int n`).

---

## 3. Esquemes Iteratius (Recórrer i Cercar)

Els arrays es tracten com a seqüències. Per recórrer-los fem servir bucles.

### A) Recorregut (Traversal)
Visitar tots els elements un per un.
```c
for (int i = 0; i < TAMANY; i++) {
    printf("%d ", array[i]);
}
```

### B) Cerca (Search)
Buscar un element i aturar-se quan es troba. Es fa servir un `while` amb una variable booleana (flag).
```c
bool trobat = false;
int idx = 0;
int num_a_cercar = 7;

while (idx < TAMANY && !trobat) {
    if (array[idx] == num_a_cercar) {
        trobat = true; // Aturem el bucle
    } else {
        idx++;
    }
}

if (trobat) printf("Trobat a la posició %d\n", idx);
else printf("No trobat\n");
```

---

## 4. Arrays com a Paràmetres de Funcions

Quan passem un array a una funció, **no es fa una còpia** de l'array. El que es passa és l'adreça de memòria del primer element.

```c
// Aquestes dues declaracions són EXACTAMENT el mateix:
void llegir_array(float dades[], int n);
void llegir_array(float *dades, int n);
```

> [!important] Pas per Referència (implícit)
> Com que la funció rep l'adreça original de l'array, **qualsevol canvi que facis als elements dins de la funció afectarà l'array original** del `main`.

---

## 5. Arrays Multidimensionals (Matrius)

Es declaren amb més d'un índex. El primer índex accedeix a la fila i el segon a la columna.
```c
int matriu[2][3] = {{1, 2, 3}, {4, 5, 6}};
```

### Com es guarden a la memòria?
A C, **totes les files es guarden en una mateixa fila contínua** (posicions consecutives). Un array de 2x3 és, en realitat, un bloc de 6 enters seguits.

### Punters i tipus (Molt important)
*   `matriu` i `matriu[0]` apunten a la mateixa adreça d'inici de memòria.
*   Però tenen tipus diferents:
    *   **`matriu`**: És de tipus `int (*)[3]` (punter a un array de 3 enters). Si sumes `matriu + 1`, avança **12 bytes** (una fila sencera).
    *   **`matriu[0]`**: És de tipus `int *` (punter a un enter). Si sumes `matriu[0] + 1`, avança **4 bytes** (un enter).

---

## 💻 Exercici Resolt (Pàgina 20)

**Enunciat:** Escriu una funció que llegeix nombres decimals des de teclat i els emmagatzema en un array.

```c
#include <stdio.h>

#define MAX 10

// Funció que llegeix l'array. Rep l'array i la seva mida 'n'.
void llegir_array(float dades[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Introdueix el valor %d: ", i + 1);
        // Recorda l'operador & per guardar a la posició exacta
        scanf("%f", &dades[i]); 
    }
}

int main(void) {
    float altures[MAX];
    int num_alumnes = 5;

    // Passem l'array i la mida (mai fem servir sizeof dins la funció!)
    llegir_array(altures, num_alumnes);

    // Mostrar el resultat per comprovar
    for (int i = 0; i < num_alumnes; i++) {
        printf("Valor %d: %.2f\n", i + 1, altures[i]);
    }

    return 0;
}
```
