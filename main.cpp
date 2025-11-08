#include <iostream>
#include <random>
#include "prim.cpp"
using namespace std;
constexpr double eps = 1e-8;
double map[maxn][maxn];
int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    int n, seed;
    double v0;
    scanf("%d%lf%d", &n, &v0, &seed);
    srand(seed);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            scanf("%lf", &map[i][j]);
        }
    }
    printf("Array Cut in Half: (3 s.f.)\n", n);
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (i == 1 && j == n) continue;
            double VolumeProportion = rand() / 1e9;
            double ImpedeValue;
            if (VolumeProportion < 0.3) ImpedeValue = 0;
            else if (VolumeProportion < 0.7) ImpedeValue = 0.5;
            else if (VolumeProportion < 0.9) ImpedeValue = 0.8;
            else ImpedeValue = 0.999;
            double AshDensity = rand() / 1e9;
            double visibility = 50 * exp(-1.5 * pow(AshDensity, 0.7));
            double VisibilityReduction;
            if (visibility > 10) VisibilityReduction = 0;
            else if (visibility > 5) VisibilityReduction = 0.5;
            else if (visibility > 2) VisibilityReduction = 0.8;
            else if (visibility > 1) VisibilityReduction = 0.9;
            else VisibilityReduction = 0.999;
            double time = map[i][j] / (v0 * (1 - ImpedeValue) * (1 - VisibilityReduction));
            e[i].emplace_back(0, j, time);
            e[j].emplace_back(0, i, time);
            printf("%.3lf ", time);
        }
        printf("\n");
    }
    const double ans = prim(n);
    if (abs(ans + 1) <= eps) printf("No total evacuation answer!\n");
    else printf("Total evacuation time: %.3lfs (3 s.f.)\n", ans);
    return 0;
}