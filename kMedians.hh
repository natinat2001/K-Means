#include <iostream>
#include <vector>
#include <set>
#include <string>
#include <time.h>
#include <stdlib.h>
#include <cmath>
#include <random>
#include "kMeans.hh"

using namespace std;
using Punt = vector<double>;

class kMedians : public kMeans {

private:

    // ------------------------------------------------------------------------------------------------------------------- //
    //                                                      METODES                                                        //
    // ------------------------------------------------------------------------------------------------------------------- //

    kMedians();

    // Quickselect per cercar el valor media amb pivot central
    int quickselect(vector<double>& llista, int inicial, int final, int index);

    void obtenir_punt_media(Cluster& cluster, vector<vector<double>> coords);

public:
    // Constructora
    kMedians(vector <pair<Punt, int>> pts, int n, int d, int k, AssignacioIni ini, int fin, double var) ;

    // Reassignacio d'un punt a un cluster 
    virtual void reassignar_punt(int punt, int cluster);

    // Recalcul dels centres
    virtual void recalcular_centres();

    // Acutalitzacio dels clusters
    virtual void actualitzar_clusters();
};