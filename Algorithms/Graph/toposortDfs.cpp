#include <bits/stdc++.h>
using i64 = long long;

void solve() {
    int n, m;
    std::cin >> n >> m;
    
    std::vector adj(n, std::vector <int> ());
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        u--;
        v--;
        adj[u].push_back(v);
    }
    
    std::vector <int> topo;
    bool ok = true;
    std::vector<int> vis(n); // 0 = unvisited, 1 = visiting, 2 = visited
    auto dfs = [&](auto& self, int u) -> void {
        vis[u] = 1;
        for (int v : adj[u]) {
            if (vis[v] == 1) {
                ok = false;
                return;
            }
            if (vis[v] == 0) {
                self(self, v);
                if (!ok) {
                    return;
                }
            }
        }
        vis[u] = 2; /* 2 means u is removed from the recursion stack and added to the topo ordering, so we won't visit it again.
            It has already visited all its children, so any future edges pointing to u are safe and won't contribute to a cycle.
            */
        topo.push_back(u);
    };
    
    for (int i = 0; i < n; i++) {
        if (vis[i] == 0) {
            dfs(dfs, i);
        }
    }
    
    if (!ok) {
        std::cout << "NO\n";
        return;
    }
    
    std::cout << "YES\n";
    for (int x : topo | std::views::reverse) {
        std::cout << x + 1 << ' ';
    }
    std::cout << '\n';
}
    
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
 
    while (t--) {
        solve();
    }
    
    return 0;
}