#include<iostream>
#include<vector>
#include<queue>

using namespace std;
using Graph = vector<vector<pair<int, int>>>;
using pii = pair<int, pair<int, int>>;

pair<vector<pii>, int> primMst(const Graph& graph, int start){
	int v = graph.size();
	
	//is the node in mst
	vector<bool> inMst(v, false);
	//min-heap keyed by weight
	priority_queue<pii, vector<pii>, greater<pii>> pq;
	//initialization of min-heap
	pq.push({0, {start, -1}});

	//list to store mst and total weight of mst
	vector<pii> mstEdge;
	int totalWt = 0;

	while(!pq.empty()){
		//extracting top element
		auto [wt, up] = pq.top();
		auto [u, p] = up;
		pq.pop();
		
		//checking if node is already in mst
		if(inMst[u]) continue;
		
		//finding mst
		inMst[u] = true;
		totalWt += wt;
		if(p != -1){
			mstEdge.push_back({p, {u, wt}});
		}

		for(auto [v, edgWt]: graph[u]){
			if(!inMst[v]){
				pq.push({edgWt, {v, u}});
			}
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
	
	//finding minimum spanning tree
	int start = 0;
	auto [mstEdge, totalWeight] = primMst(graph, start);

	for(auto [u, up]: mstEdge){
		auto [v, wt] = up;
		cout << u << " --- " << v << ": " << wt << "\n";
	}
	cout << "Total weight of MST: " << totalWeight << "\n";
	return 0;
}
