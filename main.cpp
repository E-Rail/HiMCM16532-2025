#include <iostream>
#include <vector>
#include <queue>
using namespace std;
constexpr int maxn = 1e4 + 10;
constexpr double eps = 1e-8;
struct node {
    int id, prev;
    double weight;
    bool operator<(const node &r) const {
        return weight > r.weight;
    }
    node(const int p, const int i, const double w) : id(i), prev(p), weight(w) {}
};
vector<node> e[maxn];
double dis[maxn];
bool vis[maxn];
priority_queue<node> pq;
double prim(const int n) {
    for (int i = 1; i <= n; i++) {
        dis[i] = 1e9;
        vis[i] = false;
    }
    dis[1] = 0;
    pq.emplace(1, 1, 0);
    int cnt = 1;
    double res = 0;
    while (!pq.empty() && cnt <= n) {
        const int prev = pq.top().prev;
        const int u = pq.top().id;
        const double w = pq.top().weight;
        pq.pop();
        if (vis[u]) continue;
        printf("%d %d %.3lf\n", prev, u, w);
        vis[u] = true;
        cnt++;
        res += w;
        for (const auto v : e[u]) {
            if (!vis[v.id] && dis[v.id] > v.weight) {
                dis[v.id] = v.weight;
                pq.emplace(u, v.id, v.weight);
            }
        }
    }
    if (cnt < n) return -1;
    return res;
}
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