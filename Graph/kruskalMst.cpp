#include<iostream>
#include<algorithm>
#include"disjointset.h"

using namespace std;
using Graph = vector<vector<pair<int, int>>>;
using pii = pair<int, pair<int, int>>;

pair<vector<pii>, int> kruskalMst(Graph& graph){
	int n = graph.size();

	//extracting edges from graph
	vector<pii> edges;
	for(int i = 0; i < n; i++){
		for(auto j: graph[i]){
			int v = j.first;
			int wt = j.second;
			edges.push_back({wt, {i, v}});
		}
	}

	//sorting edges in ascending order
	sort(edges.begin(), edges.end());

	//initializing disjoint set
	DSU ds(n);

	//creating mst fields
	vector<pii> mstEdge;
	int totalWt = 0;

	//finding mst
	for(auto [wt, uv]: edges){
		auto [u, v] = uv;

		if(ds.find(u) != ds.find(v)){

			ds.unite(u,v);
			mstEdge.push_back({u, {v, wt}});
			totalWt += wt;

			if(mstEdge.size() == n-1) break;
		}
	}
	
	return {mstEdge, totalWt};
}

int main(){
	Graph graph = {
		{{1, 4}, {2, 3}},
		{{0, 4}, {2, 1}, {3, 2}},
		{{0, 3}, {1, 1}, {3, 4}, {4, 5}},
		{{1, 2}, {2, 4}, {4, 1}},
		{{2, 5}, {3, 1}}
	};
	
	//finding mst
	auto[mstEdge, totalWt] = kruskalMst(graph);

	//printing mst
	for(auto [u, vw]: mstEdge){
		auto [v, w] = vw;
		cout << u << " --- " << v << ": " << w << "\n";
	}
	cout << "Total weight of MST: " << totalWt << "\n";


	return 0;
}
