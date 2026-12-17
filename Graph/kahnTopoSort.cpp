#include<iostream>
#include<vector>
#include<queue>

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

vector<int> kahnTopoSort(const Graph& dag){
	int n = dag.size();

	//calculating indegree of each node
	vector<int> indegree(n, 0);
	for(int u = 0; u < n; u++){
		for(int v: dag[u]){
			indegree[v]++;
		}
	}

	//finding node with zero indegree
	queue<int> q;
	for(int u = 0; u < n; u++){
		if(indegree[u] == 0){
			q.push(u);
		}
	}
	
	vector<int> order;
	while(!q.empty()){
		int u = q.front();
		q.pop();
		
		order.push_back(u);

		for(int v: dag[u]){
			indegree[v]--;
			if(indegree[v] == 0){
				q.push(v);
			}
		}
	}
	
	//cycle detection check
	if(order.size() < n){
		cout << "Cycle Detected\n";
		return {};
	}
	return order;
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
	order = kahnTopoSort(dag);

	if(order.empty()) return 1; //empty check
	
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
