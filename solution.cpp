#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

const int INF = 1e9;

struct Edge {
    int to;
    int cap;
    int flow;
    int rev;
};

vector<vector<Edge>> adj;

void add_edge(int u, int v, int cap) {
    adj[u].push_back({v, cap, 0, (int)adj[v].size()});
    adj[v].push_back({u, cap, 0, (int)adj[u].size() - 1});
}

void reset_graph() {
    for (auto& edges : adj) {
        for (auto& edge : edges) {
            edge.flow = 0;
        }
    }
}

vector<bool> vis;

int bfs_flow(int s, int t) {
    fill(vis.begin(), vis.end(), false);
    vector<pair<int, int>> parent(adj.size(), {-1, -1});
    queue<int> q;
    
    q.push(s);
    vis[s] = true;
    
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        
        if (u == t) break;
        
        for (int i = 0; i < adj[u].size(); ++i) {
            auto& edge = adj[u][i];
            if (!vis[edge.to] && edge.cap - edge.flow > 0) {
                vis[edge.to] = true;
                parent[edge.to] = {u, i};
                q.push(edge.to);
            }
        }
    }
    
    if (!vis[t]) return 0;
    
    int curr = t;
    while (curr != s) {
        int p = parent[curr].first;
        int idx = parent[curr].second;
        adj[p][idx].flow += 1;
        adj[curr][adj[p][idx].rev].flow -= 1;
        curr = p;
    }
    
    return 1;
}

int max_flow(int s, int t) {
    int flow = 0;
    while (true) {
        int df = bfs_flow(s, t);
        if (df == 0) break;
        flow += df;
    }
    return flow;
}

void bfs_reachable(int start, vector<bool>& reachable) {
    queue<int> q;
    q.push(start);
    reachable[start] = true;
    
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        
        for (const auto& edge : adj[u]) {
            if (!reachable[edge.to] && edge.cap - edge.flow > 0) {
                reachable[edge.to] = true;
                q.push(edge.to);
            }
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    adj.resize(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        add_edge(u, v, 1);
    }

    vector<int> p(n + 1, 1);
    vector<pair<pair<int, int>, int>> tree_edges;

    vis.resize(n + 1);
    for (int i = 2; i <= n; ++i) {
        reset_graph();
        int flow = max_flow(i, p[i]);
        tree_edges.push_back({{i, p[i]}, flow});
        
        vector<bool> reachable(n + 1, false);
        bfs_reachable(i, reachable);
        
        for (int j = i + 1; j <= n; ++j) {
            if (p[j] == p[i] && reachable[j]) {
                p[j] = i;
            }
        }
    }

    vector<vector<pair<int, int>>> tree(n + 1);
    for (const auto& edge : tree_edges) {
        int u = edge.first.first;
        int v = edge.first.second;
        int w = edge.second;
        tree[u].push_back({v, w});
        tree[v].push_back({u, w});
    }

    long long total_flow = 0;
    for (int i = 1; i <= n; ++i) {
        vector<int> min_flow(n + 1, INF);
        queue<int> q;
        q.push(i);
        vector<bool> visited(n + 1, false);
        visited[i] = true;
        
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            
            for (const auto& edge : tree[u]) {
                int v = edge.first;
                int w = edge.second;
                if (!visited[v]) {
                    visited[v] = true;
                    min_flow[v] = min(min_flow[u], w);
                    q.push(v);
                }
            }
        }
        
        for (int j = i + 1; j <= n; ++j) {
            total_flow += min_flow[j];
        }
    }

    cout << total_flow << "\n";
    return 0;
}