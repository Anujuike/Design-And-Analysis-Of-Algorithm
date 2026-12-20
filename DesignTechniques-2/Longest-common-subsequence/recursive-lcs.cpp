#include<iostream>
#include<vector>
#include<string>

using namespace std;

int lcs(string& x, string& y, int m, int n){
	//base case
	if(m == 0 || n == 0) return 0;

	//if last character matches
	if(x[m-1] == y[n-1]){
		return 1 + lcs(x, y, m-1, n-1);
	}
	//otherwise
	return max(lcs(x, y, m, n-1), lcs(x, y, m-1, n));
}

int main(){
	string X, Y;
	//input strings
	cout << "Enter string X and Y: ";
	cin >> X >> Y;
	
	//length of LCS
	int len = lcs(X, Y, X.size(), Y.size());
	cout << "Length of longest common subsequence: " << len << "\n";

	return 0;
}
