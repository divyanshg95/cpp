// this is undirect graph 

#include<iostream>
#include<vector>
#include<queue>

using namespace std;

vector<vector<int>> createGraph(int V, const vector<vector<int>> & edges) {
    vector<vector<int>> adj(V, vector<int>());

    for (const auto& edge: edges) {
        adj[edge[0]].push_back(edge[1]);
        adj[edge[1]].push_back(edge[0]);
    }

    return adj;
}


void dfs_helper(int V, int src, vector<vector<int>> & adj, vector<bool>& visited) {   
    if (visited[src])
        return;
    
    visited[src] = true;
    cout << src << " ";

    for (int nb : adj[src]) {
        if(!visited[nb]) {
            dfs_helper(V,nb,adj, visited);
        }
    }
}

void dfs(int V, vector<vector<int>> & adj) {
    vector<bool> visited (V, false);
    for (int i = 0; i < V; i++) {
        if(!visited[i]) {
            dfs_helper(V, i, adj, visited);
        }
    }

    
}

void bfs_helper(int V, int src ,const vector<vector<int>> & adj, vector<bool> & visited) {

    queue<int> q;
    q.push(src);
    visited[src] = true;

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        cout << node << " ";

        for (int neighbour: adj[node]){
            if (!visited[neighbour]) {
                q.push(neighbour);
                visited[neighbour] = true;
            }
        }

    }

}

void bfs(int V, const vector<vector<int>> & adj ) {
    vector<bool> visited(V, false);
    for (int i = 0; i < V; i++) {
       if(!visited[i]) {
            bfs_helper(V, i, adj, visited);
       }
    }
}


// Graph with Integer ID as vertices 
int main() {
    int V = 3;

    vector<vector<int>> edges = {{0, 1}, {0, 2}, {1,2}};

    vector<vector<int>> adj = createGraph(V, edges);

    cout << "Adjacency List Representation" << endl;

    for (int i = 0; i < V; i ++) {
        cout << i << " :";
        for (int j = 0; j < adj[i].size() ; j++) {
            cout << adj[i][j] << " ";
        }
        cout << endl;
    }

    cout << "BFS ";
    bfs(V, adj);
    cout << endl;

    cout << "DFS ";
    dfs(V, adj);
    cout << endl;

    return 0;
}