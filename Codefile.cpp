#include <bits/stdc++.h>
using namespace std;

struct RunResult {
    int cut = INT_MAX;
    vector<int> partA, partB;
};

struct Graph {
    int n;
    vector<vector<int>> adj;          
    vector<vector<int>> members;      
    vector<char> alive;               
    int aliveCount;

    Graph(int n=0): n(n), adj(n), members(n), alive(n, true), aliveCount(n) {
        for (int i = 0; i < n; i++) members[i] = {i + 1}; 
    }

    void addEdge(int u, int v) { 
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> activeNodes() const {
        vector<int> a;
        a.reserve(aliveCount);
        for (int i = 0; i < n; i++) if (alive[i]) a.push_back(i);
        return a;
    }

    vector<pair<int,int>> buildEdgeList() const {
        vector<pair<int,int>> edges;
        for (int u = 0; u < n; u++) {
            if (!alive[u]) continue;
            for (int v : adj[u]) {
                if (!alive[v]) continue;
                if (u < v) edges.push_back({u, v}); 
            }
        }
        return edges;
    }

    void contract(int u, int v) {
        for (int x : adj[u]) {
            if (!alive[x]) continue;
            adj[v].push_back(x);

            auto &lst = adj[x];
            for (int &to : lst) {
                if (to == u) to = v;
            }
        }

        members[v].insert(members[v].end(), members[u].begin(), members[u].end());
        members[u].clear();

        adj[u].clear();
        alive[u] = false;
        aliveCount--;

        auto &lv = adj[v];
        vector<int> cleaned;
        cleaned.reserve(lv.size());
        for (int to : lv) {
            if (alive[to] && to != v) cleaned.push_back(to);
        }
        lv.swap(cleaned);
    }

    int currentCutSize() const {
        auto act = activeNodes();
        if ((int)act.size() != 2) return INT_MAX;
        int a = act[0], b = act[1];
        int cnt = 0;
        for (int to : adj[a]) if (to == b) cnt++;
        return cnt;
    }
};

static RunResult kargerOneRun(int n, const vector<pair<int,int>>& edges) {
    Graph g(n);
    for (auto [u, v] : edges) g.addEdge(u, v);

    while (g.aliveCount > 2) {
        auto elist = g.buildEdgeList();
        if (elist.empty()) break; 

        std::uniform_int_distribution<int> dist(0, (int)elist.size() - 1);
        auto [u, v] = elist[dist(rng)];

        g.contract(u, v);
    }

    RunResult res;
    res.cut = g.currentCutSize();
    auto act = g.activeNodes();
    if ((int)act.size() == 2) {
        res.partA = g.members[act[0]];
        res.partB = g.members[act[1]];
        sort(res.partA.begin(), res.partA.end());
        sort(res.partB.begin(), res.partB.end());
    }
    return res;
}

int main() {
    ifstream fin("in.txt");
    ofstream fout("out.txt");

    int n, m;
    int trials;
    unsigned int seed;
    fin >> n >> m >> trials >> seed;

    vector<pair<int,int>> edges;
    edges.reserve(m);

    for (int i = 0; i < m; i++) {
        int u, v;
        fin >> u >> v;
        --u; --v;
        edges.push_back({u, v});
    }


    RunResult best;
    for (int t = 0; t < trials; t++) {
        RunResult cur = kargerOneRun(n, edges, rng);
        if (cur.cut < best.cut) best = cur;
    }

    fout << "Min cut (best over " << trials << " trials) = " << best.cut << "\n";
    fout << "Part A: ";
    for (int x : best.partA) fout << x << " ";
    fout << "\n";
    fout << "Part B: ";
    for (int x : best.partB) fout << x << " ";
    fout << "\n";

    return 0;
}