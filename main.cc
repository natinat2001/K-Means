#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <fcntl.h>
#include <unistd.h>
#include <cstdlib>
#include <cstdio>
#include <cmath>
#include <cstring>
#include <chrono>
#ifdef KMEANS
#include "kMeans.hh"
#endif
#ifdef KMEDIANS
#include "kMedians.hh"
#endif
#ifdef KMEDOIDS
#include "kMedoids.hh"
#endif
using namespace std;

using P = vector<double>;
using VP = vector<pair <P, int>>;
using VI = vector<int>;

void usage()
{
    cout << "USAGE:" << endl << endl;
#ifdef KMEDOIDS
    cout << "   ./kMedoids ds out fi var" << endl << endl;
#else
    cout << "   ./kMeans ds out fi var ini" << endl << endl;
#endif
    cout << " ds   = número de dataset." << endl;
    cout << " out  = nom del fitxer de sortida de dades." << endl;
    cout << " fi   = número màxim d'iteracions" << endl;
    cout << " var   = variabilitat màxima. Valor entre 0 i 1." << endl;
#ifndef KMEDOIDS
    cout << " ini  = centroides inicials. Opcions: random, forgy, k++" << endl;
#endif
}

int main(int argc, char *argv[])
{
#ifndef KMEDOIDS
    if (argc < 6) usage();
#else
    if (argc < 5) usage();
#endif
    else {

// ........................................................................................................... //
// ............................................LECTURA DEL READ-ME............................................ //
// ........................................................................................................... //
        bool te_k = true;
        int dades[4];
        int pos[4] = {26, 29, 25, 11};
        char buff[256];

        char rdts[30];
        sprintf(rdts, "./DATA/README-Dataset%c.txt", argv[1][0]);
        int rm = open(rdts, O_RDWR);

        char next;
        for (int i = 0; i < 4; ++i) {
            lseek(rm, pos[i], SEEK_CUR);

            int j = 0;
            while (read(rm, &next, 1) && next != '\n') {
                if (next == ',') next = '.';
                buff[j++] = next;
            }
            buff[j] = '\0';

            if (i == 2 and buff[0] == '?') {
                te_k = false;
            }
            

            if (i == 3 and buff[0] == 'S') dades[i] = 1;
            else if (i == 3) dades[i] = 0;
            else dades[i] = atoi(buff);
        }

        close(rm);

// ........................................................................................................... //
// ..............................................LECTURA DEL CSV.............................................. //
// ........................................................................................................... //

        VP llista_p(dades[0], pair <P,int>(P(dades[1]), 0));
        VI etiquetes(dades[0]);
        P maxs(dades[1], -INFINITY);
        P mins(dades[1], INFINITY);

        char dts[30];
        sprintf(dts, "./DATA/Dataset%c.csv", argv[1][0]);
        int ds = open(dts, O_RDWR);

        P punt(dades[1]);

        double dato;
        for (int k = 0; k < dades[0]; k++) {
            for (int i = 0; i < dades[1]; i++) {
                int j = 0;
                while (read(ds, &next, 1) && next != '\n' && next != ';')
                    buff[j++] = next;
                buff[j] = '\0';
                dato = atof(buff);
                punt[i] = dato;
                if (dato > maxs[i]) maxs[i] = dato;
                if (dato < mins[i]) mins[i] = dato;
            }

            llista_p[k].first = punt;

            if (dades[3]) {
                int j = 0;
                while (read(ds, &next, 1) && next != '\n' && next != ';')
                    buff[j++] = next;
                buff[j] = '\0';
                etiquetes[k] = atoi(buff);
            }
        }

        for (int i = 0; i < dades[0]; i++) {
            for (int j = 0; j < dades[1]; j++) {
                if (maxs[j] != mins[j]) 
                    llista_p[i].first[j] = ((llista_p[i].first[j] - mins[j]) / (maxs[j] - mins[j]))*100;
                else llista_p[i].first[j] = 0;
            }
        }

        close(ds);
#ifndef KMEDOIDS
        string argAssigIni = string(argv[5]);
        AssignacioIni assigIni;
        if (argAssigIni == "random")
            assigIni = RANDOM;
        else if (argAssigIni == "forgy")
            assigIni = FORGY;
        else if (argAssigIni == "k++") {
            assigIni = KMEANSPP;
        }
#endif
        kMeans kM;
        double t0, t1;

        // Calcul de la k-optima
        if (not te_k) {                 
            string sortidak;
            sortidak += "k = 1\n";
            int kOpt = -1;

            double diferenciaIntraAnt, diferenciaRatioAnt, diferenciaTracesAnt;
            diferenciaIntraAnt = diferenciaRatioAnt = diferenciaTracesAnt = 1;
            t0 = clock();

#ifdef KMEANS
                kM = kMeans(llista_p, dades[0], dades[1], 1, assigIni, atof(argv[3]), atof(argv[4]));
#endif
#ifdef KMEDIANS
                kM = kMedians(llista_p, dades[0], dades[1], 1, assigIni, atof(argv[3]), atof(argv[4]));
#endif
#ifdef KMEDOIDS
                kM = kMedoids(llista_p, dades[0], dades[1], 1, atof(argv[3]), atof(argv[4]));
#endif

            t1 = clock();
            double mIntraAnt = kM.calcular_mesura_interna_intra();
            double mRatioAnt = kM.calcular_mesura_interna_ratio();
            vector<double> traces = kM.obtenir_sumes_traces();
            double mTracesAnt = traces[traces.size() - 1];

            sortidak += string("Mesura interna 1 (ratio): ") += to_string(mRatioAnt);
            sortidak += "\n";
            sortidak += string("Mesura interna 2 (intra): ") += to_string(mIntraAnt);
            sortidak += "\n";
            sortidak += string("Mesura interna 3 (traces): ") += to_string(mTracesAnt);
            sortidak += "\n";
            sortidak += string("Temps d'execució: ") += to_string(double(t1-t0)/CLOCKS_PER_SEC);
            sortidak += "\n";

            for (int k = 2; k <= 10; ++k) {
                t0 = clock();
#ifdef KMEANS
                kM = kMeans(llista_p, dades[0], dades[1], k, assigIni, atof(argv[3]), atof(argv[4]));
#endif
#ifdef KMEDIANS
                kM = kMedians(llista_p, dades[0], dades[1], k, assigIni, atof(argv[3]), atof(argv[4]));
#endif
#ifdef KMEDOIDS
                kM = kMedoids(llista_p, dades[0], dades[1], k, atof(argv[3]), atof(argv[4]));
#endif
                t1 = clock();

                double mIntra = kM.calcular_mesura_interna_intra();
                double mRatio = kM.calcular_mesura_interna_ratio();
                vector<double> traces = kM.obtenir_sumes_traces();
                double mTraces = traces[traces.size() - 1];
                if (mIntra == -1) {
                    k--;
                }
                else {
                    sortidak += string("k = ") += to_string(k) += "\n";
                    sortidak += string("Mesura interna 1 (ratio): ") += to_string(mRatio);
                    sortidak += "\n";
                    sortidak += string("Mesura interna 2 (intra): ") += to_string(mIntra);
                    sortidak += "\n";
                    sortidak += string("Mesura interna 3 (traces): ") += to_string(mTraces);
                    sortidak += "\n";
                    sortidak += string("Temps d'execució: ") += to_string(double(t1-t0)/CLOCKS_PER_SEC);
                    sortidak += "\n";
                

                    double diferenciaIntra = mIntraAnt - mIntra;
                    double diferenciaRatio = mRatioAnt - mRatio;
                    double diferenciaTraces = mTracesAnt - mTraces;

                    if (diferenciaTracesAnt > diferenciaTraces*1.5)
                                if (kOpt == -1) kOpt = k;

                    mRatioAnt = mRatio;
                    mTracesAnt = mTraces;
                    mIntraAnt = mIntra;

                    diferenciaIntraAnt = diferenciaIntra;
                    diferenciaRatioAnt = diferenciaRatio;
                    diferenciaTracesAnt = diferenciaTraces; 
                }
            
            }
            cout << sortidak;
            cout << "La k optima per al dataset " << argv[1] << " es: " << kOpt << endl << endl;
            dades[2] = kOpt;

            cout << "Dades de l'execucio amb k=" << kOpt << ":" << endl;
        }

    int count = 0;
    if (dades[2] != -1) {

do {
            ++count;
            // Crida a la constructora de kMeans amb tots els parametres i mesura del temps d'execucio
            t0 = clock();                      
#ifdef KMEANS
                kM = kMeans(llista_p, dades[0], dades[1], dades[2], assigIni, atoi(argv[3]), atof(argv[4]));
#endif
#ifdef KMEDIANS
                 kM = kMedians(llista_p, dades[0], dades[1], dades[2], assigIni, atoi(argv[3]), atof(argv[4]));
#endif
#ifdef KMEDOIDS
                kM = kMedoids(llista_p, dades[0], dades[1], dades[2], atoi(argv[3]), atof(argv[4]));
#endif

            t1 = clock();
} while (kM.calcular_mesura_interna_ratio() == -1);
    }

        string sortidaM;
        string sortida;
        double time = (double(t1-t0)/CLOCKS_PER_SEC);
        vector <Cluster> vclusters = kM.retornar_particio();            // crida a kMeans::retornar_particio()

        sortidaM += string("Mesura interna 1 (ratio): ") += to_string(kM.calcular_mesura_interna_ratio()) += "\n";
        sortidaM += string("Mesura interna 2 (intra): ") += to_string(kM.calcular_mesura_interna_intra()) += "\n";
        vector<double> traces = kM.obtenir_sumes_traces();
        double mTraces = traces[traces.size() - 1];
        sortidaM += string("Mesura interna 3 (traces): ") += to_string(mTraces) += string("\n");

        // Calcul de la mesura externa
        llista_p = kM.retornar_vpunts();

        long long int encerts, totals;
        encerts = totals = 0.0;

        if(dades[3]) {
            for(int i = 0; i < dades[0]; ++i) {
                for(int j = i+1; j < dades[0]; ++j) {
                    if ((llista_p[i].second == llista_p[j].second) == (etiquetes[i] == etiquetes[j]))
                        ++encerts;
                    ++totals;
                }
            }

            double total = double((encerts)*100.0 / (totals));
            sortida += to_string(total) += "\n";
            sortidaM += string("Mesura externa (Rand index): ") += to_string(total) += string("\n");
        }
        else {
            sortidaM += string("Mesura externa (Rand index): -1\n");
        }

        sortidaM += string("Temps d'execucio: ") += to_string(time) += string("\n");
        sortidaM += string("Execucions repetides: ") += to_string(count) += string("\n\n");
        sortidaM += "-----------------------------------------------------------\n\n";

        // Calcul de la matriu de covariances del dataset amb dades normalitzades
        vector<Punt> punts(llista_p.size());
        Punt centre_dataset(dades[1]);
        for (auto & i : llista_p) {
            for (int j = 0; j < dades[1]; ++j) {
                centre_dataset[j] += i.first[j];
            }
        }
        for (int j = 0; j < dades[1]; ++j) {
            centre_dataset[j] /= double(llista_p.size());
        }
        for (int i = 0; i < llista_p.size(); ++i) {
            punts[i] = diferencia_punts(llista_p[i].first, centre_dataset);
        }
        vector<Punt> cov_dataset = calcular_matriu_covariances(punts, dades[1]);
        sortida += string("Matriu de covariances del dataset (dades normalitzades): \n");
        sortida += escriure_matriu(cov_dataset, dades[1]);
        sortida += '\n';

        // Desnormalitzacio de centres i llista_p
        for (int j = 0; j < dades[1]; ++j) {
            double maxmin = maxs[j] - mins[j];
            for (int i = 0; i < dades[2]; ++i) {
                double dada = vclusters[i].centre[j];
                dada *= maxmin/100.0;
                dada += mins[j];
                vclusters[i].centre[j] = dada;
            }

            for (int i = 0; i < dades[0]; ++i) {
                double dada2 = llista_p[i].first[j];
                dada2 *= maxmin/100.0;
                dada2 += mins[j];
                llista_p[i].first[j] = dada2;
            }
        }

        for (int i = 0; i < dades[2]; ++i) {

            sortida += "Cluster: ";
            sortida += to_string(i);
            sortida += " \n";
            sortida += "Centre: (";

            sortidaM += "Cluster: ";
            sortidaM += to_string(i);
            sortidaM += " \n";
            sortidaM += "Centre: (";

            // Recorregut sobre les dimensions del punt que es Centre del kluster i
            for (int j = 0; j < dades[1]; ++j) {
                
                sortida += to_string(vclusters[i].centre[j]);
                sortidaM += to_string(vclusters[i].centre[j]); 
                
                if (j != dades[1]-1) {              // != ultima dimensio
                    sortida += ", ";
                    sortidaM += ", ";
                }
                else {
                    sortida += ")";
                    sortidaM += ")";
                }
            }
            sortida += "\n";
            sortidaM += "\n";

            sortida += "Punts del Cluster: ";
            sortida += to_string(vclusters[i].punts.size());
            sortida += "\n";

            sortidaM += "Punts del Cluster: ";
            sortidaM += to_string(vclusters[i].punts.size());
            sortidaM += "\n";

            // Impressio del vector de punts
            set<int>::iterator it;
            for (it = vclusters[i].punts.begin(); it != vclusters[i].punts.end(); ++it) {
                for (int dim = 0; dim < dades[1]; ++dim) {
                    sortida += "(";
                    sortida += to_string(llista_p[(*it)].first[dim]);

                    sortidaM += "(";
                    sortidaM += to_string(llista_p[(*it)].first[dim]);

                    if (dim != dades[1]-1) {
                        sortida += "), ";
                        sortidaM += "), ";
                    } 
                    else {
                        sortida += ")";
                        sortidaM += ")";
                    }
                }
                sortida += "\n";
                sortidaM += "\n";

            }
            sortida += string("\nMatriu de covariances del kluster ") += to_string(i) += string(":\n");
            sortida += escriure_matriu(vclusters[i].matriu_cov, dades[1]);

            sortida += "----------------- Aquí acaba la informació del kluster ";
            sortida += std::to_string(i);
            sortida += " -----------------\n\n";

            sortidaM += "----------------- Aquí acaba la informació del kluster ";
            sortidaM += std::to_string(i);
            sortidaM += " -----------------\n\n";
        }

        sortida += "Seqüència de sumes de les traces: [";
        for (double suma: kM.obtenir_sumes_traces()) {
            sortida += to_string(suma);
            sortida += ',';
        }
        sortida += "]\n";
        sortida += string("Puntuació de la partició (mesura 1): ") += to_string(kM.calcular_mesura_interna_ratio()) += "\n";
        sortida += string("Puntuació de la partició (mesura 2): ") += to_string(kM.calcular_mesura_interna_intra()) += "\n";

        ofstream out(argv[2]);
        out << sortida;
        cout << sortidaM;
        
        out.close();

        cout << "Dades de clusterització escrites al fitxer " << argv[2] << endl;
    }
    
}
