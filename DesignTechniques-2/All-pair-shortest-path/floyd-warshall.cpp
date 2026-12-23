#include<iostream>
#include<vector>

using namespace std;
using Matrix = vector<vector<int>>;
const int INF = 1e9;

int safeAdd(const Matrix& g, int i, int j, int k){
	return (g[i][k] == INF || g[k][j] == INF) ? INF : g[i][k] + g[k][j];
}

void floydWarshall(Matrix& graph){
	int v = graph.size();

	for(int k = 0; k < v; k++){
		for(int i = 0; i < v; i++){
			for(int j = 0; j < v; j++){
				graph[i][j] = min(graph[i][j], safeAdd(graph, i, j, k));
			}
		}
	}
	return;
}

int main(){
	Matrix graph = {
		{0,   3,   8,   INF, -4 },
		{INF, 0,   INF, 1,   7  },
		{INF, 4,   0,   INF, INF},
		{2,   INF, -5,  0,   INF},
		{INF, INF, INF, 6,   0  }
	};

    floydWarshall(graph);

    for (int i = 0; i < (int)graph.size(); i++) {
        if (graph[i][i] < 0) {
            cout << "Graph contains a negative cycle\n";
            return 0;
        }
    }
	int v = 0;
    for (auto& row : graph) {~
		cout << "Vertex " << v << ": ";
        for (int d : row) {
            if (d == INF) cout << "INF ";
            else cout << d << " ";
        }
        cout << "\n";
		v++;
    }
	return 0;
}

