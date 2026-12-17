#include<iostream>
#include<vector>
#include<stack>

using namespace std;
using Graph = vector<vector<pair<int, int>>>;

//validator for topological order
bool isValidTopo(const Graph& dag, const vector<int>& order){
    if(order.size() != dag.size()) return false;

    vector<int> pos(dag.size(), -1);

    for(int i = 0; i < order.size(); i++){
        if(pos[order[i]] != -1) return false; // duplicate node
        pos[order[i]] = i;
    }

    for(int u = 0; u < dag.size(); u++){
		for(auto [v, w]: dag[u]){
			if(pos[u] > pos[v]) return false;
		}    
	}
        
    return true;
}

//recursive dfs for topological sort
void rdfs(const Graph& dag, int u, vector<bool>& vis, stack<int>& st){
	vis[u] = true;

	for(auto [v, w]: dag[u]){
		if(!vis[v]){
			rdfs(dag, v, vis, st);
		}
	}

	st.push(u);

	return;
}

void topoSort(const Graph& dag, vector<int>& order){
	vector<bool> vis(dag.size(), false);
	stack<int> st;

	for(int i = 0; i < dag.size(); i++){
		if(!vis[i]){
			rdfs(dag, i, vis, st);
		}
	}

	while(!st.empty()){
		int u = st.top();
		order.push_back(u);
		st.pop();
	}

	return;
}

//single source shortest path in a directed acyclic graph
vector<int> shortestPath(const Graph& dag, int src){
	vector<int> order;
	topoSort(dag, order);

	//validation of topological order
	if(!isValidTopo(dag, order)){
		cout << "Invalid topological order\n";
		exit(1);
	}

	vector<int> dist(dag.size(), 1e9);
	dist[src] = 0;

	for(int u: order){
		if(dist[u] != 1e9){
			for(auto [v, w]: dag[u]){
				dist[v] = min(dist[v], dist[u] + w);// relax the edge
			}
		}
	}

	return dist;
}

int main(){
	Graph dag = {
		{{1, 2}, {2, 3}},
		{{3, 6}},
		{{3, 7}, {4, 4}, {5, 2}},
		{{4, -1}, {5, 1}},
		{{5, -2}},
		{},
	};

	
	//change the source vertex to test different cases
	int src = 0;
	int n = dag.size();
	vector<int> dist;

	dist = shortestPath(dag, src);

	for(int i = 0; i < n; i++){
		if(dist[i] == 1e9){
			cout << "INF ";
		}
		else{
			cout << dist[i] << " ";
		}
	}
	cout << "\n";

	return 0;
}
