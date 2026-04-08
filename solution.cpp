#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 1e9;

struct Edge {
    int to;
    int cap;
    int flow;
    int rev;
};

vector<vector<Edge>> adj;
vector<pair<int, int>> changed_edges;

void add_edge(int u, int v, int cap) {
    adj[u].push_back({v, cap, 0, (int)adj[v].size()});
    adj[v].push_back({u, cap, 0, (int)adj[u].size() - 1});
}

void reset_graph() {
    for (auto& p : changed_edges) {
        adj[p.first][p.second].flow = 0;
    }
    changed_edges.clear();
}

int vis[3005];
int current_vis_id = 0;
pair<int, int> parent_node[3005];
int q[3005];

int bfs_flow(int s, int t, int n) {
    current_vis_id++;
    int head = 0, tail = 0;
    
    q[tail++] = s;
    vis[s] = current_vis_id;
    
    while (head < tail) {
        int u = q[head++];
        
        if (u == t) break;
        
        for (int i = 0; i < adj[u].size(); ++i) {
            auto& edge = adj[u][i];
            if (vis[edge.to] != current_vis_id && edge.cap - edge.flow > 0) {
                vis[edge.to] = current_vis_id;
                parent_node[edge.to] = {u, i};
                q[tail++] = edge.to;
            }
        }
    }
    
    if (vis[t] != current_vis_id) return 0;
    
    int curr = t;
    while (curr != s) {
        int p = parent_node[curr].first;
        int idx = parent_node[curr].second;
        adj[p][idx].flow += 1;
        adj[curr][adj[p][idx].rev].flow -= 1;
        changed_edges.push_back({p, idx});
        changed_edges.push_back({curr, adj[p][idx].rev});
        curr = p;
    }
    
    return 1;
}

int max_flow(int s, int t, int n) {
    int flow = 0;
    while (true) {
        int df = bfs_flow(s, t, n);
        if (df == 0) break;
        flow += df;
    }
    return flow;
}

void bfs_reachable(int start, int n) {
    current_vis_id++;
    int head = 0, tail = 0;
    q[tail++] = start;
    vis[start] = current_vis_id;
    
    while (head < tail) {
        int u = q[head++];
        
        for (const auto& edge : adj[u]) {
            if (vis[edge.to] != current_vis_id && edge.cap - edge.flow > 0) {
                vis[edge.to] = current_vis_id;
                q[tail++] = edge.to;
            }
        }
    }
}

int min_flow_arr[3005];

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

    for (int i = 2; i <= n; ++i) {
        reset_graph();
        int flow = max_flow(i, p[i], n);
        tree_edges.push_back({{i, p[i]}, flow});
        
        bfs_reachable(i, n);
        
        for (int j = i + 1; j <= n; ++j) {
            if (p[j] == p[i] && vis[j] == current_vis_id) {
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
        fill(min_flow_arr, min_flow_arr + n + 1, INF);
        current_vis_id++;
        int head = 0, tail = 0;
        q[tail++] = i;
        vis[i] = current_vis_id;
        
        while (head < tail) {
            int u = q[head++];
            
            for (const auto& edge : tree[u]) {
                int v = edge.first;
                int w = edge.second;
                if (vis[v] != current_vis_id) {
                    vis[v] = current_vis_id;
                    min_flow_arr[v] = min(min_flow_arr[u], w);
                    q[tail++] = v;
                }
            }
        }
        
        for (int j = i + 1; j <= n; ++j) {
            total_flow += min_flow_arr[j];
        }
    }

    cout << total_flow << "\n";
    return 0;
}
