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
int NodePeople[maxn];
double NodeRescueTime[maxn];
double EdgeVolumeProportion[maxn][maxn];
double EdgeImpedeValue[maxn][maxn];
double EdgeAshDensity[maxn][maxn];
double EdgeVisibility[maxn][maxn];
double EdgeVisibilityReduction[maxn][maxn];
double EdgeTime[maxn][maxn];
int main() {
    freopen("Q2_input.txt", "r", stdin);
    int nodes, workers, seed;
    double v0, t0;
    scanf("%d%d%lf%lf%d", &nodes, &workers, &v0, &t0, &seed);
    srand(seed);
    freopen("./Data/NodeAshDensity.csv", "w", stdout);
    for (int i = 1; i <= nodes; i++) {
        NodeAshDensity[i] = (double)rand() / RAND_MAX;
        printf("%.3lf,", NodeAshDensity[i]);
    }
    freopen("./Data/NodeVisibility.csv", "w", stdout);
    for (int i = 1; i <= nodes; i++) {
        NodeVisibility[i] = 50 * exp(-1.5 * pow(NodeAshDensity[i], 0.7));
        printf("%.3lf,", NodeVisibility[i]);
    }
    freopen("./Data/NodeVisibilityReduction.csv", "w", stdout);
    for (int i = 1; i <= nodes; i++) {
        if (NodeVisibility[i] > 35) NodeVisibilityReduction[i] = 0;
        else if (NodeVisibility[i] > 25) NodeVisibilityReduction[i] = 0.5;
        else if (NodeVisibility[i] > 20) NodeVisibilityReduction[i] = 0.8;
        else if (NodeVisibility[i] > 15) NodeVisibilityReduction[i] = 0.9;
        else NodeVisibilityReduction[i] = 0.999;
        printf("%.3lf,", NodeVisibilityReduction[i]);
    }
    freopen("./Data/NodeSearchTime.csv", "w", stdout);
    for (int i = 1; i <= nodes; i++) {
        NodeSearchTime[i] = 20 / (sqrt(3) * NodeVisibility[i] * (1 - NodeVisibilityReduction[i]) + (pi / 3) * NodeVisibility[i] * NodeVisibility[i]) + 2;
        printf("%.3lf,", NodeSearchTime[i]);
    }
    freopen("./Data/NodeRescueEfficiency.csv", "w", stdout);
    for (int i = 1; i <= nodes; i++) {
        NodeRescueEfficiency[i] = exp(-2.2 * pow(NodeAshDensity[i], 0.8));
        printf("%.3lf,", NodeRescueEfficiency[i]);
    }
    freopen("./Data/NodePeople.csv", "w", stdout);
    for (int i = 1; i <= nodes; i++) {
        NodePeople[i] = rand() % 20 + 1;
        printf("%d,", NodePeople[i]);
    }
    freopen("./Data/NodeRescueTime.csv", "w", stdout);
    for (int i = 1; i <= nodes; i++) {
        for (int j = 1; j <= NodePeople[i]; j++) {
            constexpr double PeopleEfficiency[] = {0.5, 0.8, 0.999};
            RescueTime[i] += t0  * (1 + PeopleEfficiency[rand() % 4]) / (1 + NodeRescueEfficiency[i]);
        }
        printf("%.3lf,", RescueTime[i]);
    }
    for (int i = 1; i <= nodes; i++) {
        for (int j = 1; j <= nodes; j++) {
            scanf("%lf", &map[i][j]);
        }
    }
    freopen("./Data/EdgeVolumeProportion.csv", "w", stdout);
    for (int i = 1; i <= nodes; i++) {
        for (int j = 1; j <= nodes; j++) {
            if (i == 1 && j == nodes || i == nodes && j == 1) printf("inf,");
            else if (i == j) printf("0,");
            else if (j < i) printf("%.3lf,", EdgeVolumeProportion[j][i]);
            else {
                EdgeVolumeProportion[i][j] = (double)rand() / RAND_MAX;
                printf("%.3lf,", EdgeVolumeProportion[i][j]);
            }
        }
        printf("\n");
    }
    freopen("./Data/EdgeImpedeValue.csv", "w", stdout);
    for (int i = 1; i <= nodes; i++) {
        for (int j = 1; j <= nodes; j++) {
            if (i == 1 && j == nodes || i == nodes && j == 1) printf("inf,");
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
    for (int i = 1; i <= nodes; i++) {
        for (int j = 1; j <= nodes; j++) {
            if (i == 1 && j == nodes || i == nodes && j == 1) printf("inf,");
            else if (i == j) printf("0,");
            else if (j < i) printf("%.3lf,", EdgeAshDensity[j][i]);
            else {
                EdgeAshDensity[i][j] = (double)rand() / RAND_MAX;
                printf("%.3lf,", EdgeAshDensity[i][j]);
            }
        }
        printf("\n");
    }
    freopen("./Data/EdgeVisibility.csv", "w", stdout);
    for (int i = 1; i <= nodes; i++) {
        for (int j = 1; j <= nodes; j++) {
            if (i == 1 && j == nodes || i == nodes && j == 1) printf("inf,");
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
    for (int i = 1; i <= nodes; i++) {
        for (int j = 1; j <= nodes; j++) {
            if (i == 1 && j == nodes || i == nodes && j == 1) printf("inf,");
            else if (i == j) printf("0,");
            else if (j < i) printf("%.3lf,", EdgeVisibilityReduction[j][i]);
            else {
                if (EdgeVisibility[i][j] > 35) EdgeVisibilityReduction[i][j] = 0;
                else if (EdgeVisibility[i][j] > 25) EdgeVisibilityReduction[i][j] = 0.5;
                else if (EdgeVisibility[i][j] > 20) EdgeVisibilityReduction[i][j] = 0.8;
                else if (EdgeVisibility[i][j] > 15) EdgeVisibilityReduction[i][j] = 0.9;
                else EdgeVisibilityReduction[i][j] = 0.999;
                printf("%.3lf,", EdgeVisibilityReduction[i][j]);
            }
        }
        printf("\n");
    }
    freopen("./Data/EdgeTime.csv", "w", stdout);
    for (int i = 1; i <= nodes; i++) {
        for (int j = 1; j <= nodes; j++) {
            if (i == 1 && j == nodes || i == nodes && j == 1) printf("inf,");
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
    printf("%d %d\n", nodes, workers);
    for (int i = 1; i <= nodes; i++) {
        printf("%.3lf ", NodeSearchTime[i] + NodeRescueTime[i]);
    }
    printf("\n");
    const double ans = prim(nodes);
    freopen("./Data/Worker.txt", "w", stdout);
    if (abs(ans + 1) >= eps) {
        cut_graph(nodes, workers);
    }
    return 0;
}