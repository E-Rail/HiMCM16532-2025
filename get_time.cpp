#include "init.cpp"
int part[maxn];
double TimeForPart[maxn];
std::vector<int> parts[maxn];
double ans_time[maxn];
double get_time(const int nodes) {
    freopen("./Data/Parts.txt", "r", stdin);
    freopen("./Data/WorkerTime.txt", "w", stdout);
    int max_part;
    scanf("%d", &max_part);
    for (int i = 1; i <= max_part; i++) {
        parts[i].clear();
    }
    for (int i = 1; i <= nodes; i++) {
        scanf("%d", &part[i]);
        parts[part[i]].emplace_back(i);
    }
    double ans = 0;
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
        TimeForPart[i] = 0;
        for (int j : parts[i]) {
             for (int k : parts[i]) {
                 for (auto l : tree[j]) {
                     if (k == l.id) {
                         TimeForPart[i] += l.weight;
                     }
                 }
             }
            TimeForPart[i] += NodeRescueTime[j] + 2 * NodeSearchTime[j];
        }
        TimeForPart[i] += MinDisToExit;
        ans = std::max(ans, TimeForPart[i]);
        printf("Root: %d, Time: %.3lf\n", root, TimeForPart[i]);
    }
    return ans;
}
int main() {
    double file;
    scanf("%lf", &file);
    for (int i = 0; i <= 100; i++) {
        const int nodes = init(file, (double)i / 100);
        system("conda run -n HiMCM-2025-Team-16532 python part.py");
        ans_time[i] = get_time(nodes);
    }
    freopen("./Data/Ans.csv", "w", stdout);
    for (int i = 0; i <= 100; i++) {
        printf("%.3lf\n", (ans_time[i] - ans_time[50]) / ans_time[50]);
    }
    return 0;
}