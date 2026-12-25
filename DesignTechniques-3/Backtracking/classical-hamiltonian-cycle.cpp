#include<iostream>
#include<vector>

using namespace std;

vector<vector<int>> graph; // 1-indexed adjacency matrix
vector<int> x;             // cycle list
int n;                     // number of vertices

void nextValue(int k){
    do{
        x[k] = (x[k] + 1) % (n+1);
        if(x[k] == 0) return;

        if(graph[x[k-1]][x[k]] == 1){
            int j = 0;
            while(j < k){
                if(x[j] == x[k])
                    break;
                j++;
            }
            if(j == k){
                if((k < n-1) || (graph[x[k]][x[0]] == 1))
                    return;
            }
        }
    }while(true);
}

void hamiltonian(int k){
    do{
        nextValue(k);

        if(x[k] == 0) return;

        if(k == n-1){
            for(int v : x){
                cout << v << " ";
            }
            cout << x[0] << "\n";
        }
        else{
            hamiltonian(k+1);
        }
    }while(true);
}

int main(){
    // row 0 and column 0 are unused
    graph = {
		{0,0,0,0,0,0},
		{0,0,1,1,1,1},
		{0,1,0,1,1,1},
		{0,1,1,0,1,1},
		{0,1,1,1,0,1},
		{0,1,1,1,1,0}
	};

    n = graph.size() - 1;

    x.assign(n, 0);
    x[0] = 1;

    hamiltonian(1);
}