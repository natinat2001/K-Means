import os
import sys
import re
from pathlib import Path

def extreure_sumes_traces(fitxer):
	patro = r'Seqüència de sumes de les traces:\s\[(.*?)\]'
	
	with open(fitxer, 'r') as f:
		contingut = f.read()
		
	return re.findall(patro, contingut)
	
if len(sys.argv) != 2:
	print ("Ús: carpeta")
	sys.exit(1)
	
fsortida = open(sys.argv[1] + "sumes_traces.txt", 'w')
fitxers = [f for f in Path(sys.argv[1]).iterdir()]
fitxers.sort()
	
for fitxer in fitxers: 
	if fitxer.is_file():
		sumes_traces = extreure_sumes_traces(fitxer)
		for traca in sumes_traces:
			fsortida.write(traca)
		fsortida.write("\n")
