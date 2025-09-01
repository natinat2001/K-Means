import sys
import subprocess
#import numpy as np

def main():
    # Verificar que s'hagin prorcionat els dos arguments
    if len(sys.argv) != 3:
        print(f"Usage: {sys.argv[0]} ds cen")
        sys.exit(1)

    range_i = 10
    num_dataset = int(sys.argv[1])
    centre = sys.argv[2]


    # Llencar 30 execucions per a cada un dels metodes d'inicialitzacio
    for i in range(1, 31):

        if centre == "mitjana":
            exe = "./kMeans"

        elif centre == "mediana":
            exe = "./kMedians"
            
        else:
            exe = "./kMedoids"

        # Forgy
        filename = f"OUTPUT/dataset{num_dataset}/{centre}/{num_dataset}-{centre}_forgy_{i}.txt"
        with open(filename, "w") as output_file:
            if num_dataset == 4 or num_dataset == 5:
                filename = "matriu.txt"
            subprocess.run([exe, str(num_dataset), filename, str(range_i), str(0.01-0.0002*i), "forgy"], stdout=output_file)
                
        # Random
        filename = f"OUTPUT/dataset{num_dataset}/{centre}/{num_dataset}-{centre}_random_{i}.txt"
        with open(filename, "w") as output_file:
            if num_dataset == 4 or num_dataset == 5:
                filename = "matriu.txt"
            subprocess.run([exe, str(num_dataset), filename, str(range_i), str(0.01-0.0002*i), "random"], stdout=output_file)

        # KMEANS++
        filename = f"OUTPUT/dataset{num_dataset}/{centre}/{num_dataset}-{centre}_KMEANS++_{i}.txt"
        with open(filename, "w") as output_file:
            if num_dataset == 4 or num_dataset == 5:
                filename = "matriu.txt"
            subprocess.run([exe, str(num_dataset), filename, str(range_i), str(0.01-0.0002*i), "KMEANS++"], stdout=output_file)

        range_i = range_i + 1

if __name__ == "__main__":
    main()