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

bool colorable(int k){
    while(true){
        nextValue(k);
        if(x[k] == 0) return false;

        if(k == n-1) return true;

        if(colorable(k+1)) return true;
    }
}

int chromaticNumber(){
    for(m = 1; m <= n; m++){
        x.assign(n, 0);
        if(colorable(0)) return m;
    }
    return -1;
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

    int minColors = chromaticNumber();

    cout << "Minimum number of colors required: " << minColors << "\n";
    return 0;
}