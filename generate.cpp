#include <iostream>
constexpr int maxn = 1000 + 10;
double map[maxn][maxn];
double stair_dis[maxn][maxn];
double res[maxn][maxn];
int main() {
    freopen("Q3-1_original.txt", "r", stdin);
    freopen("Q3-1_input.txt", "w", stdout);
    int floors, rooms, stairs, exits, workers, seed;
    scanf("%d%d%d%d%d%d", &floors, &rooms, &stairs, &exits, &workers, &seed);
    printf("%d %d %d %d %d %d\n", (rooms + stairs) * floors, workers, exits, 2, 3, seed);
    srand(seed);
    for (int i = 1; i <= rooms; i++) {
        for (int j = 1; j <= rooms; j++) {
            scanf("%lf", &map[i][j]);
        }
    }
    double floor_height;
    scanf("%lf", &floor_height);
    for (int i = 1; i <= stairs; i++) {
        for (int j = 1; j <= rooms; j++) {
            scanf("%lf", &stair_dis[i][j]);
        }
    }
    for (int i = 1; i <= (rooms + stairs) * floors; i++) {
        for (int j = 1; j <= (rooms + stairs) * floors; j++) {
            res[i][j] = 1e9;
        }
    }
    for (int i = 1; i <= floors; i++) {
        for (int j = 1; j <= rooms; j++) {
            for (int k = 1; k <= rooms; k++) {
                res[(rooms + stairs) * (i - 1) + j][(rooms + stairs) * (i - 1) + k] = map[j][k];
            }
        }
        for (int j = 1; j <= stairs; j++) {
            for (int k = 1; k <= rooms; k++) {
                res[(rooms + stairs) * (i - 1) + rooms + j][(rooms + stairs) * (i - 1) + k] = stair_dis[j][k];
                res[(rooms + stairs) * (i - 1) + k][(rooms + stairs) * (i - 1) + rooms + j] = stair_dis[j][k];
            }
            if (i > 1) {
                res[(rooms + stairs) * (i - 1) + rooms + j][(rooms + stairs) * (i - 2) + rooms + j] = floor_height;
                res[(rooms + stairs) * (i - 2) + rooms + j][(rooms + stairs) * (i - 1) + rooms + j] = floor_height;
            }
            for (int k = 1; k <= stairs; k++) {
                if (j != k) {
                    res[(rooms + stairs) * (i - 1) + rooms + j][(rooms + stairs) * (i - 1) + rooms + k] = 1e9;
                } else {
                    res[(rooms + stairs) * (i - 1) + rooms + j][(rooms + stairs) * (i - 1) + rooms + k] = 0;
                }
            }
        }
    }
    for (int i = 1; i <= (rooms + stairs) * floors; i++) {
        for (int j = 1; j <= (rooms + stairs) * floors; j++) {
            printf("%.3lf ", res[i][j]);
        }
        printf("\n");
    }
    return 0;
}