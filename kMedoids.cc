#include "kMedoids.hh"

kMedoids::kMedoids() {

}

kMedoids::kMedoids(vector <pair<Punt, int>> pts, int n, int d, int k, int fin, double var) {
    this->n = n;
    this->d = d;
    this->k = k;
    this->vpunts = pts;
    this->fin = fin;
    this->var = var;
    vclusters = vector<Cluster>(this->k);

    this->vpunts = pts;
    for(int i = 0; i < this->n; ++i) {
        this->vpunts[i].second = -1;
    }

    this->vclusters = vector <Cluster> (k);
    for(int i = 0; i < this->k; ++i) {
        this->vclusters[i].centre = Punt(this->d, 0.0);
        this->vclusters[i].suma_d = Punt(this->d, 0.0);
    }
    assignacio_inicial();
}

void kMedoids::assignacio_inicial() {
    kMeans::assignacio_inicial(FORGY);
}

void kMedoids::actualitzar_clusters() {
    kMeans::actualitzar_clusters();
}

void kMedoids::reassignar_punt(int punt, int cluster) {
    kMeans::reassignar_punt(punt, cluster);
}

struct ComparePairs {
    bool operator()(const std::pair<Punt, double>& a, const std::pair<Punt, double>& b) {
        return a.second < b.second; 
    }
};


void kMedoids::recalcular_centres() {
   for (int i = 0; i < k; ++i) {
        set<int>::iterator it;
        double min_dist = INFINITY;
        Punt punt_centre = vclusters[i].centre;
        for (it = vclusters[i].punts.begin(); it != vclusters[i].punts.end(); ++it) {
            double suma_dist = 0.0;
            Punt pCandidat = vpunts[*it].first;

            set<int>::iterator it2;
            for (it2 = vclusters[i].punts.begin(); it2 != vclusters[i].punts.end(); ++it2) {
                double dist = distancia_euclidea(pCandidat, vpunts[*it2].first);
                suma_dist += dist;
            }
            if(suma_dist < min_dist) {
                min_dist = suma_dist;
                punt_centre = pCandidat;
            }
        }
        vclusters[i].centre = punt_centre;
    }
}
