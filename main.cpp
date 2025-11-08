#include <iostream>
#include <vector>
#include <queue>
#include <cstring>
using namespace std;
constexpr int maxn = 1e4 + 10;
struct node {
    int id, weight;
    bool operator<(const node &r) const {
        return weight > r.weight;
    }
    node(const int i, const int w) : id(i), weight(w) {}
};
vector<node> e[maxn];
int dis[maxn];
bool vis[maxn];
priority_queue<node> pq;
int prim(const int n) {
    memset(dis, 0x3f, sizeof(dis));
    dis[1] = 0;
    pq.emplace(1, 0);
    int res = 0, cnt = 1;
    while (!pq.empty() && cnt <= n) {
        int u = pq.top().id, w = pq.top().weight;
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
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        e[u].emplace_back(v, w);
        e[v].emplace_back(u, w);
    }
    const int ans = prim(n);
    if (ans == -1) printf("orz\n");
    else printf("%d\n", ans);
    return 0;
}