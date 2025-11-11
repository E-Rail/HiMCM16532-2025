#include "prim.cpp"
int size[maxn];    // size of subtree rooted at this node
int weight[maxn];  // max size of any component when this node is removed
std::vector<int> centroids;  // list of centroid nodes

void dfs_centroids(const int n, const int cur, const int father) {
    size[cur] = 1;
    weight[cur] = 0;
    for (const node v : tree[cur]) {
        if (v.id != father) {
            dfs_centroids(n, v.id, cur);
            size[cur] += size[v.id];
            weight[cur] = std::max(weight[cur], size[v.id]);
        }
    }
    weight[cur] = std::max(weight[cur], n - size[cur]);
    if (weight[cur] <= n / 2) {
        centroids.push_back(cur);
    }
}

void get_centroids(const int n) {
    dfs_centroids(n, 1, 0);
}