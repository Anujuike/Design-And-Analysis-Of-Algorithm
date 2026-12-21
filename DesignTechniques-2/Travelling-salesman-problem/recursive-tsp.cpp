#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> cost;
int n;

int tsp(int i, int mask){
    // base case
    if (mask == 0) return cost[i][0];

	//recursive case
    int ans = 1e9;
    for (int j = 0; j < n; j++){
        if (mask & (1 << j)){
            ans = min(ans, cost[i][j] + tsp(j, mask & ~(1 << j)));
        }
    }
    return ans;
}

int main(){
    cost ={
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };
    n = cost.size();

    // start at city 0, so it's already visited
    int mask = ((1 << n) - 1) & ~1;
    int minCost = tsp(0, mask);

    cout << "Minimum cost: " << minCost << "\n";
    return 0;
}