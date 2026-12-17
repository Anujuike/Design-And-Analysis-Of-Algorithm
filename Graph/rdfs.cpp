#include<iostream>
#include<vector>

using namespace std;
using Graph = vector<vector<int>>;

void rdfs(Graph& graph, int u, vector<bool>& vis, vector<int>& order){
	vis[u] = true;
	order.push_back(u);

	for(int v: graph[u]){
		if(!vis[v]){
			rdfs(graph, v, vis, order);	
		}
	}
	return;
}

int main(){
	Graph graph = {
    	{1, 2},
    	{0, 3, 4},
    	{0, 5},
    	{1, 6},
    	{1, 6},
    	{2, 7},
    	{3, 4, 7},
    	{5, 6}
	};

	int n = graph.size();
	vector<bool> vis(n, false);
	vector<int> order;
	int src = 0;

	rdfs(graph, src, vis, order);

	for(int i :order){
		cout << i << " ";
	}
	cout << "\n";

	return 0;
}
