#include "tsp.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <math.h>
#include <iostream>

int n;
vector<vector<double>> dist;

double calculateCost(const vector<int>& tour) {
    double cost = 0.0;
    for(int i = 0; i < tour.size()-1; i++) cost += dist[tour[i]][tour[i+1]];
    return cost;
}

vector <int> escolher3NosAleatorios() {
    vector <int> nodes;
    int a = rand() % n;
    int b, c;
    do {
        b = rand() % n;
    } while (b == a);

    do {
        c = rand() % n;
    } while (c == a || c == b);
    nodes.push_back(a);
    nodes.push_back(b);
    nodes.push_back(c);
    nodes.push_back(a);

    return nodes;
}

vector <int> nosRestantes(const Solution& s) {
    vector <int> CL;
    for (int i=0;i<n;i++) {
        bool already = false;
        // desconsidero o ultimo elemento repetido
        for (int j=0;j<s.tour.size() - 1;j++) {
            if (s.tour[j] == i) {
                already = true;
                break;
            }
        }
        if (!already) CL.push_back(i);
    }
    return CL;
}

void inserirNaSolucao(Solution& s, int node, int pos) {
    s.tour.insert(s.tour.begin() + pos + 1, node);
}

vector <InsertionInfo> calcularCustoInsercao(Solution& s, vector <int>& CL) {
    vector <InsertionInfo> custoInsercao = vector <InsertionInfo> ((s.tour.size() - 1)* CL.size());
    int l = 0;
    for (int a = 0; a < s.tour.size() - 1; a++) {
        int i = s.tour[a];
        int j = s.tour[a+1];
        for (auto k : CL) {
            custoInsercao[l].cost = dist[i][k] + dist[j][k] - dist[i][j];
            custoInsercao[l].inserted = k;
            custoInsercao[l].removed = a;
            l++;
        }
    }
    return custoInsercao;
}

Solution Construcao() {
    Solution s;
    s.tour = escolher3NosAleatorios();
    vector <int> CL = nosRestantes(s);
    while (!CL.empty()) {
        vector <InsertionInfo> custoInsercao = calcularCustoInsercao(s, CL);
        sort(custoInsercao.begin(), custoInsercao.end(),[](const InsertionInfo& a, const InsertionInfo& b) {
         return a.cost < b.cost;
     });
        double alpha = (double) rand() / RAND_MAX;
        int limit = max(1, ((int) ceil(alpha*custoInsercao.size())));
        int selecionado = rand() % limit;
        inserirNaSolucao(s, custoInsercao[selecionado].inserted, custoInsercao[selecionado].removed);
        CL.erase(remove(CL.begin(), CL.end(), custoInsercao[selecionado].inserted), CL.end());
    }
    s.cost = calculateCost(s.tour);
    return s;
}

bool bestImprovementSwap(Solution *s) {
    double bestDelta = 0;
    int best_i = -1, best_j = -1;
    int sz = s->tour.size();
    for(int i = 1; i < sz - 1; i++) {
    int vi = s->tour[i];
    int vi_next = s->tour[i + 1];
    int vi_prev = s->tour[i- 1];
        for(int j = i + 1; j < sz - 1; j++) {
        int vj = s->tour[j];
        int vj_next = s->tour[j + 1];
        int vj_prev = s->tour[j- 1];
        double delta;
      if (j == i+1) {
           delta = - dist[vi_prev][vi] - dist[vi][vj] - dist[vj][vj_next]
            + dist[vi_prev][vj] + dist[vj][vi] + dist[vi][vj_next];}
       else {delta = - dist[vi_prev][vi] - dist[vi][vi_next] + dist[vi_prev][vj] + dist[vj][vi_next]
            - dist[vj_prev][vj] - dist[vj][vj_next] + dist[vj_prev][vi] + dist[vi][vj_next];}
        if (delta < bestDelta) {
            bestDelta = delta;
            best_i = i;
            best_j = j;
        }
    }
}
    if (bestDelta < 0) {
        swap(s->tour[best_i], s->tour[best_j]);
        s->cost += bestDelta;
        return true;
    }
    return false;
}

bool bestImprovement20pt(Solution *s) {
    double bestDelta = 0;
    int best_i = -1, best_j = -1;
    int sz = s->tour.size();

    for (int i = 0; i<sz-3;i++) {
        int a = s->tour[i];
        int b = s->tour[i+1];
        for (int j = i+2; j<sz-1;j++) {
            int c = s->tour[j];
            int d = s->tour[j+1];
            double delta = -dist[a][b] - dist[c][d] + dist[a][c] + dist[b][d];
            if (delta < bestDelta) {
                bestDelta = delta;
                best_i = i;
                best_j = j;
            }
        }
    }
    if (bestDelta < 0) {
        reverse(s->tour.begin() + best_i + 1, s->tour.begin() + best_j + 1);
        s->cost += bestDelta;
        return true;
    }
    return false; // nenhuma melhoria
}

bool bestImprovement0r0pt(Solution *s, int blocksize) {
    double bestDelta = 0;
    int best_i = -1, best_j = -1;
    int sz = s->tour.size();

    for (int i = 1; i<=sz-blocksize-2;i++) {
        int before = s->tour[i-1]; //antes do bloco
        int X = s->tour[i]; //comeco
        int Y = s->tour[i+blocksize-1]; //fim
        int after = s->tour[i+blocksize]; //dps do bloco
        for (int j = 0;j<sz-1;j++) {
            if (j>=i-1 && j<= i+blocksize-1) continue;
            int insert_after = s->tour[j];
            int insert_next = s->tour[j+1];
            double delta = -dist[before][X] - dist[Y][after] - dist[insert_after][insert_next] +
            dist[before][after] + dist[insert_after][X] + dist[Y][insert_next];
            if (delta < bestDelta) {
                bestDelta = delta;
                best_i = i;
                best_j = j;
            }
        }
    }
    if (bestDelta < 0) {
            vector<int> block(s->tour.begin() + best_i, s->tour.begin() + best_i + blocksize);

            s->tour.erase(s->tour.begin() + best_i, s->tour.begin() + best_i + blocksize);

            if (best_j > best_i) best_j -= blocksize;

            s->tour.insert(s->tour.begin() + best_j + 1,block.begin(),block.end());

            s->cost += bestDelta;
            return true; //parada imediata
    }
    return false; //nenhuma melhoria
}

void BuscaLocal(Solution *s) {
    vector <int> NL = {1, 2, 3, 4, 5};
    bool improved = false;
    while (NL.empty() == false) {
        int n = rand() % NL.size();
        switch(NL[n]) {
             case 1:
                improved = bestImprovementSwap(s);
                break;
            case 2:
                improved = bestImprovement20pt(s);
                break;
            case 3:
                improved = bestImprovement0r0pt(s, 1);
                break;
            case 4:
                improved = bestImprovement0r0pt(s, 2);
                break;
            case 5:
                improved = bestImprovement0r0pt(s, 3);
                break;
        }
        if (improved) NL = {1, 2, 3, 4, 5};
        else NL.erase(NL.begin() + n);
    }
}

Solution Perturbacao(Solution s) {
    int sz = s.tour.size() - 1;
    int maxSize = max(2, sz/10);

    int size1 = 2 + rand() % (maxSize-1);
    int size2 = 2 + rand() % (maxSize-1);

    int i, j;

    while (true) {
        i = 1 + rand() % (sz - size1);
        j = 1 + rand() % (sz - size2);
        if (i + size1 < j || j+size2<i) break;
        }
        if (j<i) {
            swap(i,j);
            swap(size1,size2);
        }
        vector <int> block1(s.tour.begin() + i, s.tour.begin() + i + size1);
        vector <int> block2(s.tour.begin() + j, s.tour.begin() + j + size2);

        s.tour.erase(s.tour.begin() + j, s.tour.begin() + j + size2);
        s.tour.erase(s.tour.begin() + i, s.tour.begin() + i + size1);

        s.tour.insert(s.tour.begin() + i, block2.begin(), block2.end());
        s.tour.insert(s.tour.begin() + j - size1 + size2, block1.begin(), block1.end());

        s.cost = calculateCost(s.tour);
        return s;
    }

Solution ILS(int maxIter, int maxIterIls) {
    Solution bestOfAll;
    bestOfAll.cost = INFINITY;
    for (int i=0;i<maxIter;i++) {
        Solution s = Construcao();
        Solution best = s;
        int iterIls = 0;
        while (iterIls <= maxIterIls) {
            BuscaLocal(&s);
            if (s.cost < best.cost) {
                best = s;
                iterIls = 0;
            }
            s = Perturbacao(best);
            iterIls++;
        }
        if (best.cost < bestOfAll.cost) bestOfAll = best;
        cout << "iteracao " << i+1 << "melhor custo: " << bestOfAll.cost << endl;
    }

    return bestOfAll;
    }
