#include <iostream>
#include <vector>
#include <array>
#include <queue>
#include <utility>
#include <functional>

using namespace std;
using Edges = vector<array<int, 3>>;
using Graph = vector<vector<pair<int,int>>>;
const int INF = 1e9;

int addPseudoVertex(Edges& edge, int v){
    int s = v;
    for(int i = 0; i < v; i++){
        edge.push_back({s, i, 0});
    }
    return s;
}

void reWeight(Edges& edge, const vector<int>& h){
    for(auto& [u, v, w] : edge){
        w = w + h[u] - h[v];
    }
}

bool bellmanFord(const Edges& edge, vector<int>& dist, int n, int src){
    dist.assign(n, INF);
    dist[src] = 0;

    for(int i = 1; i < n; i++){
        bool change = false;
        for(auto& [u, v, w] : edge){
            if(dist[u] != INF && dist[u] + w < dist[v]){
                dist[v] = dist[u] + w;
                change = true;
            }
        }
        if(!change) return true;
    }

    // negative cycle check
    for(auto& [u, v, w] : edge){
        if(dist[u] != INF && dist[u] + w < dist[v]) return false;
    }
    return true;
}

void removePseudoVertex(Edges& edge, int s){
    int k = 0;// next position for a kept edge

    for(int i = 0; i < edge.size(); i++){
        if(edge[i][0] != s){
            edge[k] = edge[i];
            k++;
        }
    }

    edge.resize(k);
}

vector<int> dijkstra(const Graph& graph, int src){
    vector<int> dist(graph.size(), INF);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    dist[src] = 0;
    pq.push({0, src});

    while(!pq.empty()){
        auto [d, u] = pq.top();
        pq.pop();
        if(d > dist[u]) continue;   // outdated entry

        for(auto [v, w] : graph[u]){
            if(d + w < dist[v]){
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

int main(){
    // {from, to, weight}
    Edges edge = {
		{0,1,3}, {0,2,8}, {0,4,-4},
		{1,3,1}, {1,4,7},
		{2,1,4},
		{3,0,2}, {3,2,-5},
		{4,3,6}
	};
    int vcnt = 5;

    // step 1: add pseudovertex
    int s = addPseudoVertex(edge, vcnt);

    // step 2: Bellman-Ford from pseudovertex
    vector<int> h;
    if(!bellmanFord(edge, h, vcnt + 1, s)){
        cout << "Negative weight cycle detected\n";
        return 1;
    }

    // step 3: reweight (all weights become >= 0)
    reWeight(edge, h);

    // step 4: remove pseudovertex
    removePseudoVertex(edge, s);

    // step 5: Dijkstra from every vertex
    Graph graph(vcnt);
    for(auto& [u, v, w] : edge) graph[u].push_back({v, w});

    for(int u = 0; u < vcnt; u++){
        vector<int> dist = dijkstra(graph, u);
		cout << "Vertex " << u << ": ";
        for(int v = 0; v < vcnt; v++){
            // step 6: undo the reweighting
            if(dist[v] == INF)
				cout << "INF ";
            else
				cout << dist[v] - h[u] + h[v] << " ";
        }
        cout << "\n";
    }
	return 0;
}
