#include <iostream>
#include <vector>
#include <set>
#include <string>
#include <time.h>
#include <stdlib.h>
#include <cmath>
#include <random>
#include <queue>
#include "matrius.hh"
using namespace std;

using Punt = vector <double>;           // ED que representa un punt d-dimensional
typedef enum{RANDOM, FORGY, KMEANSPP} AssignacioIni;

struct Cluster {                        // ED que representa un cluster
    set<int> punts;
    Punt centre;
    Punt suma_d;
    vector<vector<double>> matriu_cov;
};

class kMeans {

    // ------------------------------------------------------------------------------------------------------------------- //
    //                                                       ATRIBUTS                                                      //
    // ------------------------------------------------------------------------------------------------------------------- //
protected:
    int n;              // numero d'elements
    int d;              // dimensionalitat
    int k;              // numero de clusters
    AssignacioIni ini;  // indica la variacio de l'algorisme en relacio a l'estat inicial: "random" / "forgy"
    int fin;            // iteracions maximes
    double var;         // variabilitat maxima

    vector < pair <Punt, int> > vpunts;     // vector que conte tots els punts i el cluster al que pertanyen
    vector <Cluster> vclusters;             // vector que conte tots els clusters
    vector <double> sumes_traces;           // vector amb les sumes de les traces de les matrius de covariança dels clusters


    // ------------------------------------------------------------------------------------------------------------------- //
    //                                                      METODES                                                        //
    // ------------------------------------------------------------------------------------------------------------------- //

public:

    // El constructor buit es simplement per tal que l'herencia funcioni correctament
    kMeans();

    // Constructora
    kMeans(vector < pair <Punt, int> > pts, int n, int d, int k, AssignacioIni ini, int fin, double var);

    // Assignacio inicial
    void assignacio_inicial(AssignacioIni assig);

    // Calcul distancia euclidea
    inline double distancia_euclidea(const Punt& punt1, const Punt& punt2) const {
        double distancia = 0.0;
        for (int i = 0; i < d; ++i) {
            distancia += pow(punt1[i] - punt2[i], 2.0);
        }
        return distancia;
    }

    // Reassignacio d'un punt a un cluster 
    virtual void reassignar_punt(int punt, int cluster);

    // Recalcul dels centres
    virtual void recalcular_centres();

    // Acutalitzacio dels clusters
    virtual void actualitzar_clusters();

    // Retorn de la particio feta
    vector <Cluster> retornar_particio();

    // Retorn del vector vpunts
    vector < pair <Punt, int> > retornar_vpunts();

    // Calcul de les mesures internes
    double calcular_mesura_interna_ratio();

    double calcular_mesura_interna_intra();
    
    vector<double> obtenir_sumes_traces();
};
