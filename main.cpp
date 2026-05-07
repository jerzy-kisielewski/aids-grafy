#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <chrono>
#include <fstream>
#include <random>
#include <algorithm>

using namespace std;
using namespace chrono;

vector<vector<int>> generateDAG(int n) {
    vector<vector<int>> matrix(n, vector<int>(n, 0));
    int maxEdges = n * (n-1) / 2;
    int targetEdges = maxEdges / 2;

    int edges = 0;

    for (int i = 0; i < n-1; i++) {
        matrix[i][i+1] = 1;
        edges++;
    }

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dis(0, n-1);

    while (edges < targetEdges) {
        int u = dis(gen);
        int v = dis(gen);

        if (u < v && matrix[u][v] == 0) {
            matrix[u][v] = 1;
            edges++;
        }
    }
    return matrix;
}

class Graph {
    public:
        int n;
        virtual vector<int> getSuccesors(int v) = 0;
        virtual void display() = 0;
};

class MatrixGraph : public Graph {
public:
    vector<vector<int>> matrix;
    MatrixGraph(vector<vector<int>> m) {
        matrix = m;
        n = m.size();
    }
    vector<int> getSuccesors(int v) override{
        vector<int> results;
        for (int i = 0; i < n; i++) {
            if (matrix[v][i])
                results.push_back(i);
        }
        return results;
    }

    void display() override {
        cout << endl << "ADJACENCY MATRIX" << endl;
        for (auto row : matrix) {
            for (auto val : row) {
                cout << val << " ";
            }
            cout << endl;
        }
    }
};

class ListGraph : public Graph {
    public:
        vector<vector<int>> adj;
        ListGraph(vector<vector<int>> matrix) {
            n = matrix.size();
            adj.resize(n);
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (matrix[i][j])
                        adj[i].push_back(j);
                }
            }
        }

        vector<int> getSuccesors(int v) override {
            return adj[v];
        }

        void display() override {
            cout << endl << "SUCCESSOR LIST" << endl;
            for (int i = 0; i < n; i++) {
                cout << i << ": ";
                for (auto val : adj[i]) {
                    cout << val << " ";
                }
                cout << endl;
            }
        }
};

class EdgeGraph : public Graph {
    public:
        vector<pair<int,int>> edges;
        EdgeGraph(vector<vector<int>> matrix) {
            n = matrix.size();
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (matrix[i][j])
                        edges.push_back({i,j});
                }
            }
        }

        vector<int> getSuccesors(int v) override {
            vector<int> results;
            for (auto edge : edges) {
                if (edge.first == v) {
                    results.push_back(edge.second);
                }
            }
            return results;
        }
        void display() override {
            cout << endl << "EDGE LIST" << endl;
            for (auto edge : edges) {
                cout << edge.first << " " << edge.second << " ";
            }
            cout << endl;
        }
};

void dfsUtli(Graph& g, int v, vector<bool>& visited) {
    visited[v] = true;

    cout << v << " ";
    for (auto next : g.getSuccesors(v)) {
        if (!visited[next]) {
            dfsUtli(g, next, visited);
        }
    }
}

void dfs(Graph& g, int start) {
    vector<bool> visited(g.n, false);
    cout << "DFS: ";
    dfsUtli(g, start, visited);
    cout << endl;
}

void bfs(Graph& g, int start) {
    vector<bool> visited(g.n, false);
    queue<int> q;

    visited[start] = true;

    q.push(start);

    cout << "BFS: ";
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        cout << v << " ";
        for (auto next : g.getSuccesors(v)) {
            if (!visited[next]) {
                q.push(next);
                visited[next] = true;
            }
        }
    }
    cout << endl;
}

void trajanUtil(Graph& g, int v, vector<bool>& visited, stack<int>& s) {
    visited[v] = true;

    for (auto next : g.getSuccesors(v)) {
        if (!visited[next]) {
            trajanUtil(g, next, visited, s);
        }
    }
    s.push(v);
}

void trajan(Graph& g) {
    vector<bool> visited(g.n, false);
    stack<int> s;
    for (int i = 0; i < g.n; i++) {
        if (!visited[i]) {
            trajanUtil(g, i, visited, s);
        }
    }

    cout << "Trajan: ";
    while (!s.empty()) {
        cout << s.top() << " ";
        s.pop();
    }
    cout << endl;
}

void kahn(Graph& g) {
    vector<int> indegree(g.n, 0);
    for (int i = 0; i < g.n; i++) {
        for (auto next : g.getSuccesors(i)) {
            indegree[next]++;
        }
    }

    queue<int> q;

    for (int i = 0; i < g.n; i++) {
        if (indegree[i] == 0) {
            q.push(i);
        }
    }

    cout << "Kahn: ";
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        cout << v << " ";
        for (auto next : g.getSuccesors(v)) {
            indegree[next]--;
            if (indegree[next] == 0) {
                q.push(next);
            }
        }
    }
    cout << endl;
}

template<typename Func>
long long measure(Func f) {
    auto start = high_resolution_clock::now();

    f();

    auto stop = high_resolution_clock::now();

    return duration_cast<microseconds>(stop - start).count();
}



int main() {
    int n;
    cout << "Enter number of edges: ";
    cin >> n;
    auto matrix = generateDAG(n);

    MatrixGraph mg(matrix);
    ListGraph lg(matrix);
    EdgeGraph eg(matrix);

    mg.display();
    lg.display();
    eg.display();

    cout << endl << "----------------------------------------------\n";
    cout << "ALGORITHMS FOR MATRIX" << endl;
    dfs(mg,0);
    bfs(mg,0);
    trajan(mg);
    kahn(mg);

    cout << "ALGORITHMS FOR SUCCESSORS LIST" << endl;
    dfs(lg,0);
    bfs(lg,0);
    trajan(lg);
    kahn(lg);

    cout << "ALGORITHMS FOR EDGE LIST" << endl;
    dfs(eg,0);
    bfs(eg,0);
    trajan(eg);
    kahn(eg);


    //pomiary
    ofstream file("times.txt");

    file << "n matrixDFS listDFS edgeDFS\n";

    for(int size = 100; size <= 1000; size += 100)
    {
        auto m = generateDAG(size);

        MatrixGraph mg2(m);
        ListGraph lg2(m);
        EdgeGraph eg2(m);

        long long t1 = measure([&]()
        {
            dfs(mg2, 0);
        });

        long long t2 = measure([&]()
        {
            dfs(lg2, 0);
        });

        long long t3 = measure([&]()
        {
            dfs(eg2, 0);
        });

        file << size << " "
             << t1 << " "
             << t2 << " "
             << t3 << "\n";

        cout << "Test n=" << size << " done\n";
    }

    file.close();

    return 0;
}