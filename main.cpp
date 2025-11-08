#include <iostream>
#include <vector>
#include <queue>
using namespace std;
constexpr int maxn = 1e4 + 10;
constexpr double eps = 1e-8;
struct node {
    int id;
    double weight;
    bool operator<(const node &r) const {
        return weight > r.weight;
    }
    node(const int i, const double w) : id(i), weight(w) {}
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
    pq.emplace(1, 0);
    int cnt = 1;
    double res = 0;
    while (!pq.empty() && cnt <= n) {
        const int u = pq.top().id;
        const double w = pq.top().weight;
        pq.pop();
        if (vis[u]) continue;
        vis[u] = true;
        cnt++;
        res += w;
        for (const auto v : e[u]) {
            if (!vis[v.id] && dis[v.id] > v.weight) {
                dis[v.id] = v.weight;
                pq.emplace(v);
            }
        }
    }
    if (cnt < n) return -1;
    return res;
}
int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; i++) {
        int u, v;
        double w;
        scanf("%d%d%lf", &u, &v, &w);
        e[u].emplace_back(v, w);
        e[v].emplace_back(u, w);
    }
    const double ans = prim(n);
    if (abs(ans + 1) <= eps) printf("No total evacuation answer!\n");
    else printf("Total evacuation time: %.3lfs (3 s.f.)\n", ans);
    return 0;
}