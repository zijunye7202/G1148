## 1. El cost de treballar amb cadenes de text

Quan treballem amb cadenes de text, qualsevol operació es complica perquè hem de fer el tractament caràcter a caràcter.

Veiem per exemple el següent codi:

```python
def is_unique(paraula):
    caracters_vistos = []
    for car in paraula:
        if car in caracters_vistos:
            return False
        caracters_vistos.append(car)
    return True
```

### Anàlisi de complexitat

```python
def is_unique(paraula):
    caracters_vistos = []          # 1 pas
    for car in paraula:            # per n, on n = nombre caràcters a paraula
        if car in caracters_vistos: # in té un cost m, m = len(caracters_vistos)
            return False           # 1 pas
        caracters_vistos.append(car) # 1 pas
    return True                    # 1 pas
```

`caracters_vistos` tindrà $1$ caràcter el primer cop, $2$ el segon, $3\dots$ fins a $n-1$ caràcters en el pitjor cas. El cost d'iterar sobre aquest `in` és una sèrie aritmètica:

$$\sum_{i=1}^{q} i = \frac{q(q+1)}{2} \approx q^2$$

El cost és $1 + n^2 + n + 1 \implies O(n^2)$.

Un petit algorisme com el que s'ha vist ja té un cost $O(n^2)$ on $n$ és el nombre de caràcters del text a processar. Si hem de processar una pàgina web o un llibre, els costos són molt grans!

---

## 2. Cercar un text

Un dels algorismes de text d'ús més generalitzat és buscar una paraula dins un text gran. Aquest algorisme es fa servir en:
* Editors de text
* Bioinformàtica
* Cercadors d'internet
* Bases de dades
* Antivirus
* LLMs

### Definició del problema

Tenim una cadena $P$ (patró) de $m$ caràcters (la que volem trobar) i una cadena $T$ (text) de $n$ caràcters (en la que busquem el patró), amb $n > m$.

**Exemples:**
* **P:** `001011` | **T:** `10010101101001100101111010`
* **P:** `happy` | **T:** `It is never too late to have a happy childhood.`
* **P:** `GATTCAC` | **T:** `ATCGGATATCCGGAAACTGGTAGCGTGTAGGAGGTAGCCTGGAAG`

### Solució ingènua (Força Bruta)

Una solució ingènua al problema seria anar buscant el patró d'esquerra a dreta a cada posició:

```text
10010100010111101001001101
001011
.001011
..001011
...001011
...
.......001011 (coincidència)
```

#### Passos i Codi

1. Alineem el patró a l'inici del text.
2. Ens movem d'esquerra a dreta comparant cada caràcter del patró amb el caràcter corresponent del text. Repetim fins que tots els caràcters fan correspondència o trobem diferència.
3. Si hem trobat diferència anem al pas 2, realineant patró una posició a la dreta. Anem avançant fins que s'acabi el text.

```python
def CercaTextForcaBruta(t: str, p: str) -> int: # conegut com BFStringMatching
    m: int = len(p)                          # 1 pas
    n: int = len(t)                          # 1 pas
    for i in range(n - m + 1):               # el de dintre per n-m vegades
        # i és la posició inicial del patró
        j: int = 0                           # 1 pas
        while j < m and p[j] == t[i + j]:    # en el cas pitjor, el de dintre per m vegades
            j += 1                           # 2 passos
        # j són els caràcters que coincideixen
        if j == m:                           # 1 pas
            return i                         # 1 pas (només s'executarà un cop)
    return -1                                # 1 pas (s'executarà aquest o l'anterior)
```

#### Complexitat
* **Cas pitjor:** $\text{cost} = 2 + (n-m) \cdot (1 + (m-1) \cdot 2 + 1) + 1 \implies O(n \cdot m)$.
* **Cas millor:** Que el patró encaixi a la primera. Llavors tindríem $O(m)$.
* **Cas mig:** Empíricament s'ha vist que la complexitat mitja en llenguatge natural és $O(n + m)$, quasi equivalent a $O(n)$.

---

### Algorisme de Boyer-Moore-Horspool

* **Robert S. Boyer** i **J. Strother Moore**, dos matemàtics d'Estats Units, l'any 1977 van desenvolupar l'algorisme Boyer-Moore per cercar cadenes que millora la versió ingènua gràcies a preprocessar l'entrada.
* **Nigel Horspool**, un informàtic d'Estats Units, va fer una versió millorada d'aquest algorisme, que tot i tenir el mateix ordre de complexitat, simplifica l'algorisme original de Boyer-Moore.

#### Funcionament

En aquest algorisme comencem pel final del patró i si és diferent a la lletra del text, desplacem el patró a la dreta tantes posicions com faci falta fins que ambdues lletres coincideixin.

```text
JIM.SAW.ME.IN.A.BARBERSHOP
BARBER
      BARBER
            BARBER
                  BARBER (coincidència)
```

#### Taula de desplaçaments

Per a poder fer els salts en el patró (de $m$ caràcters) hem de tenir una taula en la que, donada una lletra, ens indiqui quin salt hem de fer ($m$ si no és al patró, la mínima distància al darrer caràcter altrament).

* Si el patró és `BAOBAB` ($m=6$):

| A | B | C | D | E | F | G | H | I | J | K | L | M | N | O | P | Q | R | S | T | U | V | W | X | Y | Z |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 2 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 3 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 |

* Si el patró és `BARBER` ($m=6$):

| A | B | C | D | E | F | G | H | I | J | K | L | M | N | O | P | Q | R | S | T | U | V | W | X | Y | Z |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 4 | 2 | 6 | 6 | 1 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 3 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 |

*(Nota: la taula original de la diapositiva mostra valors per a cada lletra segons la seva posició al patró).*

#### Codi Horspool

```python
def BoyerMooreHorspool(patro: str, text: str) -> int:
    m: int = len(patro)
    n: int = len(text)
    if m > n:
        return -1
    
    taula_desplacaments = []
    for k in range(256):
        taula_desplacaments.append(m)
    for k in range(m - 1):
        taula_desplacaments[ord(patro[k])] = m - k - 1
    taula_desplacaments = tuple(taula_desplacaments)
    
    k = m - 1
    while k < n:
        j = m - 1
        i = k
        while j >= 0 and text[i] == patro[j]:
            j -= 1
            i -= 1
        if j == -1:
            return i + 1
        k += taula_desplacaments[ord(text[k])]
    return -1
```

#### Complexitat
* A la complexitat de l'algorisme ingenu se li afegeix el cost de generar la taula de desplaçaments.
* **Cas pitjor:** Té el mateix cost $O(n \cdot m)$.
* **Cas promig:** És d'$O(n)$, però és molt més eficient a la pràctica que el codi ingenu.

---

## 3. Cerca aproximada d'un text

Tenim una cadena $P$ (patró) de $m$ caràcters i una cadena $T$ (text) de $n$ caràcters, amb $n > m$.
El que busquem ara no és exactament el patró sinó la subcadena de $T$ que s'hi assembla més, és a dir, amb la **distància d'edició menor**.

**Exemples amb T = `JIM SAW ME IN A BARBERSHOP`:**
* **P:** `BERBER` $\rightarrow$ Té una distància d'$1$ (respecte a `BARBER`).
* **P:** `BRBAR` $\rightarrow$ Té una distància de $2$.
* **P:** `VARVAR` $\rightarrow$ Té una distància de $3$.

---

## 4. Algorisme de Levenshtein (Distància d'edició)

**Vladimir Iosifovich Levenshtein**, un científic rus que feia recerca sobre computació i combinatòria, va desenvolupar aquest algoritme l'any 1965.

### Conceptes preliminars

Si volem calcular la distància entre el patró i el text, hem de veure quants canvis hem de fer al patró per a que sigui igual que el text. Considerarem 3 operacions, cadascuna de **cost 1**:
1. **Inserció (I):** afegir una lletra al patró.
2. **Deletion (D):** treure una lletra al patró.
3. **Substitució (S):** canviar una lletra al patró.

Considerem també la possibilitat de que dos caràcters **coincideixin (C)**, i llavors el **cost és 0**.

**Exemples (T = `BARBER`):**
* **P:** `BERBER` $\rightarrow$ 1 canvi, distància $1$ (Substituïm `E` per `A`).
* **P:** `BRBAR` $\rightarrow$ 2 canvis, distància $2$ (Afegim `A` al patró, substituïm `A` per `E`).
* **P:** `VARVAR` $\rightarrow$ 3 canvis, distància $3$ (Substituïm `V`$\rightarrow$`B`, `V`$\rightarrow$`B`, `A`$\rightarrow$`E`).

### Procediment de càlcul (Programació Dinàmica)

Anem omplint una matriu calculant la distància de cada prefix del text amb cada prefix del patró:
1. **Pas 1 (Primera fila):** Si el patró fos buit, la distància seria inserir una lletra per cada lletra del text ($0, 1, 2, \dots, n$).
2. **Pas 2 (Primera columna):** Si el text fos buit però el patró no, la distància seria esborrar cadascuna de les lletres del patró ($0, 1, 2, \dots, m$).
3. **Pas 3 (Resta de caselles):** Avancem pel camí òptim escollint el mínim cost entre les 3 caselles adjacents:
   * **Inserir** un caràcter a $P$ (avançar a la dreta: `matriu[i][j-1] + 1`).
   * **Esborrar (Delete)** un caràcter a $P$ (avançar avall: `matriu[i-1][j] + 1`).
   * **Coincidir o Substituir** un caràcter a $P$ (avançar en diagonal: `matriu[i-1][j-1] + (0 si coincideixen, 1 si són diferents)`).

#### Exemple: `LEVENSHTEIN` vs `MEILENSTEIN`

| patró \ text | | **M** | **E** | **I** | **L** | **E** | **N** | **S** | **T** | **E** | **I** | **N** |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| | **0** | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
| **L** | 1 | **1** | 2 | 3 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
| **E** | 2 | 2 | **1** | 2 | 3 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
| **V** | 3 | 3 | 2 | **2** | **3** | 4 | 4 | 5 | 6 | 7 | 8 | 9 |
| **E** | 4 | 4 | 3 | 3 | 3 | **3** | 4 | 5 | 6 | 6 | 7 | 8 |
| **N** | 5 | 5 | 4 | 4 | 4 | 4 | **3** | 4 | 5 | 6 | 7 | 7 |
| **S** | 6 | 6 | 5 | 5 | 5 | 5 | 4 | **3** | 4 | 5 | 6 | 7 |
| **H** | 7 | 7 | 6 | 6 | 6 | 6 | 5 | **4** | 4 | 5 | 6 | 7 |
| **T** | 8 | 8 | 7 | 7 | 7 | 7 | 6 | 5 | **4** | 5 | 6 | 7 |
| **E** | 9 | 9 | 8 | 8 | 8 | 7 | 7 | 6 | 5 | **4** | 5 | 6 |
| **I** | 10 | 10 | 9 | 8 | 9 | 8 | 8 | 7 | 6 | 5 | **4** | 5 |
| **N** | 11 | 11 | 10 | 9 | 9 | 9 | 8 | 8 | 7 | 6 | 5 | **4** |

La distància final a la cantonada inferior dreta és **4** (Operacions del camí: `S`, `C`, `S`, `I`, `C`, `C`, `C`, `D`, `C`, `C`, `C`, `C`).

### Codi Distància de Levenshtein

```python
def distancia_levenshtein(patro, text):
    if len(text) == 0:
        return len(patro)
    
    llargada_patro = len(patro) + 1
    llargada_text = len(text) + 1
    matriu_distancies = [[0] * llargada_text for x in range(llargada_patro)]
    
    for i in range(llargada_patro):
        matriu_distancies[i][0] = i
    for j in range(llargada_text):
        matriu_distancies[0][j] = j
        
    for i in range(1, llargada_patro):
        for j in range(1, llargada_text):
            deletion = matriu_distancies[i - 1][j] + 1
            insercio = matriu_distancies[i][j - 1] + 1
            substitucio = matriu_distancies[i - 1][j - 1]
            if patro[i - 1] != text[j - 1]:
                substitucio += 1
            matriu_distancies[i][j] = min(insercio, deletion, substitucio)
            
    return matriu_distancies[llargada_patro - 1][llargada_text - 1]
```

### Cercar un text aproximat: Optimització

* **Solució ingènua:** Calcular la distància de Levenshtein del patró respecte a totes les subcadenes possibles de $T$ ($\frac{n(n+1)}{2}$ subcadenes $\rightarrow O(n^2)$) costaria $O(n^3 \cdot m)$.
* **Optimització:** Si a la matriu de Levenshtein **omplim la primera fila amb zeros**, tindrem una variació que ens permetrà trobar la subcadena de distància mínima en $O(n \cdot m)$. El valor mínim de la darrera fila indicarà la distància mínima, i desfent el camí enrere (*backtracking*: `C`/`S` en diagonal, `I` a l'esquerra, `D` cap amunt) sabrem quina subcadena és.

### Exercicis resolts de Levenshtein

**Patró:** `sitting` | **Text:** `kitten`

| patró \ text | | **k** | **i** | **t** | **t** | **e** | **n** |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| | **0** | 1 | 2 | 3 | 4 | 5 | 6 |
| **s** | 1 | **1** | 2 | 3 | 4 | 5 | 6 |
| **i** | 2 | 2 | **1** | 2 | 3 | 4 | 5 |
| **t** | 3 | 3 | 2 | **1** | 2 | 3 | 4 |
| **t** | 4 | 4 | 3 | 2 | **1** | 2 | 3 |
| **i** | 5 | 5 | 4 | 3 | 2 | **2** | 3 |
| **n** | 6 | 6 | 5 | 4 | 3 | 3 | **2** |
| **g** | 7 | 7 | 6 | 5 | 4 | 4 | **3** |

* **Distància final:** $3$
* **Camí d'operacions:** `S` (`s`$\rightarrow$`k`), `C` (`i`), `C` (`t`), `C` (`t`), `S` (`i`$\rightarrow$`e`), `C` (`n`), `I` (inserir `g`).

---

## 5. Subcadenes amb condicions: Finestres lliscants (*Sliding Window*)

Un altre problema habitual en cadenes de text és buscar una subcadena que compleixi una propietat: sense caràcters repetits, amb tantes vocals com consonants, que sigui palíndrom, etc.

* **Solució ingènua:** Recórrer totes les subcadenes és molt car computacionalment, d'ordre $O(n^2)$ o pitjor.
* **Finestres lliscants:** Una finestra és un fragment de text delimitat per dos punters:
  * `iniciFinestra` (punter esquerre `i`)
  * `finalFinestra` (punter dret `f`)
  * La finestra pot créixer o reduir-se segons la propietat que busquem. Només llegim el text una sola vegada (**recorregut lineal, $O(n)$**).

### Exemple i Exercici: Subcadena més llarga sense caràcters repetits

**Text:** `abcabdcbb`

| Pas | Finestra actual (`[i ... f]`) | Observació | Subcadena més llarga trobada |
| :--- | :--- | :--- | :--- |
| 1 | `[a]` | Inici | `[a]` |
| 2 | `[a b]` | Creix `f` | `[a b]` |
| 3 | `[a b c]` | Creix `f` | `[a b c]` |
| 4 | `[b c a]` | `!a` repetida $\rightarrow$ avança `i` | `[a b c]` (3 lletres) |
| 5 | `[c a b]` | `!b` repetida $\rightarrow$ avança `i` | `[a b c]` (3 lletres) |
| 6 | `[c a b d]` | Creix `f` | `[c a b d]` (4 lletres) |
| 7 | `[a b d c]` | `!c` repetit $\rightarrow$ avança `i` | `[c a b d]` (4 lletres) |

* **Resultat final:** `cabd` (longitud 4).

---

## Recapitulació

* El text és un format molt costós de processar amb algoritmes.
* Els algorismes de **Boyer-Moore-Horspool** i **Levenshtein** ens ajuden a optimitzar la cerca de text exacte o aproximat.
* Les **finestres lliscants** són un mètode eficient de trobar subcadenes que compleixin una condició en temps lineal $O(n)$.