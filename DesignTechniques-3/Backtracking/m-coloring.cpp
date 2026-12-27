#include<iostream>
#include<vector>

using namespace std;

vector<vector<int>> graph;
vector<int> x;
int n, m;

void nextValue(int k){
    while(true){
        x[k] = (x[k] + 1) % (m+1);
        if(x[k] == 0) return;

        int j = 0;
        while(j < n){
            if(graph[k][j] != 0 && x[k] == x[j])
                break;
            j++;
        }
        if(j == n) return;
    }
}

void mColoring(int k){
    while(true){
        nextValue(k);
        if(x[k] == 0) return;

        if(k == n-1){
            cout << "Coloring order: ";
            for(int i : x) cout << i << " ";
            cout << "\n";
        }
        else{
            mColoring(k+1);
        }
    }
}

int main(){
    graph = {
		{0, 1, 1, 1, 1},
		{1, 0, 1, 1, 1},
		{1, 1, 0, 1, 1},
		{1, 1, 1, 0, 0},
		{1, 1, 1, 0, 0}
	};
    n = graph.size();

    cout << "Enter colors (integer): ";
    cin >> m;

    x.assign(n, 0);
    mColoring(0);
}