#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>

using namespace std;
vector<vector<int>> dp; // global dp table

int mcm(vector<int>& p, int i, int j){
    // base case
    if(i >= j) return 0;

    // cache lookup
    if(dp[i][j] != -1) return dp[i][j];
    
    int ans = INT_MAX;
    for(int k = i; k < j; k++){
        int temp = mcm(p, i, k) + mcm(p, k+1, j)
                 + p[i-1] * p[k] * p[j];
        ans = min(ans, temp);
    }
    return dp[i][j] = ans;
}

int main(){
    int n;
    cout << "Enter number of matrices: ";
    cin >> n;

    vector<int> dim(n + 1, 0);
    for(int i = 1; i <= n; i++){
        cout << "Enter dimensions of A" << i << " (rows cols): ";
        cin >> dim[i-1] >> dim[i];
    }

    dp.assign(n+1, vector<int>(n+1, -1));
    int minCost = mcm(dim, 1, n);
    cout << "The minimum cost to multiply matrices: " << minCost << "\n";

    return 0;
}
