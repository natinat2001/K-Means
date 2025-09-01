import os
import sys
import re
from pathlib import Path

def extreure_interna_1(fitxer):
	patro = r'Puntuació de la partició \(mesura 1\):\s([+-]?[0-9]*[.]?[0-9]+)'
	
	with open(fitxer, 'r') as f:
		contingut = f.read()
		
	return re.findall(patro, contingut)
	
def extreure_interna_2(fitxer):
	patro = r'Puntuació de la partició \(mesura 2\):\s([+-]?[0-9]*[.]?[0-9]+)'
	
	with open(fitxer, 'r') as f:
		contingut = f.read()
		
	return re.findall(patro, contingut)
	
def extreure_externa(fitxer):
	patro = r'Mesura externa del conjunt:\s([+-]?[0-9]*[.]?[0-9]+)'
	
	with open(fitxer, 'r') as f:
		contingut = f.read()
		
	return re.findall(patro, contingut)
	
if len(sys.argv) != 2:
	print ("Ús: carpeta")
	sys.exit(1)
	
fsortida = open(sys.argv[1] + "mesures.txt", 'w')
fitxers = [f for f in Path(sys.argv[1]).iterdir()]
fitxers.sort()
cadena_interna_1 = ""
cadena_interna_2 = ""
cadena_externa = ""
	
for fitxer in fitxers: 
	if fitxer.is_file():
		for m1 in extreure_interna_1(fitxer):
			cadena_interna_1 += m1 + ","
		for m2 in extreure_interna_2(fitxer):
			cadena_interna_2 += m2 + ","
		for m3 in extreure_externa(fitxer):
			cadena_externa += m3 + ","
fsortida.write("Mesures internes 1: " + cadena_interna_1 + "\n")
fsortida.write("Mesures internes 2: " + cadena_interna_2 + "\n")
fsortida.write("Mesures externes: " + cadena_externa)
