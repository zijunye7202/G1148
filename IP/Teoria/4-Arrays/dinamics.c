/*

La memoria dinamica es necessaria quan volem reservar una quantitat de memoria necessaria sense
saber previament la mida exacta.

A diferencia de la memoria estatica, mida de la qual es coneix en temps de compilacio
(ja que el compilador llegeix la mida que nosaltres assignem abans d'executar el programa),
la memoria dinamica te una mida que es coneix a mesura que executem el programa, i es 
emmagatzemada al heap (munt) de la memoria. 

La memoria estatica s'assigna automaticament quan creem variables (locals) en les funcions
i son emmagatzemades al stack (pila) de la memoria, tambe s'alliberen automaticament quan sortim
de la funcio. Pero tenen menys flexibilitat al no poder redimensionar la mida encara que siguin
mes rapids.

D'altra banda, la memoria dinamica es mes lenta ja que requereix assignacio i alliberament de
memoria per part del programador, mitjançant funcions gestionades de forma manual.

*/ 

/*

void *malloc(size_t size);

malloc() es una funcio que demana al sistema operatiu una reserva de memoria dinamica.

1. No reservem amb nombre d'elements sino en bytes, mitjançant el parametre size.
2. Retorna void * al ser un punter generic (la funcio no sap encara el tipus de dada 
que farem servir)
3. Si no hi ha prou memoria al sistema, retorna NULL (important a comprovar)





*/