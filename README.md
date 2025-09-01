# Projecte-A-k-means

## Us del generador i del consultador

Primer fem make per compilar i generar els executables:
```
make
```

Despres tindrem un executable per a cada variant respecte el calcul dels centres, que els executarem aixi:
```
./kMeans ds out fi var ini
./kMedians ds out fi var ini
./kMedoids ds out fi var
```
on ds es el numero de dataset (de l'1 al 6), out es el directori i nom del fitxer de sortida, fi i var son els criteris de finalitzacio: numero maxim d'iteracions que fa l'algorisme i variança minima de canvis de punts en una iteracio respectivament, i ini determina el metode d'inicialitzacio (en el cas del medoids sempre s'inicialitzara amb forgy).

Si enlloc de voler fer una execucio, en volem fer unes quantes i comprovar la tendencia de l'agrupacio de les dades i les mitjanes de les puntuacions de les diverses mesures, podem executar un script de python que ens permet fer 30 execucions de cada variant d'inicialitzacio (forgy,random,++) d'un dataset i una variant de calculs de centres (mitjana,mediana,medoid) determinats, d'aquesta manera:
```
python generador.py ds cen
```
on cen referencia la variant en quant als calculs de centres.

I a continuacio podem veure els resultats amb el fitxer experimentacio.ipynb, que mostra graficament tots els atributs descrits anteriorment. Canviant la variable num_dataset aconseguirem les grafiques del dataset que volem analitzar, executant posteriorment la cel·la.
