#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> cost;
vector<vector<int>> dp; //global cache
int n;

int tsp(int i, int mask) {
    // base case
    if (mask == 0) return cost[i][0];

    // cache lookup
    if (dp[i][mask] != -1) return dp[i][mask];

    //recursive case
    int ans = 1e9;
    for (int j = 0; j < n; j++) {
        if (mask & (1 << j)) {
            ans = min(ans, cost[i][j] + tsp(j, mask & ~(1 << j)));
        }
    }
    return dp[i][mask] = ans;
}

int main() {
    // cost matrix
    cost = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };
    n = cost.size();

    dp.assign(n, vector<int>(1 << n, -1));

    // start at city 0, so mark it as already visited
    int mask = ((1 << n) - 1) & ~1;
    int minCost = tsp(0, mask);

    cout << "Minimum cost: " << minCost << "\n";
    return 0;
}
