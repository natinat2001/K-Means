#include "kMeans.hh"

kMeans::kMeans() {

}

// Constructora
kMeans::kMeans(vector < pair <Punt, int> > pts, int n, int d, int k, AssignacioIni ini, int fin, double var) {

    this->n = n;
    this->d = d;
    this->k = k;
    this->ini = ini;
    this->fin = fin;
    this->var = var;

    this->vpunts = pts;
    for(int i = 0; i < this->n; ++i) {
        this->vpunts[i].second = -1;
    }

    this->vclusters = vector <Cluster> (k);
    for(int i = 0; i < this->k; ++i) {
        this->vclusters[i].centre = Punt(this->d, 0.0);
        this->vclusters[i].suma_d = Punt(this->d, 0.0);
    }
    assignacio_inicial(ini);
}

// Assignacio inicial
void kMeans::assignacio_inicial(AssignacioIni assig) {
    
    srand(time(NULL));                              // per inicialitzar el generador de números pseudoaleatoris

    if(assig == FORGY) {
        for(int i = 0; i < k; ++i) {
            int index = rand() % n;
            vpunts[index].second = i;
            vclusters[i].centre = vpunts[index].first;
            vclusters[i].suma_d = vpunts[index].first;
            vclusters[i].punts.insert(index);
        }
    }

    if(assig == RANDOM) {
        for(int p = 0; p < vpunts.size(); ++p) {
            int cluster = rand() % k;
            vclusters[cluster].punts.insert(p);
            vpunts[p].second = cluster;

            for (int i = 0; i < this->d; i++)
                vclusters[cluster].suma_d[i] += vpunts[p].first[i];
        }
        recalcular_centres();
    }

    if(assig == KMEANSPP) {
        // Seleccionar un punt random
        int index = rand() % n;
        vclusters[0].centre = vpunts[index].first;
        vclusters[0].suma_d = vpunts[index].first;
        vclusters[0].punts.insert(index);
        vpunts[index].second = 0;

        // Mirar per a cada punt la distancia al centre mes proper i fer una distribucio de probabilitat proporcional a aquesta al quadrat
        for(int i = 1; i < this->k; ++i) {
            vector<double> prob(n);
            double total = 0.0;
            for(int p = 0; p < vpunts.size(); ++p) {
                double mindist = distancia_euclidea(vpunts[p].first, vclusters[0].centre);
                for(int j = 1; j < i; ++j) {
                    double dist = distancia_euclidea(vpunts[p].first, vclusters[j].centre);
                    if(dist < mindist)
                        mindist = dist;
                }
                prob[p] = pow(mindist, 2.0);
                total += prob[p];
            }

            for(int p = 0; p < vpunts.size(); ++p)
                prob[p] /= total;

            std::discrete_distribution<int> distr(prob.begin(), prob.end());
            std::random_device rd;
            std::mt19937 generador(rd());

            int num = distr(generador);
        

            Punt aux_centre(this->d);
            Punt aux_suma(this->d);

            for(int dim = 0; dim < this->d; ++dim) {
                aux_centre[dim] = vpunts[num].first[dim];
                aux_suma[dim] = vpunts[num].first[dim];
            }

            vclusters[i].centre = aux_centre;
            vclusters[i].suma_d = aux_suma;
            vclusters[i].punts.insert(num);
        }
    }

    actualitzar_clusters();
}

// Reassignacio d'un punt a un cluster
void kMeans::reassignar_punt(int punt, int cluster) {
    
    int antic = vpunts[punt].second;

    vpunts[punt].second = cluster;
    for(int i = 0; i < this->d; ++i) {
        if(antic != -1)
            vclusters[antic].suma_d[i] -= vpunts[punt].first[i];
        vclusters[cluster].suma_d[i] += vpunts[punt].first[i];
    }
    if(antic != -1)
        vclusters[antic].punts.erase(punt);
    vclusters[cluster].punts.insert(punt);
}

// Recalcul dels centres
void kMeans::recalcular_centres() {
    for (int i = 0; i < k; ++i) {
        for (int dim = 0; dim < this->d; ++dim)
            vclusters[i].centre[dim] = vclusters[i].suma_d[dim]/vclusters[i].punts.size();
    }
}
    
// Acutalitzacio dels clusters
void kMeans::actualitzar_clusters() {
    bool end = false;
    int canvis;
    for(int i = 1; i <= this->fin and not end; ++i) {
        canvis = 0;
        for(int p = 0; p < this->n; ++p) {
             double mindist = distancia_euclidea(vpunts[p].first, vclusters[0].centre);
             int cluster = 0;
              for(int j = 1; j < this->k; ++j) {
                   double dist = distancia_euclidea(vpunts[p].first, vclusters[j].centre);
                if(dist < mindist) {
                    mindist = dist;
                    cluster = j;
                }
            }
            
            if(vpunts[p].second != cluster) {
                reassignar_punt(p,cluster);
                ++canvis;
            }
        }

        recalcular_centres();
        double suma_traces = 0.0;
        for (int j = 0; j < vclusters.size(); ++j) {
            vector<Punt> vdifs;
            for (auto it = vclusters[j].punts.begin(); it != vclusters[j].punts.end(); ++it) {
                Punt vdif = diferencia_punts(vpunts[*it].first, vclusters[j].centre);
                vdifs.push_back(vdif);
            }
            vclusters[j].matriu_cov = calcular_matriu_covariances(vdifs, d);
            suma_traces += calcular_traca(vclusters[j].matriu_cov, d);
        }
        sumes_traces.push_back(suma_traces);
        if((double(canvis) / double(this->n)) <= this->var) end = true;
    }
}


// Retorn de la particio feta
vector <Cluster> kMeans::retornar_particio() {
    return vclusters;
}

// Retorn del vector vpunts
vector < pair <Punt, int> > kMeans::retornar_vpunts() {
    return this->vpunts;
}

// Calcul de la mesura interna 1
double kMeans::calcular_mesura_interna_ratio() {
    double dist_min = INFINITY;             // valor inici min max
    double dist_max = -INFINITY;
    double dist;
    bool empty_clust = false;
    for (int i = 0; i < k and not empty_clust; ++i) {

        if (vclusters[i].punts.size() == 0) empty_clust = true;
        for (int j = i+1; j < k and not empty_clust; ++j) {
            dist = distancia_euclidea(vclusters[i].centre, vclusters[j].centre);
            if (dist < dist_min) dist_min = dist;
            if (dist > dist_max) dist_max = dist;
        }
    }
    if (empty_clust) return -1;
    if (k == 1) return 1;
    return (dist_min/dist_max);
}

// Calcul de la mesura interna 2
double kMeans::calcular_mesura_interna_intra() {
    double suma_k = 0;
    bool empty_clust = false;
    for (int i = 0; i < k and not empty_clust; ++i) {
        double suma_punts = 0;
        set<int>::iterator it1;
        set<int>::iterator it2;
        for (it1 = vclusters[i].punts.begin(); it1 != vclusters[i].punts.end(); ++it1) {
            it2 = ++it1;
            --it1;
            while (it2 != vclusters[i].punts.end()) {
                suma_punts += distancia_euclidea(vpunts[(*it1)].first, vpunts[(*it2)].first);
                ++it2;
            }
        }
        double aux = vclusters[i].punts.size();
        if (aux == 0) empty_clust = true;
        double mitjana_kluster = suma_punts/(aux*(aux-1)/2);
        suma_k += mitjana_kluster;
    }
    if (empty_clust) return -1;
    return (suma_k/k);
}

// Calcul de la mesura interna 3
vector<double> kMeans::obtenir_sumes_traces() {
    return sumes_traces;
}