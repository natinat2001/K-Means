#include <vector>
#include <cmath>
#include <string>

using namespace std;
using Punt = vector<double>;

Punt diferencia_punts(const Punt& p1, const Punt& p2);

vector<vector<double>> calcular_matriu_covariances(const vector<vector<double>>& vectors, int dim);

double calcular_traca(const vector<vector<double>>& matriu, int dim);

string escriure_matriu (const vector<vector<double>>& matriu, int dim);