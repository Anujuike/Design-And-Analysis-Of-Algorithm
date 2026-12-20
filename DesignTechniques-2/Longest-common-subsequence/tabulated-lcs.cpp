#include<iostream>
#include<vector>
#include<string>

using namespace std;
vector<vector<int>> dp; //global cache table

int lcs(string& x, string& y, int m, int n){
	//initializind table
	for(int i = 0; i < m+1; i++){
		for(int j = 0; j < n+1; j++){
			if(i==0 || j==0)
				dp[i][j] = 0;
		}
	}
	
	for(int i = 1; i <  m+1; i++){
		for(int j = 1; j < n+1; j++){
			if(x[i-1] == y[j-1]){
				dp[i][j] = 1 + dp[i-1][j-1];
			}
			else{
				dp[i][j] = max(dp[i][j-1], dp[i-1][j]);
			}
		}
	}
				
	return dp[m][n];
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
