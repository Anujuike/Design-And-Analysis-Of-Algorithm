#include<iostream>
#include<vector>
#include <array>

using namespace std;
using Edges = vector<array<int, 3>>;
const int INF = 1e9;

bool bellmanFord(const Edges& edges, vector<int>& dist, int src, int n) {
	//initialized distance list with INF and distance to source as 0
    dist.assign(n, INF);
    dist[src] = 0;

    for (int i = 1; i < n; i++) {
        bool change = false;
        for (auto& [u, v, w] : edges) {
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                change = true;
            }
        }
        //early exit if no changes were made
        if (!change) return true;
    }

    // negative cycle check
    for (auto& [u, v, w] : edges) {
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            return false;
        }
    }
    return true;
}

int main(){
	// {from, destination, weight}
	Edges edges = {
		{2, 3, -3},
		{4, 5, 2},
		{0, 2, 5},
		{3, 5, 7},
		{1, 2, -2},
		{0, 1, 4},
		{3, 4, 4},
		{1, 3, 6}
	};
	
	// Number of vertices in the graph
	int v = 6;
	// Source vertex
	int src = 0;
	// Distance vector to hold the shortest distances from source
	vector<int> dist;

	if(!bellmanFord(edges, dist, src, v)){
		cout << "Graph contains a negative cycle" << "\n";
		return 0;
	}

	for (int i = 0; i < v; i++) {
		if (dist[i] == INF) cout << "unreachable ";
		else cout << dist[i] << " ";
	}
	cout << "\n";
	return 0;	
}
