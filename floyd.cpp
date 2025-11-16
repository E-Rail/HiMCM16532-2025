#include "prim.cpp"
double min_dis[maxn][maxn];
void floyd(const int nodes) {
    for (int k = 1; k <= nodes; k++) {
        for (int i = 1; i <= nodes; i++) {
            for (int j = 1; j <= nodes; j++) {
                if (min_dis[i][j] > min_dis[i][k] + min_dis[k][j]) {
                    min_dis[i][j] = min_dis[i][k] + min_dis[k][j];
                }
            }
        }
    }
}