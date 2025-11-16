#include "init.cpp"
int part[maxn];
double TimeForPart[maxn];
std::vector<int> parts[maxn];
void get_time(const int nodes) {
    freopen("./Data/Parts.txt", "r", stdin);
    freopen("./Data/WorkerTime.txt", "w", stdout);
    int max_part;
    scanf("%d", &max_part);
    for (int i = 1; i <= nodes; i++) {
        scanf("%d", &part[i]);
        parts[part[i]].emplace_back(i);
    }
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
        printf("Root: %d, Time: %.3lf\n", root, TimeForPart[i]);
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