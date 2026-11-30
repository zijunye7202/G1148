## Recursivitat: Conceptes clau

1. Motivació

2. Definició i anatomia: cas base i reducció

3. Cost i eficiència: pila d'execució. Versió iterativa

## 1. Motivació i Definició

Ja hem vist que una funció en pot cridar a una altra... però té sentit que una funció es cridi a si mateixa?

Veiem un exemple: el càlcul del **factorial**.

$$
n! = \begin{cases} 1 & \text{si } n = 0, \\ 1 & \text{si } n = 1, \\ n \cdot (n-1)! & \text{si } n > 1 \end{cases}
$$

> **Definició:** La recursivitat és una tècnica de resoldre un problema computacional en el que la solució depèn de solucions a instàncies més petites del mateix problema. *(Font: Wikipedia)*

El problema es redueix a versions més petites fins a arribar a un cas molt senzill que podem resoldre directament.

### Exemple de càlcul del factorial

```python
def factorial(n: int) -> int:
    if n == 0:
        return 1
    return n * factorial(n - 1)

```

**Traça d'execució per a `factorial(4)`:**

* `factorial(4)` $\rightarrow 4 \times \text{factorial}(3) = 4 \times 6 = 24$

* `factorial(3)` $\rightarrow 3 \times \text{factorial}(2) = 3 \times 2 = 6$

* `factorial(2)` $\rightarrow 2 \times \text{factorial}(1) = 2 \times 1 = 2$

* `factorial(1)` $\rightarrow 1 \times \text{factorial}(0) = 1 \times 1 = 1$

* `factorial(0)` $\rightarrow 1$ *(Cas base)*

## 2. Anatomia d'una funció recursiva

Quan resolem un problema amb recursivitat ens cal definir:

1. **El cas base:** la condició que atura la recursió.

2. **La crida recursiva:** com avancem cap al cas base, fent el problema més petit cada vegada.

> **⚠️ Errors típics:**
>
> * Oblidar el cas base: l'execució no pararà mai, serà infinita.
>
> * No reduir el problema correctament.
>
> * Pensar només en el primer pas sense tenir clar tot el problema.

### Exercici 1

*Notebook de suport: `Tema5RecursivitatExercici1.ipynb`*

Escriu una funció que calculi $X^n$ amb recursivitat ($x$ i $n$ enters). Defineix quin és el cas base i com vas reduint el problema a cada crida.

## 3. Cost i eficiència: La successió de Fibonacci

La recursivitat no sempre és la millor solució. Observem què passa amb les crides de Fibonacci:

$$
F_n = \begin{cases} F_{n-1} + F_{n-2} & \text{if } n > 1 \\ 1 & \text{if } n = 1 \\ 0 & \text{if } n = 0 \end{cases}
$$

```
def fibonacci(n: int) -> int:
    if n == 0:
        return n
    if n == 1:
        return n
    else:
        return fibonacci(n - 1) + fibonacci(n - 2)

```

### Arbre de crides i repetició de càlculs

En executar `fibonacci(n)`, es produeixen moltes crides redundants per calcular exactament els mateixos valors:

```
                  F_n
               /       \
          F_{n-1}     F_{n-2}
          /     \     /     \
     F_{n-2}  F_{n-3} F_{n-3} F_{n-4}
      /   \
 F_{n-3} F_{n-4} ...

```

| $n$ | $F_n$ | Casos base (`c.b.`) |
| --- | ----- | ------------------- |
| 0   | 0     | 0                   |
| 1   | 1     | 0                   |
| 2   | 1     | 2                   |
| 3   | 2     | 3                   |
| 4   | 3     | 5                   |
| 5   | 5     | 8                   |
| 6   | 8     | 13                  |


### Versions iteratives de Fibonacci (Millora d'eficiència)

*Notebook de suport: `TeoriaFibonacci.ipynb`*

```python
# Versió iterativa amb llista
def fibonacci_iteratiu(n: int) -> int:
    if n == 0:
        return 0
    seq: list[int] = [0, 1]
    for i in range(2, n + 1):
        seq.append(seq[i - 1] + seq[i - 2])
    return seq[n]

# Versió iterativa optimitzada en memòria
def fibonacci_iteratiu_optimitzat(n: int) -> int:
    a: int = 0
    b: int = 1
    for i in range(1, n + 1):
        a, b = b, a + b
    return a

```

### Què està passant dins l'ordinador? (Pila d'execució)

Fins i tot quan no hi ha repeticions (com en el factorial), la recursivitat té un cost en memòria:

* **Versió recursiva (`factorial(5)`):** Obre un marc (*frame*) nou a la pila d'execució per a cada crida (`n=5`, `n=4`, `n=3`, `n=2`, `n=1`, `n=0`) abans de començar a retornar resultats.

* **Versió iterativa (`factorial_iteratiu(5)`):** Manté un únic marc a la memòria on s'actualitzen les variables `resultat` i `i`.

```
# Recursiu
def factorial(n: int) -> int:
    if n == 0:
        return 1
    return n * factorial(n - 1)

# Iteratiu
def factorial_iteratiu(n: int) -> int:
    resultat = 1
    for i in range(1, n + 1):
        resultat *= i
    return resultat

```

### Exercicis pràctics

* **Exercici 2 (`Tema5RecursivitatExercici2.ipynb`):** Escriu una funció per comptar els elements d'una llista d'enters, i una altra per revertir una cadena (sense funcions pròpies de Python). Fes-ne una versió recursiva i una iterativa i calcula'n el cost. *(Notebook de suport: `TeoriaSumaLlista.ipynb`)*.

* **Exercici 2b (`Tema5RecursivitatExercici2b.ipynb`):** Escriu una funció que donat un nombre enter retorni una cadena amb parèntesis ben formats. Per exemple, `parentesi(3)` retornarà `"((()))"`. Fes-ne la versió recursiva i la iterativa.

### Recapitulació (Recursivitat)

| Avantatges de la recursivitat | Inconvenients de la recursivitat | 
| ----- | ----- | 
| Codi més curt, més expressiu | Sobrecàrrega de memòria (per la pila d'execució) | 
| Més proper a la definició matemàtica | Sovint ofereix menor rendiment | 

*Les versions iteratives dels algorismes solen ser més eficients, tot i que a vegades són menys elegants. Cal valorar avantatges i inconvenients en cada cas.*

## 4. Torres de Hanoi: Un problema recursiu intractable

### Origen

El joc matemàtic de les Torres de Hanoi va ser inventat pel matemàtic francès **Édouard Lucas** l'any 1883.

> *"Segons una llegenda índia, al Temple de Benarés, sota el punt que marca el centre del món, hi ha una placa de llautó amb tres agulles de diamant. Durant la creació, Déu va situar 64 discs d'or pur de diferents mides en una de les agulles, formant una torre. Els monjos porten generacions canviant de lloc, un a un, els discs de la torre entre les tres agulles de forma que mai un disc més gran es trobi sobre un més petit. Quan acabin de traslladar tots els discs a una altra agulla hauran acabat la feina, i la torre i el temple s'esfondraran, provocant un gran tro que farà desaparèixer el món."*
> *(Font: MMACA)*

### Definició del problema

Tenim tres varetes (`A`, `B`, `C`) i diversos discs. A l'inici els discs estan col·locats de més gran a més petit en la primera vareta.
El joc consisteix en passar tots els discs a la tercera vareta tenint en compte que:

* Només es pot canviar de vareta **un disc cada vegada**.

* **Mai** no podem tenir un disc col·locat sobre un que sigui més petit.

### Estratègia de resolució

Per moure una torre d'alçada $n$ de la vareta `A` a la `C` amb l'ajut de `B`:

1. Moure els $n-1$ discs superiors de `A` a `B` amb l'ajut de `C`.

2. Moure el disc més gran (el de la base) de `A` a `C`.

3. Moure els $n-1$ discs que estaven a `B` cap a `C` amb l'ajut de `A`.

### Codi de resolució

```
def moure_disc(dv: str, tv: str) -> None:
    print("movent disc de", dv, "to", tv)

def moure_torre(alcada: int, de_vareta: str, a_vareta: str, amb_vareta: str) -> None:
    if alcada == 1:
        moure_disc(de_vareta, a_vareta)
    else:
        moure_torre(alcada - 1, de_vareta, amb_vareta, a_vareta)
        moure_disc(de_vareta, a_vareta)
        moure_torre(alcada - 1, amb_vareta, a_vareta, de_vareta)

# Crida d'exemple per a 3 discs
moure_torre(3, "A", "B", "C")

```

### Arbre d'execució per a 3 discs (`3 A B C`)

*(Nota: `3 A B C` vol dir que hi ha 3 discs a `A`, que es mouran a `B` amb l'ajut de `C`)*:

1. Crida inicial: `3 A B C`

   * **Branca esquerra:** `2 A C B` (pas 2)

     * `1 A B C` (pas 3) $\rightarrow$ **Mou `A > B`** (pas 4)

     * **Mou `A > C`** (pas 5)

     * `1 B C A` (pas 6) $\rightarrow$ **Mou `B > C`** (pas 7)

   * **Moviment central:** **Mou `A > B`** (pas 8)

   * **Branca dreta:** `2 C B A` (pas 9)

     * `1 C A B` (pas 10) $\rightarrow$ **Mou `C > A`** (pas 11)

     * **Mou `C > B`** (pas 12)

     * `1 A B C` (pas 13) $\rightarrow$ **Mou `A > B`** (pas 14)

### Complexitat i Recapitulació (Torres de Hanoi)

* **Complexitat:** Si tenim $n$ discs, el nombre total de moviments necessaris és $2^n - 1$, la qual cosa implica una complexitat exponencial de **$O(2^n)$**.

* Les Torres de Hanoi és un problema recursiu **NP** (temps polinomial no determinista): pots verificar la solució fàcilment, però no és fàcil trobar-la.

* La resolució recursiva és clara i sintètica, però amb pocs discs el problema creix molt ràpidament.

* A la llegenda, si els monjos tarden 1 segon a moure cada disc, amb 64 discs ($2^{64} - 1$ moviments) tardaran **585 bilions d'anys** a moure tots els discs. No cal que patim encara per la fi del món!