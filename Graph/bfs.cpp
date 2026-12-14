#include <iostream>
#include <vector>
#include <queue>

using namespace std;

using Graph = vector<vector<int>>;

void bfs(int start, const Graph& graph, vector<int>& ans){
    int n = graph.size();
    vector<int> vis(n, 0);
    queue<int> q;

    vis[start] = 1;
    q.push(start);

    while (!q.empty()){
        int node = q.front();
        q.pop();
        ans.push_back(node);

        for (int i: graph[node]){
            if (!vis[i]) {
                vis[i] = 1;
                q.push(i);
            }
        }
    }
}

void printBfs(const vector<int>& ans){
    for (int i : ans)
		cout << i << " ";
    cout << "\n";
}

int main(){
    Graph graph = {
        {1, 2},
        {0, 3, 4},
        {0, 4},
        {1},
        {1, 2}
    };
    int start = 0;
    vector<int> ans;
    bfs(start, graph, ans);
    printBfs(ans);
    return 0;
}
