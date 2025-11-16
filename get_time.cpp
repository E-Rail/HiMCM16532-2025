#include "init.cpp"
int part[maxn];
double TimeForPart[maxn];
std::vector<int> parts[maxn];
void delete_sides(const int u, const int prev) {
    for (auto it = tree[u].begin(); it != tree[u].end(); ++it) {
        const int v = it->id;
        if (v == prev) continue;
        if (part[v] != part[u]) {
            it->id = -1;
        }
        delete_sides(v, u);
    }
}
void dfs_time(const int u, const int prev) {
    for (const auto v : tree[u]) {
        if (v.id == prev || v.id == -1) continue;
        dfs_time(v.id, u);
        TimeForPart[part[u]] += v.weight + NodeRescueTime[v.id] + NodeSearchTime[v.id];
    }
}
extern "C" void get_time(const int nodes) {
    freopen("./Data/Parts.txt", "r", stdin);
    freopen("./Data/WorkerTime.txt", "w", stdout);
    int max_part;
    scanf("%d", &max_part);
    for (int i = 1; i <= nodes; i++) {
        scanf("%d", &part[i]);
        parts[part[i]].emplace_back(i);
    }
    delete_sides(1, 0);
    for (int i = 0; i < max_part; i++) {
        int root = -1;
        double MinDisToExit = 1e9;
        for (const int j : parts[i]) {
            double DisToExit = 1e9;
            for (const int k : exits) {
                DisToExit = std::min(DisToExit, min_dis[j][k]);
            }
            if (DisToExit < MinDisToExit) {
                root = j;
                MinDisToExit = DisToExit;
            }
        }
        dfs_time(root, 0);
        TimeForPart[i] += MinDisToExit + NodeRescueTime[root] + NodeSearchTime[root];
        printf("%.3lf,", TimeForPart[i]);
    }
}
int main() {
    double file;
    scanf("%lf", &file);
    int nodes = init(file);
    system("conda run -n HiMCM-2025-Team-16532 python part.py");
    get_time(nodes);
    return 0;
}