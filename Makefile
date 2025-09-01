COPTIONS = -I . -O3

all: kMeans kMedians kMedoids

debug: kMeansDebug kMediansDebug kMedoidsDebug

kMedoids: kMeans.o kMedoids.o mainKmedoids.o matrius.o
	g++ -o $@ $?

kMedoidsDebug: kMeansDebug.o kMedoidsDebug.o mainKmedoidsDebug.o matriusDebug.o
	g++ -o $@ $?

kMedians: kMeans.o kMedians.o mainKmedians.o matrius.o
	g++ -o $@ $?

kMediansDebug: kMeansDebug.o kMediansDebug.o mainKmediansDebug.o matriusDebug.o
	g++ -o $@ $?

kMeans: kMeans.o mainKmeans.o matrius.o
	g++ -o $@ $?

kMeansDebug: kMeansDebug.o mainKmeansDebug.o matriusDebug.o
	g++ -o $@ $?

mainKmedoids.o: main.cc
	g++ -o $@ -c $? $(COPTIONS) -DKMEDOIDS

mainKmedoidsDebug.o: main.cc
	g++ -o $@ -c $? $(COPTIONS) -DKMEDOIDS -g

mainKmedians.o: main.cc
	g++ -o $@ -c $? $(COPTIONS) -DKMEDIANS

mainKmediansDebug.o: main.cc
	g++ -o $@ -c $? $(COPTIONS) -DKMEDIANS -g

mainKmeans.o: main.cc
	g++ -o $@ -c $? $(COPTIONS) -DKMEANS

mainKmeansDebug.o: main.cc
	g++ -o $@ -c $? $(COPTIONS) -DKMEANS -g

kMeans.o: kMeans.cc
	g++ -c $? $(COPTIONS)

kMeansDebug.o: kMeans.cc
	g++ -o $@ -c $? $(COPTIONS) -g

kMedians.o : kMedians.cc
	g++ -c $? $(COPTIONS)

kMediansDebug.o: kMedians.cc
	g++ -o $@ -c $? $(COPTIONS) -g

kMedoids.o : kMedoids.cc
	g++ -c $? $(COPTIONS)

kMedoidsDebug.o: kMedoids.cc
	g++ -o $@ -c $? $(COPTIONS) -g

matrius.o: matrius.cc
	g++ -c $? $(COPTIONS)

matriusDebug.o: matrius.cc
	g++ -o $@ -c $? $(COPTIONS) -g

clean:
	rm -f *.o $(EXEC)
	rm -f kMeans kMedians kMedoids *Debug

clean_output:
	rm -f ./OUTPUT/dataset1/mitjana/*
	rm -f ./OUTPUT/dataset1/mediana/*
	rm -f ./OUTPUT/dataset1/medoid/*
	rm -f ./OUTPUT/dataset2/mitjana/*
	rm -f ./OUTPUT/dataset2/mediana/*
	rm -f ./OUTPUT/dataset2/medoid/*
	rm -f ./OUTPUT/dataset3/mitjana/*
	rm -f ./OUTPUT/dataset3/mediana/*
	rm -f ./OUTPUT/dataset3/medoid/*
	rm -f ./OUTPUT/dataset4/mitjana/*
	rm -f ./OUTPUT/dataset4/mediana/*
	rm -f ./OUTPUT/dataset4/medoid/*
	rm -f ./OUTPUT/dataset5/mitjana/*
	rm -f ./OUTPUT/dataset5/mediana/*
	rm -f ./OUTPUT/dataset5/medoid/*
	rm -f ./OUTPUT/dataset6/mitjana/*
	rm -f ./OUTPUT/dataset6/mediana/*
	rm -f ./OUTPUT/dataset6/medoid/*
