#include <vector>
#include <queue>
using namespace std;
constexpr int maxn = 1e4 + 10;
struct node {
    int id, prev;
    double weight;
    bool operator<(const node &r) const {
        if (weight == r.weight) return id > r.id;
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
        printf("From: %d To: %d Time: %.3lfs (3 s.f.)\n", prev, u, w);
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