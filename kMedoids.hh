#include "kMeans.hh"

class kMedoids : public kMeans {

private:

    kMedoids();

protected:
    // Assignacio inicial
    void assignacio_inicial();

public:
    // Constructora
    kMedoids(vector < pair <Punt, int> > pts, int n, int d, int k, int fin, double var);

    // Reassignacio d'un punt a un cluster
    virtual void reassignar_punt(int punt, int cluster);

    // Recalcul dels centres
    virtual void recalcular_centres();

    // Acutalitzacio dels clusters
    virtual void actualitzar_clusters();
};
