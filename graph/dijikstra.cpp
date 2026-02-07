// create weighted undirected graph
// run the dijikstra algorithm on top of this. 

#include<iostream>
#include<vector>
#include<queue>
#include<climits>
#include<algorithm>


using namespace std;


vector<vector<pair<int, int>>> createGraph(int V, vector<vector<int>> & edges) {
    vector<vector<pair<int, int>>> adj(V, vector<pair<int, int>>());

    for (int i = 0; i < edges.size(); i++) {
        auto edge = edges[i];
        int u = edge[0];
        int v = edge[1];
        int w = edge[2];
        adj[u].push_back(make_pair(v,w));
        adj[v].push_back(make_pair(u,w));
    }

    return adj;

}

struct compare {
    bool operator() (pair<int, int>& first, pair<int, int>& second) {
        return first.first > second.first;
    }
};

vector<int> dijikstra(int V, int src, vector<vector<pair<int, int >>> & adj) {

    // queue will store distance, node
    priority_queue<pair<int,int>, vector<pair<int,int>>, compare> pq;
    // store the minimum distance of the node seen so far
    vector<int> dist(V, INT_MAX);
    pq.push(make_pair(0,src));
    dist[src] = 0;

    while (!pq.empty()) {
        auto element = pq.top();
        auto distance = element.first;
        auto node = element.second;
        pq.pop();
        

        // check if correct entry 
        if(distance > dist[node]) 
            continue;

        for(auto & nb: adj[node]) {
            int nNode = nb.first;
            int w = nb.second;
            
            if(dist[nNode] > w + distance) {
                
                cout << nNode << endl;
                dist[nNode] = w + distance;
                pq.push(make_pair(dist[nNode], nNode));
            }
            
        }
    }

    return dist;

}



int main() {
    int V = 5;

    vector<vector<int>> edges = {{0,1,4}, {0,2,8},{1,4,6},{2,3,2},{3,4,10}};

    vector<vector<pair<int,int>>> adj =  createGraph(V, edges);

    for (int i = 0; i < adj.size(); i++) {
        cout << i << " :";
        for (int j = 0; j < adj[i].size(); j++) {
            auto e = adj[i][j];
            cout << "(" << e.first << ", " << e.second << ")";
        }
        cout << endl;
    }

    vector <int> dist = dijikstra(V, 0, adj);
    for_each(dist.begin(), dist.end(), [] (int n){ cout << n << ", "; });
    cout << endl;

    

    return 0;
}