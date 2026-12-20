#include<iostream>
#include<vector>
#include<string>

using namespace std;
vector<vector<int>> dp; //global cache table

int lcs(string& x, string& y, int m, int n){
	//base case
	if(m == 0 || n == 0) return 0;
	
	//cache lookup
	if(dp[m][n] != -1) return dp[m][n];

	//if last character matches
	if(x[m-1] == y[n-1]){
		return dp[m][n] =  1 + lcs(x, y, m-1, n-1);
	}
	//otherwise
	return dp[m][n] = max(lcs(x, y, m, n-1), lcs(x, y, m-1, n));
}

int main(){
	string X, Y;
	//input strings
	cout << "Enter string X and Y: ";
	cin >> X >> Y;
	
	//initializing 2D table
	int m = X.size();
	int n = Y.size();
	dp.assign(m+1, vector<int>(n+1, -1));
	
	//finding length of lcs
	int len = lcs(X, Y, m, n);
	cout << "Length of longest common subsequence: " << len << "\n";

	return 0;
}
