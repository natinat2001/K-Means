#include "kMedians.hh"

kMedians::kMedians(vector <pair<Punt, int>> pts, int n, int d, int k, AssignacioIni ini, int fin, double var) {
    this->n = n;
    this->d = d;
    this->k = k;
    this->vpunts = pts;
    this->fin = fin;
    this->ini = ini;
    this->var = var;
    vclusters = vector<Cluster>(this->k);

    for(int i = 0; i < this->k; ++i) {
        this->vclusters[i].centre = Punt(this->d, 0.0);
        this->vclusters[i].suma_d = Punt(this->d, 0.0);
    }

    for(int i = 0; i < this->n; ++i) {
        this->vpunts[i].second = -1;
    }
    
    kMeans::assignacio_inicial(ini);
}

int particio(vector<double>& llista, int inicial, int final, int pivot) {
    swap(llista[pivot], llista[final - 1]);
    int index = inicial;
    for (int i = inicial; i < final; ++i) {
        if (llista[i] < llista[pivot]) {
            swap(llista[index],  llista[i]);
            ++index;
        }
    }
    swap(llista[final - 1], llista[index]);
    return index;
}

int kMedians::quickselect(vector<double>& llista, int inicial, int final, int index) {
    if (inicial >= final)
        return inicial;
    int pivot = particio(llista, inicial, final, index);
    if (index == pivot)
        return pivot;
    else if (index < pivot)
        return quickselect(llista, inicial, pivot - 1, index);
    else
        return quickselect(llista, pivot + 1, final, index);
}

void kMedians::obtenir_punt_media(Cluster& cluster, vector <vector<double>> coords) {
    Punt mediana = Punt(d);
    for (int i = 0; i < d; ++i) {
        int mediana_pos = quickselect(coords[i], 0, coords[i].size(), coords[i].size() / 2);
        mediana[i] = coords[i][mediana_pos];
    }
    cluster.centre = mediana;
}

void kMedians::actualitzar_clusters() {
    kMeans::actualitzar_clusters();
}

void kMedians::reassignar_punt(int punt, int cluster) {
    kMeans::reassignar_punt(punt, cluster);
}

void kMedians::recalcular_centres() {
    for (auto & cluster : vclusters) {
        vector<vector<double>> coordenades = vector<vector<double>>(d);
        for (int punt : cluster.punts) {
            for (int i = 0; i < d; ++i) {
                coordenades[i].push_back(vpunts[punt].first[i]);
            }
        }
        obtenir_punt_media(cluster, coordenades);
    }
}

