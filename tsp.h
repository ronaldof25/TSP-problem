#ifndef TSP_H
#define TSP_H
#include <vector>

using namespace std;

struct Solution {
    vector<int> tour;
    double cost;
};

struct InsertionInfo {
    int inserted;
    int removed;
    double cost;
};

extern int n;
extern vector<vector<double>> dist;

double calculateCost(const vector<int>& tour);
Solution Construcao();
void BuscaLocal(Solution *s);
Solution ILS(int maxIter, int maxIterIls);


#endif
