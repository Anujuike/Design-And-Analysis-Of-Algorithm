#include <iostream>
#include <vector>

using namespace std;
vector<vector<int>> dp;

bool subsetsum(const vector<int>& s, int n, int sum) {
    // base cases
    if (sum == 0) return true;   // empty subset works
    if (n == 0) return false;    // no items left, sum still > 0
    if (dp[n][sum] != -1) return dp[n][sum]; //already computed

    // current item too big so exclude it
    if (s[n - 1] > sum) {
        return dp[n][sum] = subsetsum(s, n - 1, sum);
    }

    // include it OR exclude it
    return dp[n][sum] = subsetsum(s, n - 1, sum - s[n - 1]) ||
                        subsetsum(s, n - 1, sum);
}

int main() {
    int count;
    cout << "Enter number of elements: ";
    cin >> count;

    vector<int> s(count);
    cout << "Enter numbers: ";
    for (int i = 0; i < count; i++) cin >> s[i];

    int sum;
    cout << "Enter required sum: ";
    cin >> sum;
    
    dp.assign(count + 1, vector<int>(sum + 1, -1));
    cout << "Possibility: " << boolalpha << subsetsum(s, count, sum) << "\n";
    return 0;
}
