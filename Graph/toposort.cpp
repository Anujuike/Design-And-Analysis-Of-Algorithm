#include<iostream>
#include<vector>
#include<stack>

using namespace std;
using Graph = vector<vector<int>>;

bool isValidTopo(const Graph& dag, const vector<int>& order){
    if(order.size() != dag.size()) return false;

    vector<int> pos(dag.size(), -1);

    for(int i = 0; i < order.size(); i++){
        if(pos[order[i]] != -1) return false; // duplicate node
        pos[order[i]] = i;
    }

    for(int u = 0; u < dag.size(); u++){
		for(int v : dag[u]){
			if(pos[u] > pos[v]) return false;
		}    
	}
        
    return true;
}

void rdfs(const Graph& dag, int u, vector<bool>& vis, stack<int>& st){
	vis[u] = true;

	for(int v: dag[u]){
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

int main(){
	Graph dag = {
    	{1, 2},
    	{3},
    	{3, 4},
    	{5},
    	{5},
    	{6},
    	{},
    	{6}
	};
	
	vector<int> order;
	topoSort(dag, order);

	if(isValidTopo(dag, order)){
		for(int i :order){
			cout << i << " ";
		}
		cout << "\n";
	}
	else{
		cout << "Invalid topological order\n";
	}

	return 0;
}
