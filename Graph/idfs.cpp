#include<iostream>
#include<vector>
#include<stack>

using namespace std;
using Graph = vector<vector<int>>;

void idfs(Graph& graph, int u, vector<int>& order){
	stack<int> st;
	vector<bool> vis(graph.size(), false);

	st.push(u);
	while(!st.empty()){
		int src = st.top();
		st.pop();

		if(!vis[src]){
			vis[src] = true;
			order.push_back(src);

			for(int i = graph[src].size() - 1; i >= 0; i--){
    			int v = graph[src][i];
    			if(!vis[v])
					st.push(v);
			}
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

	vector<int> order;
	int src = 0;

	idfs(graph, src, order);

	for(int i :order){
		cout << i << " ";
	}
	cout << "\n";

	return 0;
}
