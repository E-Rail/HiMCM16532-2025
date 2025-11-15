#include <iostream>
#include <random>
#include "bricks.cpp"
constexpr double eps = 1e-8;
constexpr double pi = 3.14159265358979323846;
double map[maxn][maxn];
double NodeAshDensity[maxn];
double NodeVisibility[maxn];
double NodeVisibilityReduction[maxn];
double NodeSearchTime[maxn];
double NodeRescueEfficiency[maxn];
double NodeRescueTime[maxn];
double EdgeVolumeProportion[maxn][maxn];
double EdgeImpedeValue[maxn][maxn];
double EdgeAshDensity[maxn][maxn];
double EdgeVisibility[maxn][maxn];
double EdgeVisibilityReduction[maxn][maxn];
double EdgeTime[maxn][maxn];
int main() {
    freopen("input.txt", "r", stdin);
    int n, m, seed;
    double v0, t0;
    scanf("%d%d%lf%lf%d", &n, &m, &v0, &t0, &seed);
    srand(seed);
    freopen("./Data/NodeAshDensity.csv", "w", stdout);
    for (int i = 1; i <= n; i++) {
        NodeAshDensity[i] = rand() / 1e9;
        printf("%.3lf,", NodeAshDensity[i]);
    }
    freopen("./Data/NodeVisibility.csv", "w", stdout);
    for (int i = 1; i <= n; i++) {
        NodeVisibility[i] = 50 * exp(-1.5 * pow(NodeAshDensity[i], 0.7));
        printf("%.3lf,", NodeVisibility[i]);
    }
    freopen("./Data/NodeVisibilityReduction.csv", "w", stdout);
    for (int i = 1; i <= n; i++) {
        if (NodeVisibility[i] > 10) NodeVisibilityReduction[i] = 0;
        else if (NodeVisibility[i] > 5) NodeVisibilityReduction[i] = 0.5;
        else if (NodeVisibility[i] > 2) NodeVisibilityReduction[i] = 0.8;
        else if (NodeVisibility[i] > 1) NodeVisibilityReduction[i] = 0.9;
        else NodeVisibilityReduction[i] = 0.999;
        printf("%.3lf,", NodeVisibility[i]);
    }
    freopen("./Data/NodeSearchTime.csv", "w", stdout);
    for (int i = 1; i <= n; i++) {
        NodeSearchTime[i] = 20 / (sqrt(3) * NodeVisibility[i] * (1 - NodeVisibilityReduction[i]) + (pi / 3) * NodeVisibility[i] * NodeVisibility[i]) + 2;
        printf("%.3lf,", NodeSearchTime[i]);
    }
    freopen("./Data/NodeRescueEfficiency.csv", "w", stdout);
    for (int i = 1; i <= n; i++) {
        NodeRescueEfficiency[i] = exp(-2.2 * pow(NodeAshDensity[i], 0.8));
        printf("%.3lf,", NodeRescueEfficiency[i]);
    }
    freopen("./Data/NodeRescueTime.csv", "w", stdout);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= rand() % 20; j++) {
            constexpr double PeopleEfficiency[] = {0.5, 0.8, 0.999};
            RescueTime[i] += t0  * (1 + PeopleEfficiency[rand() % 4]) / (1 + NodeRescueEfficiency[i]);
        }
        printf("%.3lf,", RescueTime[i]);
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            scanf("%lf", &map[i][j]);
        }
    }
    freopen("./Data/EdgeVolumeProportion.csv", "w", stdout);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == 1 && j == n || i == n && j == 1) printf("inf,");
            else if (i == j) printf("0,");
            else if (j < i) printf("%.3lf,", EdgeVolumeProportion[j][i]);
            else {
                EdgeVolumeProportion[i][j] = rand() / 1e9;
                printf("%.3lf,", EdgeVolumeProportion[i][j]);
            }
        }
        printf("\n");
    }
    freopen("./Data/EdgeImpedeValue.csv", "w", stdout);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == 1 && j == n || i == n && j == 1) printf("inf,");
            else if (i == j) printf("0,");
            else if (j < i) printf("%.3lf,", EdgeImpedeValue[j][i]);
            else {
                if (EdgeVolumeProportion[i][j] < 0.3) EdgeImpedeValue[i][j] = 0;
                else if (EdgeVolumeProportion[i][j] < 0.7) EdgeImpedeValue[i][j] = 0.5;
                else if (EdgeVolumeProportion[i][j] < 0.9) EdgeImpedeValue[i][j] = 0.8;
                else EdgeImpedeValue[i][j] = 0.999;
                printf("%.3lf,", EdgeImpedeValue[i][j]);
            }
        }
        printf("\n");
    }
    freopen("./Data/EdgeAshDensity.csv", "w", stdout);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == 1 && j == n || i == n && j == 1) printf("inf,");
            else if (i == j) printf("0,");
            else if (j < i) printf("%.3lf,", EdgeAshDensity[j][i]);
            else {
                EdgeAshDensity[i][j] = rand() / 1e9;
                printf("%.3lf,", EdgeAshDensity[i][j]);
            }
        }
        printf("\n");
    }
    freopen("./Data/EdgeVisibility.csv", "w", stdout);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == 1 && j == n || i == n && j == 1) printf("inf,");
            else if (i == j) printf("0,");
            else if (j < i) printf("%.3lf,", EdgeVisibility[j][i]);
            else {
                EdgeVisibility[i][j] = 50 * exp(-1.5 * pow(EdgeAshDensity[i][j], 0.7));
                printf("%.3lf,", EdgeVisibility[i][j]);
            }
        }
        printf("\n");
    }
    freopen("./Data/EdgeVisibilityReduction.csv", "w", stdout);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == 1 && j == n || i == n && j == 1) printf("inf,");
            else if (i == j) printf("0,");
            else if (j < i) printf("%.3lf,", EdgeVisibilityReduction[j][i]);
            else {
                if (EdgeVisibility[i][j] > 10) EdgeVisibilityReduction[i][j] = 0;
                else if (EdgeVisibility[i][j] > 5) EdgeVisibilityReduction[i][j] = 0.5;
                else if (EdgeVisibility[i][j] > 2) EdgeVisibilityReduction[i][j] = 0.8;
                else if (EdgeVisibility[i][j] > 1) EdgeVisibilityReduction[i][j] = 0.9;
                else EdgeVisibilityReduction[i][j] = 0.999;
                printf("%.3lf,", EdgeVisibilityReduction[i][j]);
            }
        }
        printf("\n");
    }
    freopen("./Data/EdgeTime.csv", "w", stdout);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == 1 && j == n || i == n && j == 1) printf("inf,");
            else if (i == j) printf("0,");
            else if (j < i) printf("%.3lf,", EdgeTime[j][i]);
            else {
                EdgeTime[i][j] = map[i][j] / (v0 * (1 - EdgeImpedeValue[i][j]) * (1 - EdgeVisibilityReduction[i][j]));
                e[i].emplace_back(0, j, EdgeTime[i][j]);
                e[j].emplace_back(0, i, EdgeTime[i][j]);
                printf("%.3lf,", EdgeTime[i][j]);
            }
        }
        printf("\n");
    }
    freopen("./Data/Tree.txt", "w", stdout);
    const double ans = prim(n);
    if (abs(ans + 1) <= eps) printf("No total evacuation answer!\n");
    else {
        printf("Total evacuation time: %.3lfs (3 s.f.)\n", ans);
        freopen("./Data/Worker.txt", "w", stdout);
        cut_graph(n, m);
    }
    return 0;
}