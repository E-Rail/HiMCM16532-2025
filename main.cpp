#include <iostream>
#include "prim.cpp"
using namespace std;
constexpr double eps = 1e-8;
int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    constexpr int n = 8;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            double w;
            scanf("%lf", &w);
            e[i].emplace_back(0, j, w);
        }
    }
    const double ans = prim(n);
    if (abs(ans + 1) <= eps) printf("No total evacuation answer!\n");
    else printf("Total evacuation time: %.3lfs (3 s.f.)\n", ans);
    return 0;
}