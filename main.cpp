#include <iostream>
#include <random>
#include "bricks.cpp"
constexpr double eps = 1e-8;
double pi = 3.14159265358979323846;
double map[maxn][maxn];
int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    int n, m, seed;
    double v0, t0;
    scanf("%d%d%lf%lf%d", &n, &m, &v0, &t0, &seed);
    srand(seed);
    for (int i = 1; i <= n; i++) {
        printf("Index %d: ", i);
        const double AshDensity = rand() / 1e9;
        printf("AshDensity: %.3lf ", AshDensity);
        const double visibility = 50 * exp(-1.5 * pow(AshDensity, 0.7));
        printf("Visibility: %.3lf ", visibility);
        double VisibilityReduction;
        if (visibility > 10) VisibilityReduction = 0;
        else if (visibility > 5) VisibilityReduction = 0.5;
        else if (visibility > 2) VisibilityReduction = 0.8;
        else if (visibility > 1) VisibilityReduction = 0.9;
        else VisibilityReduction = 0.999;
        printf("VisibilityReduction: %.3lf \n", VisibilityReduction);
        SearchTime[i] = 20 / (sqrt(3) * visibility * (1 - VisibilityReduction) + (pi / 3) * visibility * visibility) + 2;
        const double RescueEfficiency = exp(-2.2 * pow(AshDensity, 0.8));
        printf("RescueEfficiency: %.3lf ", RescueEfficiency);
        for (int j = 1; j <= rand() % 20; j++) {
            constexpr double PeopleEfficiency[] = {0.5, 0.8, 0.999};
            RescueTime[i] += t0 * (1 + RescueEfficiency) * (1 + PeopleEfficiency[rand() % 4]);
        }
        printf("SearchTime: %.3lf RescueTime: %.3lf\n", SearchTime[i], RescueTime[i]);
    }
    printf("\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            scanf("%lf", &map[i][j]);
        }
    }
    printf("Array Cut in Half: (3 s.f.)\n");
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (i == 1 && j == n) continue;
            printf("Index %d, %d: \n", i, j);
            const double VolumeProportion = rand() / 1e9;
            printf("VolumeProportion: %.3lf ", VolumeProportion);
            double ImpedeValue;
            if (VolumeProportion < 0.3) ImpedeValue = 0;
            else if (VolumeProportion < 0.7) ImpedeValue = 0.5;
            else if (VolumeProportion < 0.9) ImpedeValue = 0.8;
            else ImpedeValue = 0.999;
            printf("ImpedeValue: %.3lf ", ImpedeValue);
            const double AshDensity = rand() / 1e9;
            printf("AshDensity: %.3lf ", AshDensity);
            const double visibility = 50 * exp(-1.5 * pow(AshDensity, 0.7));
            printf("Visibility: %.3lf ", visibility);
            double VisibilityReduction;
            if (visibility > 10) VisibilityReduction = 0;
            else if (visibility > 5) VisibilityReduction = 0.5;
            else if (visibility > 2) VisibilityReduction = 0.8;
            else if (visibility > 1) VisibilityReduction = 0.9;
            else VisibilityReduction = 0.999;
            printf("VisibilityReduction: %.3lf ", VisibilityReduction);
            double time = map[i][j] / (v0 * (1 - ImpedeValue) * (1 - VisibilityReduction));
            e[i].emplace_back(0, j, time);
            e[j].emplace_back(0, i, time);
            printf("Time: %.3lf\n", time);
        }
    }
    const double ans = prim(n);
    if (abs(ans + 1) <= eps) printf("No total evacuation answer!\n");
    else {
        printf("Total evacuation time: %.3lfs (3 s.f.)\n", ans);
        cut_graph(n, m);
    }
    return 0;
}