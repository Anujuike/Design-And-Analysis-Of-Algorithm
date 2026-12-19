#include <iostream>
#include <vector>

using namespace std;
vector<vector<bool>> dp;

bool subsetsum(const vector<int>& s, int n, int sum){
    // sum 0 is always possible (empty subset)
    for(int i = 0; i <= n; i++){
        dp[i][0] = true;
    }
    // dp[0][j] for j >= 1 is already false from the initialization

    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= sum; j++){
            if(s[i - 1] <= j){
                dp[i][j] = dp[i - 1][j - s[i - 1]] || dp[i - 1][j];
            }else{
                dp[i][j] = dp[i - 1][j];
            }
        }
    }
    return dp[n][sum];
}

int main(){
    int count;
    cout << "Enter number of elements: ";
    cin >> count;

    vector<int> s(count);
    cout << "Enter numbers: ";
    for(int i = 0; i < count; i++) cin >> s[i];

    int sum;
    cout << "Enter required sum: ";
    cin >> sum;

    dp.assign(count + 1, vector<bool>(sum + 1, false));
    cout << "Possibility: " << boolalpha << subsetsum(s, count, sum) << "\n";
    return 0;
}