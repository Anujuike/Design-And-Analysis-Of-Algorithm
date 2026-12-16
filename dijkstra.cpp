#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;
using Graph = vector<vector<pair<int, int>>>;

void dijkstra(int s, const Graph& graph, vector<int>& dist){
    const int INF = 1e9;

    for (int i = 0; i < dist.size(); i++){
        dist[i] = INF;
    }
    dist[s] = 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, s});

    while (!pq.empty()){
        int d = pq.top().first;
        int src = pq.top().second;
        pq.pop();

        if (d > dist[src]) continue;

        for (auto edge : graph[src]){
            int node = edge.first;
            int wt = edge.second;
            if (dist[src] + wt < dist[node]){
                dist[node] = dist[src] + wt;
                pq.push({dist[node], node});
            }
        }
    }
}

int main() {
    Graph graph = {
    	{{1, 10}, {2, 3}},
    	{{3, 2}},
    	{{1, 1}, {3, 2}},
    	{{4, 0}},
    	{{2, 4}},
    };

    int n = graph.size();
    int s = 0;
    vector<int> dist(n);

    dijkstra(s, graph, dist);

    for (int i = 0; i < n; i++) {
        cout << "Distance of " << s << " to " << i << ": " << dist[i] << "\n";
    }
    return 0;
}
