#include "centroid.cpp"
double SearchTime[maxn];
double RescueTime[maxn];
std::priority_queue<node> WorkLoad;
std::vector<int> WorkRoute[maxn];
std::vector<double> SweepTime[maxn];
void sweep(const int cur, const int father) {
    for (const node v : tree[cur]) {
        if (v.id != father) {
            sweep(v.id, cur);
            SweepTime[cur].push_back(v.weight + SearchTime[v.id] + RescueTime[v.id]);
            for (const double t : SweepTime[v.id]) {
                SweepTime[cur].back() += t;
            }
        }
    }
}
void GetWorkRoute(const int cur, const int father, const int worker) {
    for (const node v : tree[cur]) {
        if (v.id != father) {
            WorkRoute[worker].emplace_back(v.id);
            GetWorkRoute(v.id, cur, worker);
        }
    }
}
void cut_graph(const int rooms, const int workers) {
    get_centroids(rooms);
    printf("Centroids: ");
    for (const int c : centroids) {
        printf("%d ", c);
    }
    printf("\n");
    const int root = centroids[0];
    sweep(root, 0);
    sort(SweepTime[root].begin(), SweepTime[root].end(), std::greater<double>());
    for (int i = 1; i <= workers; i++) {
        WorkLoad.emplace(0, i, 0);
    }
    for (int i = 0; i < SweepTime[root].size(); i++) {
        const double t = SweepTime[root][i];
        const node top = WorkLoad.top();
        WorkLoad.pop();
        WorkLoad.emplace(0, top.id, top.weight + t);
        WorkRoute[top.id].emplace_back(tree[root][i].id);
        GetWorkRoute(tree[root][i].id, root, top.id);
    }
    for (int i = 1; i <= workers; i++) {
        node top = WorkLoad.top();
        WorkLoad.pop();
        printf("Worker %d: ", i);
        if (i == 1) {
            printf("%d ", root);
            top.weight += SearchTime[root] + RescueTime[root];
        }
        for (const int r : WorkRoute[i]) {
            printf("%d ", r);
        }
        printf("\nTotal Time: %.3lfs (3 s.f.)\n", top.weight);
    }
}