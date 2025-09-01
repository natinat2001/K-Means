#include "matrius.hh"

Punt diferencia_punts(const Punt& p1, const Punt& p2) {
    int dim = p1.size();
    Punt diferencia(dim);
    for (int i = 0; i < dim; ++i) {
        diferencia[i] = p1[i] - p2[i];
    }
    return diferencia;
}

vector<vector<double>> calcular_matriu_covariances(const vector<vector<double>>& vectors, int dim) {
    // Inicialització de la matriu
    vector<vector<double>> matriu(dim);
    for (auto it = matriu.begin(); it < matriu.end(); ++it) {
        *it = vector<double>(dim, 0.0);
    }
    // Càlcul de la matriu
    for (auto it = vectors.begin(); it != vectors.end(); ++it) {
        for (int i = 0; i < dim; ++i) {
            matriu[i][i] += pow((*it)[i], 2.0);
        }
        for (int i = 0; i < dim; ++i) {
            for (int j = i + 1; j < dim; ++j) {
                matriu[i][j] += (*it)[i] * (*it)[j];
                matriu[j][i] = matriu[i][j];
            }
        }
    }
    for (int i = 0; i < dim; ++i) {
        for (int j = 0; j < dim; ++j) {
            matriu[i][j] /= dim;
        }
    }
    return matriu;
}

double calcular_traca(const vector<vector<double>>& matriu, int dim) {
    double traca = 0.0;
    for (int i = 0; i < dim; ++i) {
        traca += matriu[i][i];
    }
    return traca;
}

string escriure_matriu(const vector<vector<double>>& matriu, int dim) {
    string sortida;
    for (int j = 0; j < dim; ++j) {
        sortida += '|';
        for (int i = 0; i < dim; ++i) {
            sortida += to_string(matriu[i][j]);
            if (i < dim - 1)
                sortida += '\t';
        }
        sortida += "|\n";
    }
    return sortida;
}